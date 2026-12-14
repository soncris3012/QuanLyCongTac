import { sql, formatSqlError, getSqlErrorNumber } from "./db.js";
import { loadFullStore } from "./storeLoader.js";

function toNullableStr(val) {
  if (val == null) return null;
  const s = String(val).trim();
  return s.length > 0 ? s : null;
}

function parseSqlDt(val) {
  if (!val) return null;
  if (val instanceof Date) return val;
  const s = String(val).trim().replace(" ", "T");
  const datePart = s.slice(0, 10);
  const timePart = s.slice(11, 19) || "00:00:00";
  const [y, m, d] = datePart.split("-").map(Number);
  const [hh = 0, mm = 0, ss = 0] = timePart.split(":").map(Number);
  if (!y || !m || !d) return null;
  return new Date(Date.UTC(y, m - 1, d, hh, mm, ss));
}

function parseSqlDate(val) {
  if (!val) return null;
  if (val instanceof Date) return val;
  const [y, m, d] = String(val).trim().slice(0, 10).split("-").map(Number);
  if (!y || !m || !d) return null;
  return new Date(Date.UTC(y, m - 1, d, 0, 0, 0));
}

function normalizeTimeStr(val) {
  const s = String(val || "00:00").trim();
  const [hh = "00", mm = "00"] = s.split(":");
  return `${hh.padStart(2, "0")}:${mm.padStart(2, "0")}:00`;
}

function nowDt(systemDate = "2026-12-10") {
  const now = new Date();
  return new Date(Date.UTC(
    Number(systemDate.slice(0, 4)),
    Number(systemDate.slice(5, 7)) - 1,
    Number(systemDate.slice(8, 10)),
    now.getHours(),
    now.getMinutes(),
    now.getSeconds()
  ));
}

async function runInTx(pool, fn) {
  const tx = new sql.Transaction(pool);
  await tx.begin();
  try {
    const res = await fn(tx);
    await tx.commit();
    return res;
  } catch (err) {
    try { await tx.rollback(); } catch { /* ignore */ }
    throw err;
  }
}

async function insertLog(tx, maTaiKhoan, thoiDiem, loaiThaoTac, doiTuong, maDoiTuong, chiTiet) {
  await tx.request()
    .input("tk", sql.Int, maTaiKhoan ?? null)
    .input("td", sql.DateTime2(0), thoiDiem)
    .input("loai", sql.VarChar(30), loaiThaoTac)
    .input("dt", sql.VarChar(50), doiTuong)
    .input("madt", sql.NVarChar(100), String(maDoiTuong))
    .input("ct", sql.NVarChar(2000), toNullableStr(chiTiet))
    .query(`INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, ThoiDiem, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
            VALUES (@tk, @td, @loai, @dt, @madt, @ct);`);
}

function ok(message = "", createdId = 0) {
  return { ok: true, requiresSoftConflictConfirm: false, message, createdId };
}

function fail(message, requiresSoftConflictConfirm = false) {
  return { ok: false, requiresSoftConflictConfirm, message, createdId: 0 };
}

export async function executeSqlAction(pool, action, args = [], currentTaiKhoanId = 1, systemDate = "2026-12-10") {
  const now = nowDt(systemDate);
  let nextTkId = Number(currentTaiKhoanId) || 1;
  let result;

  try {
    switch (action) {
      case "dangNhap": {
        const [tenDangNhap = "", matKhau = ""] = args;
        const matched = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("u", sql.NVarChar(100), String(tenDangNhap).trim())
            .query(`SELECT t.MaTaiKhoan, t.TenDangNhap, t.MatKhauBam, t.Khoa, q.HoatDong
                    FROM dbo.TaiKhoan t
                    JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
                    WHERE LOWER(t.TenDangNhap) = LOWER(@u);`);
          const row = rs.recordset[0];
          if (!row) throw new Error("Không tìm thấy tài khoản.");
          if (row.Khoa) throw new Error("Tài khoản đã bị khóa.");
          if (row.MatKhauBam !== matKhau) throw new Error("Mật khẩu không chính xác.");
          if (!row.HoatDong) throw new Error("Quân nhân gắn với tài khoản đã ngừng hoạt động.");
          await insertLog(tx, row.MaTaiKhoan, now, "DANG_NHAP", "TAI_KHOAN", row.MaTaiKhoan, row.TenDangNhap);
          return row.MaTaiKhoan;
        });
        nextTkId = matched;
        result = ok("Đăng nhập thành công.", matched);
        break;
      }

      case "doiMatKhau": {
        const [matKhauCu = "", matKhauMoi = ""] = args;
        if (String(matKhauMoi).trim().length < 4) {
          return fail("Mật khẩu mới phải có ít nhất 4 ký tự.");
        }
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("id", sql.Int, nextTkId)
            .query("SELECT MatKhauBam, TenDangNhap FROM dbo.TaiKhoan WHERE MaTaiKhoan = @id;");
          const row = rs.recordset[0];
          if (!row) throw new Error("Tài khoản không hợp lệ.");
          if (row.MatKhauBam !== matKhauCu) throw new Error("Mật khẩu hiện tại không đúng.");
          await tx.request()
            .input("id", sql.Int, nextTkId)
            .input("m", sql.VarChar(256), matKhauMoi)
            .query("UPDATE dbo.TaiKhoan SET MatKhauBam = @m WHERE MaTaiKhoan = @id;");
          await insertLog(tx, nextTkId, now, "DOI_MAT_KHAU", "TAI_KHOAN", nextTkId, row.TenDangNhap);
        });
        result = ok("Đã cập nhật mật khẩu thành công.");
        break;
      }

      case "themKeHoach": {
        const [kh, trienKhaiTu = null] = args;
        if (!kh?.soKeHoach?.trim() || !kh?.tenKeHoach?.trim()) return fail("Số kế hoạch và tên kế hoạch không được để trống.");
        if (kh.batDau >= kh.ketThuc) return fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        if (trienKhaiTu && trienKhaiTu.maDonViNhan !== kh.maDonViLap) {
          return fail("Đơn vị lập kế hoạch triển khai phải trùng với đơn vị nhận phân công.");
        }
        const newId = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("so", sql.NVarChar(30), kh.soKeHoach.trim())
            .input("ten", sql.NVarChar(250), kh.tenKeHoach.trim())
            .input("nd", sql.NVarChar(sql.MAX), kh.noiDung ?? "")
            .input("dv", sql.Int, kh.maDonViLap)
            .input("nl", sql.Int, nextTkId)
            .input("bd", sql.DateTime2(0), parseSqlDt(kh.batDau))
            .input("kt", sql.DateTime2(0), parseSqlDt(kh.ketThuc))
            .input("nhap", sql.DateTime2(0), now)
            .query(`INSERT INTO dbo.KeHoach (SoKeHoach, TenKeHoach, NoiDung, MaDonViLap, MaNguoiLap, BatDau, KetThuc, NhapLuc)
                    VALUES (@so, @ten, @nd, @dv, @nl, @bd, @kt, @nhap);
                    SELECT CONVERT(int, SCOPE_IDENTITY()) AS Id;`);
          const id = rs.recordset[0].Id;
          if (trienKhaiTu) {
            await tx.request()
              .input("kh", sql.Int, id)
              .input("cv", sql.Int, trienKhaiTu.maCongViecGoc)
              .input("dv", sql.Int, trienKhaiTu.maDonViNhan)
              .query("INSERT INTO dbo.TrienKhai (MaKeHoach, MaCongViecGoc, MaDonViNhan) VALUES (@kh, @cv, @dv);");
          }
          await insertLog(tx, nextTkId, now, "THEM_KE_HOACH", "KE_HOACH", id, kh.soKeHoach.trim());
          return id;
        });
        result = ok("Đã lập kế hoạch thành công.", newId);
        break;
      }

      case "suaKeHoach": {
        const [kh] = args;
        if (!kh?.soKeHoach?.trim() || !kh?.tenKeHoach?.trim()) return fail("Số kế hoạch và tên kế hoạch không được để trống.");
        if (kh.batDau >= kh.ketThuc) return fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("id", sql.Int, kh.maKeHoach)
            .input("so", sql.NVarChar(30), kh.soKeHoach.trim())
            .input("ten", sql.NVarChar(250), kh.tenKeHoach.trim())
            .input("nd", sql.NVarChar(sql.MAX), kh.noiDung ?? "")
            .input("dv", sql.Int, kh.maDonViLap)
            .input("bd", sql.DateTime2(0), parseSqlDt(kh.batDau))
            .input("kt", sql.DateTime2(0), parseSqlDt(kh.ketThuc))
            .query(`UPDATE dbo.KeHoach
                    SET SoKeHoach=@so, TenKeHoach=@ten, NoiDung=@nd, MaDonViLap=@dv, BatDau=@bd, KetThuc=@kt
                    WHERE MaKeHoach=@id; SELECT @@ROWCOUNT AS Cnt;`);
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy kế hoạch.");
          await insertLog(tx, nextTkId, now, "SUA_KE_HOACH", "KE_HOACH", kh.maKeHoach, kh.soKeHoach.trim());
        });
        result = ok("Đã cập nhật kế hoạch.");
        break;
      }

      case "xoaKeHoach": {
        const [maKeHoach] = args;
        await runInTx(pool, async (tx) => {
          const cur = await tx.request().input("id", sql.Int, maKeHoach)
            .query("SELECT SoKeHoach FROM dbo.KeHoach WHERE MaKeHoach=@id;");
          if (!cur.recordset[0]) throw new Error("Không tìm thấy kế hoạch.");
          await tx.request().input("id", sql.Int, maKeHoach)
            .query("DELETE FROM dbo.TrienKhai WHERE MaKeHoach=@id;");
          await tx.request().input("id", sql.Int, maKeHoach)
            .query("DELETE FROM dbo.KeHoach WHERE MaKeHoach=@id;");
          await insertLog(tx, nextTkId, now, "XOA_KE_HOACH", "KE_HOACH", maKeHoach, cur.recordset[0].SoKeHoach);
        });
        result = ok("Đã xóa kế hoạch.");
        break;
      }

      case "themCongViec": {
        const [cv] = args;
        if (!cv?.soCongViec?.trim() || !cv?.tenCongViec?.trim()) return fail("Số công việc và tên công việc không được để trống.");
        if (cv.batDau >= cv.ketThuc) return fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        const phatSinh = cv.loai === "DOTXUAT" ? (parseSqlDt(cv.phatSinhLuc) || now) : null;
        const newId = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("so", sql.NVarChar(30), cv.soCongViec.trim())
            .input("kh", sql.Int, cv.loai === "KEHOACH" ? cv.maKeHoach : null)
            .input("dv", sql.Int, cv.maDonViQuanLy)
            .input("ten", sql.NVarChar(250), cv.tenCongViec.trim())
            .input("nd", sql.NVarChar(2000), cv.noiDung ?? "")
            .input("loai", sql.VarChar(15), cv.loai)
            .input("lich", sql.Int, cv.loai === "THUONGXUYEN" ? cv.maLich : null)
            .input("ngay", sql.Date, cv.loai === "THUONGXUYEN" ? parseSqlDate(cv.ngayLich) : null)
            .input("cd", sql.VarChar(12), cv.cheDoDanhGia)
            .input("bd", sql.DateTime2(0), parseSqlDt(cv.batDau))
            .input("kt", sql.DateTime2(0), parseSqlDt(cv.ketThuc))
            .input("ps", sql.DateTime2(0), phatSinh)
            .input("nn", sql.Int, nextTkId)
            .input("nl", sql.DateTime2(0), now)
            .query(`INSERT INTO dbo.CongViec
                    (SoCongViec, MaKeHoach, MaDonViQuanLy, TenCongViec, NoiDung, Loai, MaLich, NgayLich, CheDoDanhGia, BatDau, KetThuc, PhatSinhLuc, MaNguoiNhap, NhapLuc)
                    VALUES (@so, @kh, @dv, @ten, @nd, @loai, @lich, @ngay, @cd, @bd, @kt, @ps, @nn, @nl);
                    SELECT CONVERT(int, SCOPE_IDENTITY()) AS Id;`);
          const id = rs.recordset[0].Id;
          await insertLog(tx, nextTkId, now, "THEM_CONG_VIEC", "CONG_VIEC", id, cv.soCongViec.trim());
          return id;
        });
        result = ok("Đã thêm công việc mới.", newId);
        break;
      }

      case "suaCongViec": {
        const [cv] = args;
        if (!cv?.soCongViec?.trim() || !cv?.tenCongViec?.trim()) return fail("Số công việc và tên công việc không được để trống.");
        if (cv.batDau >= cv.ketThuc) return fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("id", sql.Int, cv.maCongViec)
            .input("so", sql.NVarChar(30), cv.soCongViec.trim())
            .input("ten", sql.NVarChar(250), cv.tenCongViec.trim())
            .input("nd", sql.NVarChar(2000), cv.noiDung ?? "")
            .input("dv", sql.Int, cv.maDonViQuanLy)
            .input("cd", sql.VarChar(12), cv.cheDoDanhGia)
            .input("bd", sql.DateTime2(0), parseSqlDt(cv.batDau))
            .input("kt", sql.DateTime2(0), parseSqlDt(cv.ketThuc))
            .input("kh", sql.Int, cv.maKeHoach ?? null)
            .query(`UPDATE dbo.CongViec
                    SET SoCongViec=@so, TenCongViec=@ten, NoiDung=@nd, MaDonViQuanLy=@dv, CheDoDanhGia=@cd,
                        BatDau=@bd, KetThuc=@kt, MaKeHoach=CASE WHEN Loai='KEHOACH' THEN @kh ELSE MaKeHoach END
                    WHERE MaCongViec=@id; SELECT @@ROWCOUNT AS Cnt;`);
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy công việc.");
          await insertLog(tx, nextTkId, now, "SUA_CONG_VIEC", "CONG_VIEC", cv.maCongViec, cv.soCongViec.trim());
        });
        result = ok("Đã cập nhật công việc.");
        break;
      }

      case "xoaCongViec": {
        const [maCongViec] = args;
        await runInTx(pool, async (tx) => {
          const cur = await tx.request().input("id", sql.Int, maCongViec)
            .query("SELECT SoCongViec FROM dbo.CongViec WHERE MaCongViec=@id;");
          if (!cur.recordset[0]) throw new Error("Không tìm thấy công việc.");
          await tx.request().input("id", sql.Int, maCongViec).query("DELETE FROM dbo.CongViec WHERE MaCongViec=@id;");
          await insertLog(tx, nextTkId, now, "XOA_CONG_VIEC", "CONG_VIEC", maCongViec, cur.recordset[0].SoCongViec);
        });
        result = ok("Đã xóa công việc.");
        break;
      }

      case "themMauCongViec": {
        const [mau] = args;
        if (!mau?.tenMau?.trim() || !mau?.noiDungMau?.trim()) return fail("Tên mẫu và nội dung mẫu không được để trống.");
        const newId = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("ten", sql.NVarChar(200), mau.tenMau.trim())
            .input("nd", sql.NVarChar(2000), mau.noiDungMau.trim())
            .input("cd", sql.VarChar(12), mau.cheDoDanhGia)
            .query(`INSERT INTO dbo.MauCongViec (TenMau, NoiDungMau, CheDoDanhGia) VALUES (@ten, @nd, @cd);
                    SELECT CONVERT(int, SCOPE_IDENTITY()) AS Id;`);
          const id = rs.recordset[0].Id;
          await insertLog(tx, nextTkId, now, "THEM_MAU", "MAU_CONG_VIEC", id, mau.tenMau.trim());
          return id;
        });
        result = ok("Đã thêm mẫu công việc mới.", newId);
        break;
      }

      case "suaMauCongViec": {
        const [mau] = args;
        if (!mau?.tenMau?.trim() || !mau?.noiDungMau?.trim()) return fail("Tên mẫu và nội dung mẫu không được để trống.");
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("id", sql.Int, mau.maMau)
            .input("ten", sql.NVarChar(200), mau.tenMau.trim())
            .input("nd", sql.NVarChar(2000), mau.noiDungMau.trim())
            .input("cd", sql.VarChar(12), mau.cheDoDanhGia)
            .query("UPDATE dbo.MauCongViec SET TenMau=@ten, NoiDungMau=@nd, CheDoDanhGia=@cd WHERE MaMau=@id; SELECT @@ROWCOUNT AS Cnt;");
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy mẫu công việc.");
          await insertLog(tx, nextTkId, now, "SUA_MAU", "MAU_CONG_VIEC", mau.maMau, mau.tenMau.trim());
        });
        result = ok("Đã cập nhật mẫu công việc.");
        break;
      }

      case "xoaMauCongViec": {
        const [maMau] = args;
        await runInTx(pool, async (tx) => {
          const cur = await tx.request().input("id", sql.Int, maMau)
            .query("SELECT TenMau FROM dbo.MauCongViec WHERE MaMau=@id;");
          if (!cur.recordset[0]) throw new Error("Không tìm thấy mẫu công việc.");
          await tx.request().input("id", sql.Int, maMau).query("DELETE FROM dbo.MauCongViec WHERE MaMau=@id;");
          await insertLog(tx, nextTkId, now, "XOA_MAU", "MAU_CONG_VIEC", maMau, cur.recordset[0].TenMau);
        });
        result = ok("Đã xóa mẫu công việc.");
        break;
      }

      case "themLichDinhKy": {
        const [lich] = args;
        if (lich.gioBatDau >= lich.gioKetThuc) return fail("Giờ bắt đầu phải nhỏ hơn giờ kết thúc.");
        const newId = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("mau", sql.Int, lich.maMau)
            .input("dv", sql.Int, lich.maDonVi)
            .input("thu", sql.TinyInt, Number(lich.thuTrongTuan))
            .input("gbd", sql.VarChar(8), normalizeTimeStr(lich.gioBatDau))
            .input("gkt", sql.VarChar(8), normalizeTimeStr(lich.gioKetThuc))
            .input("tn", sql.Date, parseSqlDate(lich.tuNgay))
            .input("dn", sql.Date, parseSqlDate(lich.denNgay))
            .input("hd", sql.Bit, Boolean(lich.hoatDong))
            .query(`INSERT INTO dbo.LichDinhKy (MaMau, MaDonVi, ThuTrongTuan, GioBatDau, GioKetThuc, TuNgay, DenNgay, HoatDong)
                    VALUES (@mau, @dv, @thu, CAST(@gbd AS time(0)), CAST(@gkt AS time(0)), @tn, @dn, @hd);
                    SELECT CONVERT(int, SCOPE_IDENTITY()) AS Id;`);
          const id = rs.recordset[0].Id;
          await insertLog(tx, nextTkId, now, "THEM_LICH", "LICH_DINH_KY", id, `DV=${lich.maDonVi} | Thu=${lich.thuTrongTuan}`);
          return id;
        });
        result = ok("Đã thêm lịch định kỳ.", newId);
        break;
      }

      case "suaLichDinhKy": {
        const [lich] = args;
        if (lich.gioBatDau >= lich.gioKetThuc) return fail("Giờ bắt đầu phải nhỏ hơn giờ kết thúc.");
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("id", sql.Int, lich.maLich)
            .input("mau", sql.Int, lich.maMau)
            .input("dv", sql.Int, lich.maDonVi)
            .input("thu", sql.TinyInt, Number(lich.thuTrongTuan))
            .input("gbd", sql.VarChar(8), normalizeTimeStr(lich.gioBatDau))
            .input("gkt", sql.VarChar(8), normalizeTimeStr(lich.gioKetThuc))
            .input("tn", sql.Date, parseSqlDate(lich.tuNgay))
            .input("dn", sql.Date, parseSqlDate(lich.denNgay))
            .input("hd", sql.Bit, Boolean(lich.hoatDong))
            .query(`UPDATE dbo.LichDinhKy
                    SET MaMau=@mau, MaDonVi=@dv, ThuTrongTuan=@thu,
                        GioBatDau=CAST(@gbd AS time(0)), GioKetThuc=CAST(@gkt AS time(0)),
                        TuNgay=@tn, DenNgay=@dn, HoatDong=@hd
                    WHERE MaLich=@id; SELECT @@ROWCOUNT AS Cnt;`);
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy lịch định kỳ.");
          await insertLog(tx, nextTkId, now, "SUA_LICH", "LICH_DINH_KY", lich.maLich, "Cập nhật lịch");
        });
        result = ok("Đã cập nhật lịch định kỳ.");
        break;
      }

      case "daoTrangThaiLichDinhKy": {
        const [maLich] = args;
        await runInTx(pool, async (tx) => {
          const rs = await tx.request().input("id", sql.Int, maLich).query(
            "UPDATE dbo.LichDinhKy SET HoatDong = CASE WHEN HoatDong=1 THEN 0 ELSE 1 END OUTPUT inserted.HoatDong WHERE MaLich=@id;"
          );
          if (!rs.recordset[0]) throw new Error("Không tìm thấy lịch định kỳ.");
          await insertLog(tx, nextTkId, now, "TRANG_THAI_LICH", "LICH_DINH_KY", maLich, rs.recordset[0].HoatDong ? "Đang hoạt động" : "Ngừng hoạt động");
        });
        result = ok();
        break;
      }

      case "sinhCongViecDinhKy": {
        const [tuNgay, denNgay, maDonVi = null, tuDongGiaoDonVi = true] = args;
        const r = await pool.request()
          .input("TuNgay", sql.Date, parseSqlDate(tuNgay))
          .input("DenNgay", sql.Date, parseSqlDate(denNgay))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .input("MaDonVi", sql.Int, maDonVi ?? null)
          .input("TuDongGiaoDonVi", sql.Bit, Boolean(tuDongGiaoDonVi))
          .output("SoViecTaoRa", sql.Int)
          .execute("dbo.spSinhCongViecDinhKy");
        const count = r.output.SoViecTaoRa || 0;
        result = ok(`Đã sinh ${count} công việc thường xuyên.`, count);
        break;
      }

      case "phanCongDonVi": {
        const [maCongViec, maDonVi, vaiTro, noiDungPhanViec, maNguoiPhuTrach = null, maDonViGiao = null] = args;
        await pool.request()
          .input("MaCongViec", sql.Int, maCongViec)
          .input("MaDonVi", sql.Int, maDonVi)
          .input("VaiTro", sql.VarChar(10), vaiTro)
          .input("NoiDungPhanViec", sql.NVarChar(2000), String(noiDungPhanViec || "").trim())
          .input("MaNguoiPhuTrach", sql.Int, maNguoiPhuTrach ?? null)
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .input("MaDonViGiao", sql.Int, maDonViGiao ?? null)
          .execute("dbo.spPhanCongDonVi");
        result = ok("Đã phân công đơn vị thành công.");
        break;
      }

      case "suaPhanCongDonVi": {
        const [maCongViec, maDonVi, noiDungPhanViec, maNguoiPhuTrach = null] = args;
        if (!String(noiDungPhanViec || "").trim()) return fail("Nội dung phân việc không được để trống.");
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("cv", sql.Int, maCongViec)
            .input("dv", sql.Int, maDonVi)
            .input("nd", sql.NVarChar(2000), noiDungPhanViec.trim())
            .input("pt", sql.Int, maNguoiPhuTrach ?? null)
            .query("UPDATE dbo.PhanCongDonVi SET NoiDungPhanViec=@nd, MaNguoiPhuTrach=@pt WHERE MaCongViec=@cv AND MaDonVi=@dv; SELECT @@ROWCOUNT AS Cnt;");
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy bản ghi phân công đơn vị.");
          await insertLog(tx, nextTkId, now, "SUA_PHAN_CONG_DV", "PHAN_CONG_DON_VI", `${maCongViec}:${maDonVi}`, noiDungPhanViec.trim());
        });
        result = ok("Đã cập nhật nội dung phân công.");
        break;
      }

      case "xoaPhanCongDonVi": {
        const [maCongViec, maDonVi] = args;
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("cv", sql.Int, maCongViec)
            .input("dv", sql.Int, maDonVi)
            .query("DELETE FROM dbo.PhanCongDonVi WHERE MaCongViec=@cv AND MaDonVi=@dv; SELECT @@ROWCOUNT AS Cnt;");
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy phân công đơn vị.");
          await insertLog(tx, nextTkId, now, "XOA_PHAN_CONG_DV", "PHAN_CONG_DON_VI", `${maCongViec}:${maDonVi}`, "Xóa phân công");
        });
        result = ok("Đã xóa phân công đơn vị.");
        break;
      }

      case "chiaViecNho": {
        const [vn] = args;
        const r = await pool.request()
          .input("MaCongViec", sql.Int, vn.maCongViec)
          .input("MaDonVi", sql.Int, vn.maDonVi)
          .input("MaViecNhoCha", sql.Int, vn.maViecNhoCha ?? null)
          .input("TenViecNho", sql.NVarChar(250), String(vn.tenViecNho || "").trim())
          .input("NoiDung", sql.NVarChar(2000), String(vn.noiDung || "").trim())
          .input("BatDau", sql.DateTime2(0), parseSqlDt(vn.batDau))
          .input("KetThuc", sql.DateTime2(0), parseSqlDt(vn.ketThuc))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .output("MaViecNhoOut", sql.Int)
          .execute("dbo.spChiaViecNho");
        result = ok("Đã chia việc nhỏ thành công.", r.output.MaViecNhoOut || 0);
        break;
      }

      case "phanCongCaNhan": {
        const [maViecNho, maQuanNhan, choPhepXungDotMem = false] = args;
        await pool.request()
          .input("MaViecNho", sql.Int, maViecNho)
          .input("MaQuanNhan", sql.Int, maQuanNhan)
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .input("ChoPhepXungDotMem", sql.Bit, Boolean(choPhepXungDotMem))
          .execute("dbo.spPhanCongCaNhan");
        result = ok("Đã phân công cá nhân thành công.");
        break;
      }

      case "xoaPhanCongCaNhan": {
        const [maViecNho, maQuanNhan] = args;
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("vn", sql.Int, maViecNho)
            .input("qn", sql.Int, maQuanNhan)
            .query("DELETE FROM dbo.PhanCongCaNhan WHERE MaViecNho=@vn AND MaQuanNhan=@qn; SELECT @@ROWCOUNT AS Cnt;");
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy phân công cá nhân.");
          await insertLog(tx, nextTkId, now, "GO_PHAN_CONG_CN", "PHAN_CONG_CA_NHAN", `${maViecNho}:${maQuanNhan}`, "Gỡ phân công");
        });
        result = ok("Đã gỡ phân công cá nhân.");
        break;
      }

      case "themLichBan": {
        const [lb] = args;
        const r = await pool.request()
          .input("MaQuanNhan", sql.Int, lb.maQuanNhan)
          .input("BatDau", sql.DateTime2(0), parseSqlDt(lb.batDau))
          .input("KetThuc", sql.DateTime2(0), parseSqlDt(lb.ketThuc))
          .input("LoaiBan", sql.VarChar(4), lb.loaiBan)
          .input("LyDo", sql.NVarChar(500), String(lb.lyDo || "").trim())
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .output("MaLichBanOut", sql.BigInt)
          .execute("dbo.spThemLichBan");
        result = ok("Đã ghi nhận lịch bận quân nhân.", Number(r.output.MaLichBanOut || 0));
        break;
      }

      case "xoaLichBan": {
        const [maLichBan] = args;
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("id", sql.BigInt, maLichBan)
            .query("DELETE FROM dbo.LichBan WHERE MaLichBan=@id; SELECT @@ROWCOUNT AS Cnt;");
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy lịch bận.");
          await insertLog(tx, nextTkId, now, "XOA_LICH_BAN", "LICH_BAN", maLichBan, "Xóa lịch bận");
        });
        result = ok("Đã xóa lịch bận.");
        break;
      }

      case "trinhHoSo": {
        const [maKeHoach = null, maCongViec = null, maDonViNhanDau] = args;
        const r = await pool.request()
          .input("MaKeHoach", sql.Int, maKeHoach ?? null)
          .input("MaCongViec", sql.Int, maCongViec ?? null)
          .input("MaNguoiTrinh", sql.Int, nextTkId)
          .input("MaDonViNhanDau", sql.Int, maDonViNhanDau)
          .output("MaHoSoOut", sql.BigInt)
          .execute("dbo.spTrinhHoSo");
        result = ok("Đã trình hồ sơ đề xuất phê duyệt.", Number(r.output.MaHoSoOut || 0));
        break;
      }

      case "xuLyHoSo": {
        const [maHoSo, maDonViXuLy, hanhDong, maDonViNhan = null, yKien = ""] = args;
        await pool.request()
          .input("MaHoSo", sql.BigInt, maHoSo)
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .input("MaDonViXuLy", sql.Int, maDonViXuLy)
          .input("HanhDong", sql.VarChar(10), hanhDong)
          .input("MaDonViNhan", sql.Int, maDonViNhan ?? null)
          .input("YKien", sql.NVarChar(2000), toNullableStr(yKien))
          .execute("dbo.spXuLyHoSo");
        result = ok("Đã ghi nhận xử lý hồ sơ.");
        break;
      }

      case "nopBaoCaoTapThe": {
        const [maCongViec, maDonVi, thucTeLuc, ketQua, lyDo = "", noiDung = ""] = args;
        const r = await pool.request()
          .input("MaCongViec", sql.Int, maCongViec)
          .input("MaDonVi", sql.Int, maDonVi)
          .input("ThucTeLuc", sql.DateTime2(0), parseSqlDt(thucTeLuc))
          .input("KetQua", sql.VarChar(20), ketQua)
          .input("LyDo", sql.NVarChar(1000), toNullableStr(lyDo))
          .input("NoiDung", sql.NVarChar(2000), toNullableStr(noiDung))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .output("MaBaoCaoOut", sql.BigInt)
          .execute("dbo.spNopBaoCaoTapThe");
        result = ok("Đã nộp báo cáo tập thể.", Number(r.output.MaBaoCaoOut || 0));
        break;
      }

      case "ghiNhanThamGiaThucTe": {
        const [maBaoCao, maQuanNhan, trangThai, lyDo = ""] = args;
        await pool.request()
          .input("MaBaoCao", sql.BigInt, maBaoCao)
          .input("MaQuanNhan", sql.Int, maQuanNhan)
          .input("TrangThai", sql.VarChar(6), trangThai)
          .input("LyDo", sql.NVarChar(500), trangThai === "COMAT" ? null : toNullableStr(lyDo))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .execute("dbo.spGhiNhanThamGiaThucTe");
        result = ok("Đã ghi nhận tham gia thực tế.");
        break;
      }

      case "themNhanXetCaNhan": {
        const [maBaoCao, maQuanNhan, loai, noiDung = ""] = args;
        if (!String(noiDung).trim()) return fail("Nội dung nhận xét không được để trống.");
        const newId = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("bc", sql.BigInt, maBaoCao)
            .input("qn", sql.Int, maQuanNhan)
            .input("loai", sql.VarChar(20), loai)
            .input("nd", sql.NVarChar(2000), String(noiDung).trim())
            .input("nx", sql.Int, nextTkId)
            .input("luc", sql.DateTime2(0), now)
            .query(`INSERT INTO dbo.NhanXetCaNhan (MaBaoCao, MaQuanNhan, Loai, NoiDung, MaNguoiNhanXet, NhanXetLuc)
                    VALUES (@bc, @qn, @loai, @nd, @nx, @luc);
                    SELECT CONVERT(bigint, SCOPE_IDENTITY()) AS Id;`);
          const id = Number(rs.recordset[0].Id);
          await insertLog(tx, nextTkId, now, "NHAN_XET_CN", "NHAN_XET_CA_NHAN", `${maBaoCao}:${maQuanNhan}`, loai);
          return id;
        });
        result = ok("Đã thêm nhận xét cá nhân.", newId);
        break;
      }

      case "danhGiaTapThe": {
        const [maBaoCao, maDonViDanhGia, hoanThanh, maMuc = null, lyDo = "", nhanXet = ""] = args;
        const okHt = Boolean(hoanThanh);
        if (okHt && String(lyDo || "").trim()) return fail("Đánh giá Hoàn thành không được kèm lý do không hoàn thành.");
        if (!okHt && (maMuc != null || !String(lyDo || "").trim())) {
          return fail("Đánh giá Không hoàn thành không chọn mức đánh giá và bắt buộc phải nhập lý do.");
        }
        const r = await pool.request()
          .input("MaBaoCao", sql.BigInt, maBaoCao)
          .input("MaDonViDanhGia", sql.Int, maDonViDanhGia)
          .input("HoanThanh", sql.Bit, okHt)
          .input("MaMuc", sql.Int, okHt ? (maMuc ?? null) : null)
          .input("LyDo", sql.NVarChar(1000), okHt ? null : toNullableStr(lyDo))
          .input("NhanXet", sql.NVarChar(2000), toNullableStr(nhanXet))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .output("MaDanhGiaOut", sql.BigInt)
          .execute("dbo.spDanhGiaTapThe");
        result = ok("Đã ghi nhận đánh giá tập thể.", Number(r.output.MaDanhGiaOut || 0));
        break;
      }

      case "nopBaoCaoCaNhan": {
        const [maViecNho, maQuanNhan, thucTeLuc, ketQua, lyDo = "", noiDung = ""] = args;
        const r = await pool.request()
          .input("MaViecNho", sql.Int, maViecNho)
          .input("MaQuanNhan", sql.Int, maQuanNhan)
          .input("ThucTeLuc", sql.DateTime2(0), parseSqlDt(thucTeLuc))
          .input("KetQua", sql.VarChar(20), ketQua)
          .input("LyDo", sql.NVarChar(1000), ketQua === "KHONG_HOAN_THANH" ? toNullableStr(lyDo) : null)
          .input("NoiDung", sql.NVarChar(2000), toNullableStr(noiDung))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .output("MaBaoCaoCaNhanOut", sql.BigInt)
          .execute("dbo.spNopBaoCaoCaNhan");
        result = ok("Đã nộp báo cáo cá nhân.", Number(r.output.MaBaoCaoCaNhanOut || 0));
        break;
      }

      case "danhGiaCaNhan": {
        const [maBaoCaoCaNhan, maDonViDanhGia, hoanThanh, maMuc = null, lyDo = "", nhanXet = ""] = args;
        const okHt = Boolean(hoanThanh);
        if (okHt && String(lyDo || "").trim()) return fail("Đánh giá Hoàn thành không được kèm lý do không hoàn thành.");
        if (!okHt && (maMuc != null || !String(lyDo || "").trim())) {
          return fail("Đánh giá Không hoàn thành không chọn mức và bắt buộc phải nhập lý do.");
        }
        const r = await pool.request()
          .input("MaBaoCaoCaNhan", sql.BigInt, maBaoCaoCaNhan)
          .input("MaDonViDanhGia", sql.Int, maDonViDanhGia)
          .input("HoanThanh", sql.Bit, okHt)
          .input("MaMuc", sql.Int, okHt ? (maMuc ?? null) : null)
          .input("LyDo", sql.NVarChar(1000), okHt ? null : toNullableStr(lyDo))
          .input("NhanXet", sql.NVarChar(2000), toNullableStr(nhanXet))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .output("MaDanhGiaCaNhanOut", sql.BigInt)
          .execute("dbo.spDanhGiaCaNhan");
        result = ok("Đã ghi nhận đánh giá cá nhân.", Number(r.output.MaDanhGiaCaNhanOut || 0));
        break;
      }

      case "themDonVi": {
        const [dv] = args;
        if (!dv?.kyHieu?.trim() || !dv?.tenDonVi?.trim()) return fail("Ký hiệu và tên đơn vị không được để trống.");
        const newId = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("kh", sql.NVarChar(30), dv.kyHieu.trim())
            .input("ten", sql.NVarChar(200), dv.tenDonVi.trim())
            .input("cap", sql.VarChar(10), dv.capDonVi)
            .input("cha", sql.Int, dv.maDonViCha ?? null)
            .input("hd", sql.Bit, dv.hoatDong !== false)
            .query(`INSERT INTO dbo.DonVi (KyHieu, TenDonVi, CapDonVi, MaDonViCha, HoatDong)
                    VALUES (@kh, @ten, @cap, @cha, @hd);
                    SELECT CONVERT(int, SCOPE_IDENTITY()) AS Id;`);
          const id = rs.recordset[0].Id;
          await insertLog(tx, nextTkId, now, "THEM_DON_VI", "DON_VI", id, dv.kyHieu.trim());
          return id;
        });
        result = ok("Đã thêm đơn vị mới.", newId);
        break;
      }

      case "suaDonVi": {
        const [dv] = args;
        if (!dv?.kyHieu?.trim() || !dv?.tenDonVi?.trim()) return fail("Ký hiệu và tên đơn vị không được để trống.");
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("id", sql.Int, dv.maDonVi)
            .input("kh", sql.NVarChar(30), dv.kyHieu.trim())
            .input("ten", sql.NVarChar(200), dv.tenDonVi.trim())
            .input("cap", sql.VarChar(10), dv.capDonVi)
            .input("cha", sql.Int, dv.maDonViCha ?? null)
            .input("hd", sql.Bit, dv.hoatDong !== false)
            .query("UPDATE dbo.DonVi SET KyHieu=@kh, TenDonVi=@ten, CapDonVi=@cap, MaDonViCha=@cha, HoatDong=@hd WHERE MaDonVi=@id; SELECT @@ROWCOUNT AS Cnt;");
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy đơn vị.");
          await insertLog(tx, nextTkId, now, "SUA_DON_VI", "DON_VI", dv.maDonVi, dv.kyHieu.trim());
        });
        result = ok("Đã cập nhật thông tin đơn vị.");
        break;
      }

      case "daoTrangThaiDonVi": {
        const [maDonVi] = args;
        await runInTx(pool, async (tx) => {
          const rs = await tx.request().input("id", sql.Int, maDonVi).query(
            "UPDATE dbo.DonVi SET HoatDong = CASE WHEN HoatDong=1 THEN 0 ELSE 1 END OUTPUT inserted.HoatDong WHERE MaDonVi=@id;"
          );
          if (!rs.recordset[0]) throw new Error("Không tìm thấy đơn vị.");
          await insertLog(tx, nextTkId, now, "TRANG_THAI_DV", "DON_VI", maDonVi, rs.recordset[0].HoatDong ? "Hoạt động" : "Ngừng hoạt động");
        });
        result = ok();
        break;
      }

      case "themQuanNhan": {
        const [qn, maDonViBanDau, tuLuc] = args;
        if (!qn?.soHieu?.trim() || !qn?.hoTen?.trim()) return fail("Số hiệu và họ tên quân nhân không được để trống.");
        const newId = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("sh", sql.NVarChar(30), qn.soHieu.trim())
            .input("ht", sql.NVarChar(150), qn.hoTen.trim())
            .input("cb", sql.Int, qn.maCapBac)
            .input("cv", sql.Int, qn.maChucVu)
            .query("INSERT INTO dbo.QuanNhan (SoHieu, HoTen, MaCapBac, MaChucVu, HoatDong) VALUES (@sh, @ht, @cb, @cv, 1); SELECT CONVERT(int, SCOPE_IDENTITY()) AS Id;");
          const qnId = rs.recordset[0].Id;
          await tx.request()
            .input("qn", sql.Int, qnId)
            .input("tu", sql.DateTime2(0), parseSqlDt(tuLuc))
            .input("dv", sql.Int, maDonViBanDau)
            .query("INSERT INTO dbo.QuaTrinhDonVi (MaQuanNhan, TuLuc, MaDonVi, DenLuc) VALUES (@qn, @tu, @dv, NULL);");
          await insertLog(tx, nextTkId, now, "THEM_QUAN_NHAN", "QUAN_NHAN", qnId, qn.soHieu.trim());
          return qnId;
        });
        result = ok("Đã thêm quân nhân mới.", newId);
        break;
      }

      case "dieuChuyenQuanNhan": {
        const [maQuanNhan, maDonViMoi, thoiDiem] = args;
        const td = parseSqlDt(thoiDiem);
        await runInTx(pool, async (tx) => {
          const curRs = await tx.request()
            .input("qn", sql.Int, maQuanNhan)
            .query("SELECT MaDonVi, TuLuc FROM dbo.QuaTrinhDonVi WHERE MaQuanNhan=@qn AND DenLuc IS NULL;");
          const cur = curRs.recordset[0];
          if (cur) {
            if (cur.TuLuc >= td) throw new Error("Thời điểm điều chuyển phải lớn hơn thời điểm bắt đầu ở đơn vị cũ.");
            if (cur.MaDonVi === maDonViMoi) throw new Error("Quân nhân hiện đang thuộc đơn vị này.");
            await tx.request()
              .input("den", sql.DateTime2(0), td)
              .input("qn", sql.Int, maQuanNhan)
              .query("UPDATE dbo.QuaTrinhDonVi SET DenLuc=@den WHERE MaQuanNhan=@qn AND DenLuc IS NULL;");
          }
          await tx.request()
            .input("qn", sql.Int, maQuanNhan)
            .input("tu", sql.DateTime2(0), td)
            .input("dv", sql.Int, maDonViMoi)
            .query("INSERT INTO dbo.QuaTrinhDonVi (MaQuanNhan, TuLuc, MaDonVi, DenLuc) VALUES (@qn, @tu, @dv, NULL);");
          await insertLog(tx, nextTkId, now, "DIEU_CHUYEN_DV", "QUAN_NHAN", maQuanNhan, `Đơn vị #${maDonViMoi}`);
        });
        result = ok("Đã cập nhật quá trình công tác đơn vị.");
        break;
      }

      case "themDanhMuc": {
        const [kind, ten = ""] = args;
        const t = String(ten).trim();
        if (!t) return fail("Tên danh mục không được để trống.");
        const map = {
          CAPBAC: { table: "CapBac", col: "TenCapBac", act: "THEM_CAP_BAC", obj: "CAP_BAC" },
          CHUCVU: { table: "ChucVu", col: "TenChucVu", act: "THEM_CHUC_VU", obj: "CHUC_VU" },
          MUCDG: { table: "MucDanhGia", col: "TenMuc", act: "THEM_MUC_DG", obj: "MUC_DANH_GIA" },
        };
        const cfg = map[kind];
        if (!cfg) return fail("Loại danh mục không hợp lệ.");
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("v", sql.NVarChar(100), t)
            .query(`INSERT INTO dbo.${cfg.table} (${cfg.col}) VALUES (@v); SELECT CONVERT(int, SCOPE_IDENTITY()) AS Id;`);
          await insertLog(tx, nextTkId, now, cfg.act, cfg.obj, rs.recordset[0].Id, t);
        });
        result = ok("Đã thêm danh mục mới.");
        break;
      }

      case "themTaiKhoan": {
        const [maQuanNhan, tenDangNhap = "", matKhau = ""] = args;
        const u = String(tenDangNhap).trim();
        if (!u || !matKhau) return fail("Tên đăng nhập và mật khẩu không được để trống.");
        const newId = await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("qn", sql.Int, maQuanNhan)
            .input("u", sql.NVarChar(100), u)
            .input("p", sql.VarChar(256), matKhau)
            .query("INSERT INTO dbo.TaiKhoan (MaQuanNhan, TenDangNhap, MatKhauBam, Khoa) VALUES (@qn, @u, @p, 0); SELECT CONVERT(int, SCOPE_IDENTITY()) AS Id;");
          const id = rs.recordset[0].Id;
          await insertLog(tx, nextTkId, now, "THEM_TAI_KHOAN", "TAI_KHOAN", id, u);
          return id;
        });
        result = ok("Đã tạo tài khoản mới.", newId);
        break;
      }

      case "daoKhoaTaiKhoan": {
        const [maTaiKhoan] = args;
        if (maTaiKhoan === nextTkId) return fail("Không thể tự khóa tài khoản đang đăng nhập.");
        await runInTx(pool, async (tx) => {
          const rs = await tx.request().input("id", sql.Int, maTaiKhoan).query(
            "UPDATE dbo.TaiKhoan SET Khoa = CASE WHEN Khoa=1 THEN 0 ELSE 1 END OUTPUT inserted.Khoa WHERE MaTaiKhoan=@id;"
          );
          if (!rs.recordset[0]) throw new Error("Không tìm thấy tài khoản.");
          await insertLog(tx, nextTkId, now, "KHOA_TAI_KHOAN", "TAI_KHOAN", maTaiKhoan, rs.recordset[0].Khoa ? "Khóa" : "Mở khóa");
        });
        result = ok();
        break;
      }

      case "capQuyen": {
        const [cq] = args;
        await runInTx(pool, async (tx) => {
          await tx.request()
            .input("tk", sql.Int, cq.maTaiKhoan)
            .input("cn", sql.VarChar(40), cq.maChucNang)
            .input("dv", sql.Int, cq.maDonViPhamVi)
            .input("bd", sql.Bit, Boolean(cq.baoGomCapDuoi))
            .query("INSERT INTO dbo.CapQuyen (MaTaiKhoan, MaChucNang, MaDonViPhamVi, BaoGomCapDuoi) VALUES (@tk, @cn, @dv, @bd);");
          await insertLog(tx, nextTkId, now, "CAP_QUYEN", "CAP_QUYEN", `${cq.maTaiKhoan}:${cq.maChucNang}:${cq.maDonViPhamVi}`, cq.baoGomCapDuoi ? "Bao gồm cấp dưới" : "Chỉ đơn vị này");
        });
        result = ok("Đã cấp quyền thành công.");
        break;
      }

      case "thuHoiQuyen": {
        const [maTaiKhoan, maChucNang, maDonViPhamVi] = args;
        await runInTx(pool, async (tx) => {
          const rs = await tx.request()
            .input("tk", sql.Int, maTaiKhoan)
            .input("cn", sql.VarChar(40), maChucNang)
            .input("dv", sql.Int, maDonViPhamVi)
            .query("DELETE FROM dbo.CapQuyen WHERE MaTaiKhoan=@tk AND MaChucNang=@cn AND MaDonViPhamVi=@dv; SELECT @@ROWCOUNT AS Cnt;");
          if (!rs.recordset[0]?.Cnt) throw new Error("Không tìm thấy phân quyền cần thu hồi.");
          await insertLog(tx, nextTkId, now, "THU_HOI_QUYEN", "CAP_QUYEN", `${maTaiKhoan}:${maChucNang}:${maDonViPhamVi}`, "Thu hồi quyền");
        });
        result = ok();
        break;
      }

      case "ghiNhanSaoLuu": {
        const [loai, batDau, ketThuc, thanhCong, viTriTep = "", maKiemTra = ""] = args;
        const r = await pool.request()
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .input("Loai", sql.VarChar(7), loai)
          .input("BatDau", sql.DateTime2(0), parseSqlDt(batDau))
          .input("KetThuc", sql.DateTime2(0), parseSqlDt(ketThuc))
          .input("ThanhCong", sql.Bit, thanhCong == null ? null : Boolean(thanhCong))
          .input("ViTriTep", sql.NVarChar(1000), String(viTriTep).trim())
          .input("MaKiemTra", sql.VarChar(128), toNullableStr(maKiemTra))
          .output("MaLanOut", sql.BigInt)
          .execute("dbo.spGhiNhanSaoLuu");
        result = ok("Đã ghi nhận lịch sử sao lưu.", Number(r.output.MaLanOut || 0));
        break;
      }

      default:
        return fail(`Nghiệp vụ '${action}' chưa được hỗ trợ trên SQL API.`);
    }

    const state = await loadFullStore(pool, nextTkId, systemDate);
    return { ...result, state };
  } catch (err) {
    const errNum = getSqlErrorNumber(err);
    return fail(formatSqlError(err), errNum === 51145);
  }
}
