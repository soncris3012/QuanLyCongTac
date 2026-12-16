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
    .input("td", sql.DateTime, thoiDiem)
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
        const rs = await pool.request()
          .input("id", sql.Int, nextTkId)
          .query("SELECT MatKhauBam FROM dbo.TaiKhoan WHERE MaTaiKhoan = @id;");
        const row = rs.recordset[0];
        if (!row) return fail("Tài khoản không hợp lệ.");
        if (row.MatKhauBam !== matKhauCu) return fail("Mật khẩu hiện tại không đúng.");
        await pool.request()
          .input("MaTaiKhoanDich", sql.Int, nextTkId)
          .input("MatKhauBamMoi", sql.NVarChar(255), matKhauMoi)
          .input("MaTaiKhoanThucHien", sql.Int, nextTkId)
          .execute("dbo.spDoiMatKhauTaiKhoan");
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
            .input("bd", sql.DateTime, parseSqlDt(kh.batDau))
            .input("kt", sql.DateTime, parseSqlDt(kh.ketThuc))
            .input("nhap", sql.DateTime, now)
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
            .input("bd", sql.DateTime, parseSqlDt(kh.batDau))
            .input("kt", sql.DateTime, parseSqlDt(kh.ketThuc))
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
            .input("bd", sql.DateTime, parseSqlDt(cv.batDau))
            .input("kt", sql.DateTime, parseSqlDt(cv.ketThuc))
            .input("ps", sql.DateTime, phatSinh)
            .input("nn", sql.Int, nextTkId)
            .input("nl", sql.DateTime, now)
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
            .input("bd", sql.DateTime, parseSqlDt(cv.batDau))
            .input("kt", sql.DateTime, parseSqlDt(cv.ketThuc))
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
                    VALUES (@mau, @dv, @thu, CAST(@gbd AS time), CAST(@gkt AS time), @tn, @dn, @hd);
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
                        GioBatDau=CAST(@gbd AS time), GioKetThuc=CAST(@gkt AS time),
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
            "UPDATE dbo.LichDinhKy SET HoatDong = CASE WHEN HoatDong=1 THEN 0 ELSE 1 END WHERE MaLich=@id; SELECT HoatDong FROM dbo.LichDinhKy WHERE MaLich=@id;"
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
          .input("BatDau", sql.DateTime, parseSqlDt(vn.batDau))
          .input("KetThuc", sql.DateTime, parseSqlDt(vn.ketThuc))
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
          .input("BatDau", sql.DateTime, parseSqlDt(lb.batDau))
          .input("KetThuc", sql.DateTime, parseSqlDt(lb.ketThuc))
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
          .input("ThucTeLuc", sql.DateTime, parseSqlDt(thucTeLuc))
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
            .input("luc", sql.DateTime, now)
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
          .input("ThucTeLuc", sql.DateTime, parseSqlDt(thucTeLuc))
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
        const r = await pool.request()
          .input("KyHieu", sql.NVarChar(30), dv.kyHieu.trim())
          .input("TenDonVi", sql.NVarChar(200), dv.tenDonVi.trim())
          .input("CapDonVi", sql.VarChar(10), dv.capDonVi)
          .input("MaDonViCha", sql.Int, dv.maDonViCha ?? null)
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .output("MaDonViOut", sql.Int)
          .execute("dbo.spThemDonVi");
        result = ok("Đã thêm đơn vị mới.", r.output.MaDonViOut || 0);
        break;
      }

      case "suaDonVi": {
        const [dv] = args;
        if (!dv?.kyHieu?.trim() || !dv?.tenDonVi?.trim()) return fail("Ký hiệu và tên đơn vị không được để trống.");
        await pool.request()
          .input("MaDonVi", sql.Int, dv.maDonVi)
          .input("KyHieu", sql.NVarChar(30), dv.kyHieu.trim())
          .input("TenDonVi", sql.NVarChar(200), dv.tenDonVi.trim())
          .input("CapDonVi", sql.VarChar(10), dv.capDonVi)
          .input("MaDonViCha", sql.Int, dv.maDonViCha ?? null)
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .execute("dbo.spSuaDonVi");
        result = ok("Đã cập nhật thông tin đơn vị.");
        break;
      }

      case "daoTrangThaiDonVi": {
        const [maDonVi] = args;
        await pool.request()
          .input("MaDonVi", sql.Int, maDonVi)
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .execute("dbo.spDaoTrangThaiDonVi");
        result = ok("Đã cập nhật trạng thái hoạt động đơn vị.");
        break;
      }

      case "themQuanNhan": {
        const [qn, maDonViBanDau, tuLuc] = args;
        if (!qn?.soHieu?.trim() || !qn?.hoTen?.trim()) return fail("Số hiệu và họ tên quân nhân không được để trống.");
        const r = await pool.request()
          .input("SoHieu", sql.NVarChar(30), qn.soHieu.trim())
          .input("HoTen", sql.NVarChar(150), qn.hoTen.trim())
          .input("MaCapBac", sql.Int, qn.maCapBac)
          .input("MaChucVu", sql.Int, qn.maChucVu)
          .input("MaDonVi", sql.Int, maDonViBanDau)
          .input("TuLuc", sql.DateTime, parseSqlDt(tuLuc))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .output("MaQuanNhanOut", sql.Int)
          .execute("dbo.spThemQuanNhan");
        result = ok("Đã thêm quân nhân mới.", r.output.MaQuanNhanOut || 0);
        break;
      }

      case "dieuChuyenQuanNhan": {
        const [maQuanNhan, maDonViMoi, thoiDiem] = args;
        await pool.request()
          .input("MaQuanNhan", sql.Int, maQuanNhan)
          .input("MaDonViMoi", sql.Int, maDonViMoi)
          .input("ThoiDiem", sql.DateTime, parseSqlDt(thoiDiem))
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .execute("dbo.spDieuChuyenQuanNhan");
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
        const r = await pool.request()
          .input("MaQuanNhan", sql.Int, maQuanNhan)
          .input("TenDangNhap", sql.NVarChar(100), u)
          .input("MatKhauBam", sql.NVarChar(255), matKhau)
          .input("MaTaiKhoanThucHien", sql.Int, nextTkId)
          .output("MaTaiKhoanOut", sql.Int)
          .execute("dbo.spTaoTaiKhoan");
        result = ok("Đã tạo tài khoản mới.", r.output.MaTaiKhoanOut || 0);
        break;
      }

      case "daoKhoaTaiKhoan": {
        const [maTaiKhoan] = args;
        if (maTaiKhoan === nextTkId) return fail("Không thể tự khóa tài khoản đang đăng nhập.");
        const curRs = await pool.request()
          .input("id", sql.Int, maTaiKhoan)
          .query("SELECT Khoa FROM dbo.TaiKhoan WHERE MaTaiKhoan = @id;");
        const cur = curRs.recordset[0];
        if (!cur) return fail("Không tìm thấy tài khoản.");
        const nextKhoa = !cur.Khoa;
        await pool.request()
          .input("MaTaiKhoanDich", sql.Int, maTaiKhoan)
          .input("Khoa", sql.Bit, nextKhoa)
          .input("MaTaiKhoanThucHien", sql.Int, nextTkId)
          .execute("dbo.spCapNhatTrangThaiTaiKhoan");
        result = ok(nextKhoa ? "Đã khóa tài khoản." : "Đã mở khóa tài khoản.");
        break;
      }

      case "datLaiMatKhau": {
        const [maTaiKhoanDich, matKhauMoi = ""] = args;
        if (String(matKhauMoi).trim().length < 4) return fail("Mật khẩu mới phải có ít nhất 4 ký tự.");
        await pool.request()
          .input("MaTaiKhoanDich", sql.Int, maTaiKhoanDich)
          .input("MatKhauBamMoi", sql.NVarChar(255), String(matKhauMoi).trim())
          .input("MaTaiKhoanThucHien", sql.Int, nextTkId)
          .execute("dbo.spDoiMatKhauTaiKhoan");
        result = ok("Đã đặt lại mật khẩu thành công.");
        break;
      }

      case "diemDanhNhanhTheoDonVi": {
        const [maBaoCao] = args;
        await pool.request()
          .input("MaBaoCao", sql.BigInt, maBaoCao)
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .execute("dbo.spDiemDanhNhanhTheoDonVi");
        result = ok("Đã điểm danh nhanh quân số Có mặt theo đơn vị.");
        break;
      }

      case "capQuyen": {
        const [cq] = args;
        await pool.request()
          .input("MaTaiKhoanDich", sql.Int, cq.maTaiKhoan)
          .input("MaChucNang", sql.VarChar(30), cq.maChucNang)
          .input("MaDonViPhamVi", sql.Int, cq.maDonViPhamVi)
          .input("BaoGomCapDuoi", sql.Bit, Boolean(cq.baoGomCapDuoi))
          .input("MaTaiKhoanThucHien", sql.Int, nextTkId)
          .execute("dbo.spCapQuyen");
        result = ok("Đã cấp quyền thành công.");
        break;
      }

      case "thuHoiQuyen": {
        const [maTaiKhoan, maChucNang, maDonViPhamVi] = args;
        await pool.request()
          .input("MaTaiKhoanDich", sql.Int, maTaiKhoan)
          .input("MaChucNang", sql.VarChar(30), maChucNang)
          .input("MaDonViPhamVi", sql.Int, maDonViPhamVi)
          .input("MaTaiKhoanThucHien", sql.Int, nextTkId)
          .execute("dbo.spThuHoiQuyen");
        result = ok("Đã thu hồi quyền.");
        break;
      }

      case "ghiNhanSaoLuu": {
        const [loai, batDau, ketThuc, thanhCong, viTriTep = "", maKiemTra = ""] = args;
        const r = await pool.request()
          .input("MaTaiKhoan", sql.Int, nextTkId)
          .input("Loai", sql.VarChar(7), loai)
          .input("BatDau", sql.DateTime, parseSqlDt(batDau))
          .input("KetThuc", sql.DateTime, parseSqlDt(ketThuc))
          .input("ThanhCong", sql.Bit, thanhCong == null ? null : Boolean(thanhCong))
          .input("ViTriTep", sql.NVarChar(1000), String(viTriTep).trim())
          .input("MaKiemTra", sql.VarChar(128), toNullableStr(maKiemTra))
          .output("MaLanOut", sql.BigInt)
          .execute("dbo.spGhiNhanSaoLuu");
        result = ok("Đã ghi nhận lịch sử sao lưu.", Number(r.output.MaLanOut || 0));
        break;
      }

      case "guiDeXuatKienNghi": {
        const [noiDungDeXuat = ""] = args;
        const tkRow = await pool.request().input("id", sql.Int, nextTkId).query("SELECT TenDangNhap FROM dbo.TaiKhoan WHERE MaTaiKhoan=@id;");
        const tenDangNhap = tkRow.recordset[0]?.TenDangNhap || "";
        const r = await pool.request()
          .input("TenDangNhap", sql.NVarChar(100), tenDangNhap)
          .input("NoiDungDeXuat", sql.NVarChar(2000), String(noiDungDeXuat).trim())
          .output("MaDeXuatOut", sql.BigInt)
          .execute("dexuat.spGuiDeXuatKienNghi");
        result = ok("Đã gửi đề xuất kiến nghị thành công.", Number(r.output.MaDeXuatOut || 0));
        break;
      }

      case "xuLyDeXuatKienNghi": {
        const [maDeXuat, hanhDong, yKien = ""] = args;
        const tkRow = await pool.request().input("id", sql.Int, nextTkId).query("SELECT TenDangNhap FROM dbo.TaiKhoan WHERE MaTaiKhoan=@id;");
        const tenDangNhap = tkRow.recordset[0]?.TenDangNhap || "";
        await pool.request()
          .input("MaDeXuat", sql.BigInt, maDeXuat)
          .input("TenDangNhap", sql.NVarChar(100), tenDangNhap)
          .input("HanhDong", sql.VarChar(10), hanhDong)
          .input("YKien", sql.NVarChar(2000), String(yKien || "").trim())
          .execute("dexuat.spXuLyDeXuatKienNghi");
        result = ok(hanhDong === "DUYET" ? "Đã phê duyệt đề xuất kiến nghị." : "Đã từ chối đề xuất kiến nghị.");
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
