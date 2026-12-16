import { LOP_SEEDS, CADET_SEEDS } from "./seedPersonnel.js";

// ============================================================================
// Dinh dang hien thi tieng Viet chuan (1:1 voi src/models/DomainModels.h)
// ============================================================================

export function formatCapDonVi(cap) {
  if (cap === "TIEUDOAN") return "Tiểu đoàn";
  if (cap === "DAIDOI") return "Đại đội";
  if (cap === "TRUNGDOI") return "Trung đội";
  if (cap === "LOPCN") return "Lớp chuyên ngành";
  if (cap === "TIEUDOI") return "Tiểu đội";
  return cap || "";
}

export function formatLoaiCongViec(loai) {
  if (loai === "KEHOACH") return "Kế hoạch";
  if (loai === "THUONGXUYEN") return "Thường xuyên";
  if (loai === "DOTXUAT") return "Đột xuất";
  return loai || "";
}

export function formatCheDoDanhGia(cheDo) {
  if (cheDo === "XACNHAN") return "Xác nhận";
  if (cheDo === "CHATLUONG") return "Chất lượng";
  return cheDo || "";
}

export function formatVaiTro(vaiTro) {
  if (vaiTro === "CHUTRI") return "Chủ trì";
  if (vaiTro === "PHOIHOP") return "Phối hợp";
  return vaiTro || "";
}

export function formatThuTrongTuan(thuISO) {
  switch (Number(thuISO)) {
    case 1: return "Thứ Hai";
    case 2: return "Thứ Ba";
    case 3: return "Thứ Tư";
    case 4: return "Thứ Năm";
    case 5: return "Thứ Sáu";
    case 6: return "Thứ Bảy";
    case 7: return "Chủ Nhật";
    default: return String(thuISO ?? "");
  }
}

export function formatHanhDongDuyet(hd) {
  if (hd === "MOI") return "Chờ tiếp nhận";
  if (hd === "TRINH") return "Trình hồ sơ";
  if (hd === "TIEPNHAN") return "Tiếp nhận";
  if (hd === "CHUYEN") return "Chuyển cấp trên";
  if (hd === "DUYET") return "Phê duyệt";
  if (hd === "TUCHOI") return "Từ chối";
  return hd || "";
}

export function formatKetQuaBaoCao(kq) {
  if (kq === "DANG_LAM") return "Đang thực hiện";
  if (kq === "HOAN_THANH") return "Hoàn thành";
  if (kq === "KHONG_HOAN_THANH") return "Không hoàn thành";
  return kq || "";
}

export function formatTrangThaiThamGia(tt) {
  if (tt === "COMAT") return "Có mặt";
  if (tt === "VANG") return "Vắng";
  if (tt === "MIEN") return "Miễn";
  return tt || "";
}

export function formatLoaiLichBan(lb) {
  if (lb === "CUNG") return "Bận cứng";
  if (lb === "MEM") return "Bận mềm";
  return lb || "";
}

export function formatLoaiNhanXet(loai) {
  if (loai === "TICHCUC") return "Tích cực";
  if (loai === "CANRUTKINHNGHIEM") return "Cần rút kinh nghiệm";
  return loai || "";
}

export function fmtDate(val) {
  if (!val) return "";
  const s = String(val).slice(0, 10);
  const [y, m, d] = s.split("-");
  if (!y || !m || !d) return s;
  return `${d}/${m}/${y}`;
}

export function fmtDateTime(val) {
  if (!val) return "";
  const s = String(val).replace(" ", "T");
  const datePart = s.slice(0, 10);
  const timePart = s.slice(11, 16) || "00:00";
  return `${fmtDate(datePart)} ${timePart}`;
}

export function fmtTime(val) {
  if (!val) return "";
  return String(val).slice(0, 5);
}

export function fmtShortDt(val) {
  if (!val) return "";
  const s = String(val).replace(" ", "T");
  const [, m, d] = s.slice(0, 10).split("-");
  const hm = s.slice(11, 16) || "00:00";
  return `${d}/${m} ${hm}`;
}

function nowSystemIso(systemDate = "2026-12-10") {
  const now = new Date();
  const hh = String(now.getHours()).padStart(2, "0");
  const mm = String(now.getMinutes()).padStart(2, "0");
  return `${systemDate}T${hh}:${mm}`;
}

function dayOfWeekISO(dateStr) {
  const [y, m, d] = dateStr.split("-").map(Number);
  const dt = new Date(Date.UTC(y, m - 1, d));
  const jsDay = dt.getUTCDay(); // 0=Sun..6=Sat
  return jsDay === 0 ? 7 : jsDay;
}

function addDaysIso(dateStr, days) {
  const [y, m, d] = dateStr.split("-").map(Number);
  const dt = new Date(Date.UTC(y, m - 1, d + days));
  const yy = dt.getUTCFullYear();
  const mm = String(dt.getUTCMonth() + 1).padStart(2, "0");
  const dd = String(dt.getUTCDate()).padStart(2, "0");
  return `${yy}-${mm}-${dd}`;
}

function diffDaysIso(fromStr, toStr) {
  const [y1, m1, d1] = fromStr.split("-").map(Number);
  const [y2, m2, d2] = toStr.split("-").map(Number);
  return Math.round((Date.UTC(y2, m2 - 1, d2) - Date.UTC(y1, m1 - 1, d1)) / 86400000);
}

export function exportRowsToCsv(headers, rows, filename) {
  const esc = (v) => `"${String(v ?? "").replaceAll('"', '""')}"`;
  const lines = [headers.map(esc).join(",")];
  for (const r of rows) {
    lines.push(r.map(esc).join(","));
  }
  const bom = "\uFEFF";
  const blob = new Blob([bom + lines.join("\r\n")], { type: "text/csv;charset=utf-8;" });
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
  URL.revokeObjectURL(url);
}

function ok(message = "", createdId = 0) {
  return { ok: true, requiresSoftConflictConfirm: false, message, createdId };
}

function fail(message, requiresSoftConflictConfirm = false) {
  return { ok: false, requiresSoftConflictConfirm, message, createdId: 0 };
}

// ============================================================================
// MockRepository - 1:1 port of C++ Data::MockRepository
// ============================================================================

export function createInitialStore() {
  const s = {
    systemDate: "2026-12-10",
    currentTaiKhoanId: 1,
    seq: {
      capBac: 1,
      chucVu: 1,
      donVi: 1,
      quanNhan: 1,
      taiKhoan: 1,
      keHoach: 1,
      mau: 1,
      lich: 1,
      congViec: 1,
      viecNho: 1,
      lichBan: 1,
      hoSo: 1,
      baoCaoTT: 1,
      mucDanhGia: 1,
      danhGiaTT: 1,
      nhanXetCN: 1,
      baoCaoCN: 1,
      danhGiaCN: 1,
      nhatKy: 1,
      saoLuu: 1,
      deXuat: 1,
      lichSuDeXuat: 1,
    },
    capBacs: [],
    chucVus: [],
    mucDanhGias: [],
    chucNangs: [
      { maChucNang: "TRINH_HO_SO", tenChucNang: "Trình hồ sơ đề xuất phê duyệt" },
      { maChucNang: "XU_LY_HO_SO", tenChucNang: "Tiếp nhận, chuyển tiếp, duyệt và từ chối hồ sơ" },
      { maChucNang: "SINH_LICH_DINH_KY", tenChucNang: "Sinh công việc từ lịch định kỳ" },
      { maChucNang: "PHAN_CONG", tenChucNang: "Phân công đơn vị, cá nhân và cập nhật lịch bận" },
      { maChucNang: "NOP_BAO_CAO", tenChucNang: "Nộp báo cáo tập thể, tham gia thực tế và cá nhân" },
      { maChucNang: "DANH_GIA", tenChucNang: "Đánh giá kết quả công việc tập thể và cá nhân" },
      { maChucNang: "QUAN_TRI_SAO_LUU", tenChucNang: "Ghi nhận và theo dõi lịch sử sao lưu phục hồi" },
      { maChucNang: "QUAN_TRI_TAI_KHOAN", tenChucNang: "Tạo, khóa/mở khóa và đặt lại mật khẩu tài khoản" },
      { maChucNang: "QUAN_TRI_PHAN_QUYEN", tenChucNang: "Cấp và thu hồi quyền chức năng theo phạm vi đơn vị" },
      { maChucNang: "QUAN_LY_DON_VI", tenChucNang: "Quản lý cây đơn vị và trạng thái hoạt động đơn vị" },
      { maChucNang: "QUAN_LY_QUAN_SO", tenChucNang: "Quản lý quân nhân, quá trình công tác và nhân sự đơn vị" },
    ],
    donVis: [],
    quanNhans: [],
    quaTrinhDonVis: [],
    taiKhoans: [],
    capQuyens: [],
    keHoachs: [],
    mauCongViecs: [],
    lichDinhKys: [],
    congViecs: [],
    phanCongDonVis: [],
    trienKhais: [],
    viecNhos: [],
    phanCongCaNhans: [],
    lichBans: [],
    hoSoDeXuats: [],
    lichSuDuyets: [],
    baoCaoTapThes: [],
    thamGiaThucTes: [],
    danhGiaTapThes: [],
    nhanXetCaNhans: [],
    baoCaoCaNhans: [],
    danhGiaCaNhans: [],
    nhatKys: [],
    lichSuSaoLuus: [],
    deXuatKienNghis: [],
    lichSuXuLyDeXuats: [],
  };

  for (const name of [
    "Chưa cập nhật", "Binh nhì", "Binh nhất", "Hạ sĩ", "Trung sĩ", "Thượng sĩ",
    "Thiếu úy", "Trung úy", "Đại úy", "Thiếu tá", "Trung tá", "Thượng tá",
  ]) {
    s.capBacs.push({ maCapBac: s.seq.capBac++, tenCapBac: name });
  }

  for (const name of [
    "Học viên", "Tiểu đội trưởng", "Lớp phó", "Lớp trưởng", "Trung đội trưởng",
    "Đại đội trưởng", "Phó Đại đội trưởng", "Tiểu đoàn trưởng", "Phó Tiểu đoàn trưởng",
  ]) {
    s.chucVus.push({ maChucVu: s.seq.chucVu++, tenChucVu: name });
  }

  for (const name of ["Xuất sắc", "Giỏi", "Khá", "Đạt yêu cầu"]) {
    s.mucDanhGias.push({ maMuc: s.seq.mucDanhGia++, tenMuc: name });
  }

  const addDonVi = (kyHieu, tenDonVi, capDonVi, maDonViCha = null) => {
    const dv = { maDonVi: s.seq.donVi++, kyHieu, tenDonVi, capDonVi, maDonViCha, hoatDong: true };
    s.donVis.push(dv);
    return dv.maDonVi;
  };

  const dvD1 = addDonVi("d1", "Tiểu đoàn 1", "TIEUDOAN", null);
  const dvC157 = addDonVi("c157", "Đại đội 157", "DAIDOI", dvD1);
  const dvC158 = addDonVi("c158", "Đại đội 158", "DAIDOI", dvD1);
  const dvC159 = addDonVi("c159", "Đại đội 159", "DAIDOI", dvD1);
  const dvC160 = addDonVi("c160", "Đại đội 160", "DAIDOI", dvD1);
  const dvCCLC = addDonVi("cCLC", "Đại đội Chất lượng cao", "DAIDOI", dvD1);

  const chaMap = { dvC157, dvC158, dvC159, dvC160, dvCCLC };
  for (const l of LOP_SEEDS) {
    addDonVi(l.kyHieu, l.ten, "LOPCN", chaMap[l.chaKey]);
  }

  const addOfficer = (soHieu, hoTen, maCapBac, maChucVu, maDonVi) => {
    const qn = { maQuanNhan: s.seq.quanNhan++, soHieu, hoTen, maCapBac, maChucVu, hoatDong: true };
    s.quanNhans.push(qn);
    s.quaTrinhDonVis.push({ maQuanNhan: qn.maQuanNhan, tuLuc: "2024-01-01T00:00", maDonVi, denLuc: null });
    return qn.maQuanNhan;
  };

  const qnTDT = addOfficer("CB-001", "Nguyễn Văn Hùng", 11, 8, dvD1);
  const qnPTDT = addOfficer("CB-002", "Trần Quốc Bảo", 10, 9, dvD1);
  const qnC157 = addOfficer("CB-003", "Lê Minh Tuấn", 9, 6, dvC157);
  const qnC158 = addOfficer("CB-004", "Phạm Đức Long", 9, 6, dvC158);
  const qnC159 = addOfficer("CB-005", "Hoàng Thanh Sơn", 9, 6, dvC159);
  const qnC160 = addOfficer("CB-006", "Vũ Văn Nam", 9, 6, dvC160);
  const qnCCLC = addOfficer("CB-007", "Đỗ Quang Minh", 9, 6, dvCCLC);

  const addAccount = (maQuanNhan, tenDangNhap, matKhauBam) => {
    const tk = { maTaiKhoan: s.seq.taiKhoan++, maQuanNhan, tenDangNhap, matKhauBam, khoa: false };
    s.taiKhoans.push(tk);
    return tk.maTaiKhoan;
  };

  const tkD1 = addAccount(qnTDT, "tieudoan1", "123456");
  const tkKH = addAccount(qnPTDT, "canbo.d1", "123456");
  const tkC157 = addAccount(qnC157, "daidoi157", "123456");
  const tkC158 = addAccount(qnC158, "daidoi158", "123456");
  const tkC159 = addAccount(qnC159, "daidoi159", "123456");
  const tkC160 = addAccount(qnC160, "daidoi160", "123456");
  const tkCCLC = addAccount(qnCCLC, "daidoiclc", "123456");
  s.currentTaiKhoanId = tkD1;

  for (const cn of s.chucNangs) {
    s.capQuyens.push({ maTaiKhoan: tkD1, maChucNang: cn.maChucNang, maDonViPhamVi: dvD1, baoGomCapDuoi: true });
  }
  for (const fn of ["TRINH_HO_SO", "XU_LY_HO_SO", "SINH_LICH_DINH_KY", "PHAN_CONG", "NOP_BAO_CAO", "DANH_GIA", "QUAN_LY_DON_VI", "QUAN_LY_QUAN_SO"]) {
    s.capQuyens.push({ maTaiKhoan: tkKH, maChucNang: fn, maDonViPhamVi: dvD1, baoGomCapDuoi: true });
  }
  for (const [tk, dv] of [[tkC157, dvC157], [tkC158, dvC158], [tkC159, dvC159], [tkC160, dvC160], [tkCCLC, dvCCLC]]) {
    s.capQuyens.push({ maTaiKhoan: tk, maChucNang: "TRINH_HO_SO", maDonViPhamVi: dv, baoGomCapDuoi: true });
    s.capQuyens.push({ maTaiKhoan: tk, maChucNang: "XU_LY_HO_SO", maDonViPhamVi: dv, baoGomCapDuoi: false });
    s.capQuyens.push({ maTaiKhoan: tk, maChucNang: "PHAN_CONG", maDonViPhamVi: dv, baoGomCapDuoi: true });
    s.capQuyens.push({ maTaiKhoan: tk, maChucNang: "NOP_BAO_CAO", maDonViPhamVi: dv, baoGomCapDuoi: true });
    s.capQuyens.push({ maTaiKhoan: tk, maChucNang: "DANH_GIA", maDonViPhamVi: dv, baoGomCapDuoi: true });
    s.capQuyens.push({ maTaiKhoan: tk, maChucNang: "QUAN_LY_DON_VI", maDonViPhamVi: dv, baoGomCapDuoi: true });
    s.capQuyens.push({ maTaiKhoan: tk, maChucNang: "QUAN_LY_QUAN_SO", maDonViPhamVi: dv, baoGomCapDuoi: true });
  }

  const dvByKyHieu = new Map(s.donVis.map((d) => [d.kyHieu.toLowerCase(), d]));
  for (const row of CADET_SEEDS) {
    const lop = dvByKyHieu.get(row.kyHieuLop.toLowerCase());
    if (!lop) continue;
    const qn = { maQuanNhan: s.seq.quanNhan++, soHieu: row.soHieu, hoTen: row.hoTen, maCapBac: 1, maChucVu: 1, hoatDong: true };
    s.quanNhans.push(qn);
    s.quaTrinhDonVis.push({ maQuanNhan: qn.maQuanNhan, tuLuc: `${row.tuLucIso}T00:00`, maDonVi: lop.maDonVi, denLuc: null });
  }

  // 1. MauCongViec
  const addMau = (tenMau, noiDungMau, cheDoDanhGia) => {
    const m = { maMau: s.seq.mau++, tenMau, noiDungMau, cheDoDanhGia };
    s.mauCongViecs.push(m);
    return m.maMau;
  };
  const m1 = addMau("Sinh hoạt tuần", "Tổ chức sinh hoạt, đánh giá kết quả tuần, triển khai nhiệm vụ tuần tới.", "CHATLUONG");
  const m2 = addMau("Vệ sinh doanh trại", "Tổng dọn vệ sinh khu vực ở, khuôn viên, hành lang, nhà ăn.", "XACNHAN");
  const m3 = addMau("Kiểm tra nội vụ", "Kiểm tra trật tự nội vụ, vệ sinh, sắp xếp quân tư trang.", "CHATLUONG");
  const m4 = addMau("Trực ban, trực nhật", "Tổ chức lực lượng trực ban, trực nhật theo phân công.", "XACNHAN");
  const m5 = addMau("Kiểm tra quản trị trang bị", "Kiểm tra, thống kê, bảo quản quân trang, quân dụng.", "CHATLUONG");
  addMau("Sinh hoạt chính trị", "Tổ chức sinh hoạt chính trị, quán triệt chỉ thị, nghị quyết.", "CHATLUONG");
  const m7 = addMau("Vệ sinh khu vực", "Vệ sinh khu vực giảng đường, sân bãi và khu sinh hoạt chung.", "XACNHAN");

  // 2. LichDinhKy
  const addLich = (maMau, maDonVi, thuTrongTuan, gioBatDau, gioKetThuc, tuNgay, denNgay, hoatDong) => {
    const l = { maLich: s.seq.lich++, maMau, maDonVi, thuTrongTuan, gioBatDau, gioKetThuc, tuNgay, denNgay, hoatDong };
    s.lichDinhKys.push(l);
    return l.maLich;
  };
  addLich(m1, dvD1, 1, "19:00", "20:30", "2026-12-01", "2026-12-31", true);
  const l2 = addLich(m2, dvC157, 2, "16:30", "17:30", "2026-12-01", "2026-12-31", true);
  addLich(m3, dvC158, 4, "20:00", "21:00", "2026-12-03", "2026-12-31", true);
  const l4 = addLich(m7, dvC159, 5, "16:30", "17:30", "2026-12-04", "2026-12-25", true);
  addLich(m4, dvC160, 6, "08:00", "10:00", "2026-12-06", "2026-12-27", true);
  addLich(m5, dvCCLC, 3, "20:00", "21:00", "2026-12-02", "2026-12-30", true);

  // 3. KeHoach
  const addKH = (soKeHoach, tenKeHoach, noiDung, maDonViLap, maNguoiLap, batDau, ketThuc, nhapLuc) => {
    const k = { maKeHoach: s.seq.keHoach++, soKeHoach, tenKeHoach, noiDung, maDonViLap, maNguoiLap, batDau, ketThuc, nhapLuc };
    s.keHoachs.push(k);
    return k.maKeHoach;
  };
  const kh1 = addKH("KH-12/001", "Kế hoạch công tác tháng 12/2026", "Triển khai toàn diện nhiệm vụ quản lý, học tập, rèn luyện tháng 12/2026 của Tiểu đoàn 1.", dvD1, tkKH, "2026-12-01T07:00", "2026-12-31T17:30", "2026-12-01T08:00");
  const kh2 = addKH("KH-12/002", "Kế hoạch sinh hoạt tuần 1 (30/11 - 06/12/2026)", "Tổ chức sinh hoạt rút kinh nghiệm tuần đầu tháng 12 và phổ biến lịch công tác tuần tới.", dvD1, tkKH, "2026-11-30T19:00", "2026-12-06T21:00", "2026-12-01T08:30");
  const kh3 = addKH("KH-12/003", "Kế hoạch vệ sinh doanh trại tháng 12/2026", "Phân công các đại đội tổng dọn vệ sinh doanh trại, cảnh quan môi trường.", dvD1, tkKH, "2026-12-01T07:00", "2026-12-31T17:00", "2026-12-03T09:00");
  addKH("KH-12/004", "Kế hoạch kiểm tra nội vụ tháng 12/2026", "Kiểm tra trật tự nội vụ vệ sinh tại các phòng ở và giảng đường.", dvC158, tkC158, "2026-12-01T07:00", "2026-12-31T21:00", "2026-12-03T14:00");
  const kh5 = addKH("KH-12/005", "Kế hoạch huấn luyện điều lệnh tuần 2", "Huấn luyện điều lệnh đội ngũ cho các lớp chuyên ngành thuộc Đại đội 157.", dvC157, tkC157, "2026-12-07T14:00", "2026-12-13T17:00", "2026-12-05T10:00");
  const kh6 = addKH("KH-12/006", "Kế hoạch trực ban, trực nhật tháng 12/2026", "Bố trí lịch trực ban nội vụ Tiểu đoàn và trực nhật các Đại đội.", dvD1, tkKH, "2026-12-01T06:00", "2026-12-31T22:00", "2026-12-05T15:00");
  const kh7 = addKH("KH-12/007", "Kế hoạch công tác thi đua, khen thưởng", "Bình xét thi đua, khen thưởng tổng kết cuối học kỳ I năm học 2026-2027.", dvD1, tkKH, "2026-12-10T08:00", "2026-12-31T17:00", "2026-12-08T09:00");

  // 4. CongViec
  const addCV = (soCongViec, maKeHoach, maDonViQuanLy, tenCongViec, noiDung, loai, maLich, ngayLich, cheDoDanhGia, batDau, ketThuc, phatSinhLuc, maNguoiNhap, nhapLuc) => {
    const c = { maCongViec: s.seq.congViec++, soCongViec, maKeHoach, maDonViQuanLy, tenCongViec, noiDung, loai, maLich, ngayLich, cheDoDanhGia, batDau, ketThuc, phatSinhLuc, maNguoiNhap, nhapLuc };
    s.congViecs.push(c);
    return c.maCongViec;
  };
  const cv1 = addCV("CV-12/001", kh2, dvD1, "Sinh hoạt tuần", "Sinh hoạt giao ban đánh giá kết quả thực hiện nhiệm vụ tuần 1 tháng 12.", "KEHOACH", null, null, "CHATLUONG", "2026-11-30T19:00", "2026-12-06T20:30", null, tkKH, "2026-12-01T08:30");
  const cv2 = addCV("CV-12/002", null, dvC157, "Vệ sinh doanh trại (01/12/2026)", "Tổng dọn vệ sinh khu vực ở, khuôn viên, hành lang, nhà ăn.", "THUONGXUYEN", l2, "2026-12-01", "XACNHAN", "2026-12-01T16:30", "2026-12-01T17:30", null, tkD1, "2026-12-01T09:00");
  addCV("CV-12/003", kh3, dvC158, "Kiểm tra nội vụ", "Kiểm tra nền nếp chính quy, sắp xếp nội vụ tại khu nhà ở Đại đội 158.", "KEHOACH", null, null, "CHATLUONG", "2026-12-05T08:00", "2026-12-05T11:30", null, tkD1, "2026-12-03T09:15");
  addCV("CV-12/004", null, dvC159, "Vệ sinh khu vực (04/12/2026)", "Vệ sinh khu vực giảng đường, sân bãi và khu sinh hoạt chung.", "THUONGXUYEN", l4, "2026-12-04", "XACNHAN", "2026-12-04T16:30", "2026-12-04T17:30", null, tkD1, "2026-12-04T08:00");
  const cv5 = addCV("CV-12/005", kh6, dvC160, "Trực ban, trực nhật tháng 12", "Duy trì nghiêm chế độ trực ban, trực nhật bảo đảm an toàn đơn vị.", "KEHOACH", null, null, "XACNHAN", "2026-12-06T07:00", "2026-12-06T21:00", null, tkKH, "2026-12-05T15:20");
  const cv6 = addCV("CV-12/006", kh1, dvCCLC, "Kiểm tra quản trị trang bị", "Kiểm tra, rà soát sổ sách, quân trang, trang bị học tập Đại đội Chất lượng cao.", "KEHOACH", null, null, "CHATLUONG", "2026-12-04T14:00", "2026-12-04T17:00", null, tkKH, "2026-12-01T10:00");
  addCV("CV-12/007", kh7, dvD1, "Sinh hoạt chính trị, tư tưởng", "Tổ chức sinh hoạt chính trị, tổng kết phong trào thi đua quyết thắng.", "KEHOACH", null, null, "CHATLUONG", "2026-12-12T19:00", "2026-12-12T21:00", null, tkD1, "2026-12-08T09:30");
  const cv8 = addCV("CV-12/008", null, dvD1, "Bảo đảm phục vụ đoàn kiểm tra Học viện", "Nhiệm vụ đột xuất đón và phục vụ đoàn công tác Học viện kiểm tra Tiểu đoàn.", "DOTXUAT", null, null, "CHATLUONG", "2026-12-11T08:00", "2026-12-11T11:30", "2026-12-09T15:00", tkD1, "2026-12-09T15:05");
  addCV("CV-12/009", kh5, dvC157, "Luyện tập điều lệnh đội ngũ từng người", "Tổ chức luyện tập điều lệnh đội ngũ theo phân đội.", "KEHOACH", null, null, "CHATLUONG", "2026-12-08T14:00", "2026-12-10T17:00", null, tkC157, "2026-12-05T10:30");
  addCV("CV-12/010", null, dvC160, "Khắc phục sự cố đường truyền phòng máy", "Phối hợp kiểm tra, khôi phục đường truyền mạng học tập tại giảng đường.", "DOTXUAT", null, null, "XACNHAN", "2026-12-10T13:30", "2026-12-10T17:00", "2026-12-10T07:15", tkD1, "2026-12-10T07:20");

  // 5. HoSoDeXuat & LichSuDuyet
  const addHoSo = (maKeHoach, maCongViec, maNguoiTrinh, maDonViNhanDau, trinhLuc) => {
    const hs = { maHoSo: s.seq.hoSo++, maKeHoach, maCongViec, maNguoiTrinh, maDonViNhanDau, trinhLuc };
    s.hoSoDeXuats.push(hs);
    return hs.maHoSo;
  };
  const addBuoc = (maHoSo, soBuoc, maNguoiXuLy, maDonViXuLy, hanhDong, maDonViNhan, thoiDiem, yKien) => {
    s.lichSuDuyets.push({ maHoSo, soBuoc, maNguoiXuLy, maDonViXuLy, hanhDong, maDonViNhan, thoiDiem, yKien });
  };
  const hs1 = addHoSo(kh1, null, tkKH, dvD1, "2026-12-01T08:15");
  addBuoc(hs1, 1, tkD1, dvD1, "TIEPNHAN", null, "2026-12-01T08:30", "Tiếp nhận kế hoạch công tác tháng 12/2026.");
  addBuoc(hs1, 2, tkD1, dvD1, "DUYET", null, "2026-12-01T09:00", "Phê duyệt triển khai thực hiện trong toàn Tiểu đoàn.");
  const hs2 = addHoSo(kh2, null, tkKH, dvD1, "2026-12-01T08:45");
  addBuoc(hs2, 1, tkD1, dvD1, "TIEPNHAN", null, "2026-12-01T08:50", "Tiếp nhận hồ sơ.");
  addBuoc(hs2, 2, tkD1, dvD1, "DUYET", null, "2026-12-01T09:10", "Đồng ý tổ chức sinh hoạt tuần.");
  const hs3 = addHoSo(kh3, null, tkKH, dvD1, "2026-12-03T09:30");
  addBuoc(hs3, 1, tkD1, dvD1, "TIEPNHAN", null, "2026-12-03T10:00", "Đang rà soát chỉ tiêu phân công các đại đội.");
  const hs4 = addHoSo(kh6, null, tkKH, dvD1, "2026-12-05T15:30");
  addBuoc(hs4, 1, tkD1, dvD1, "DUYET", null, "2026-12-05T16:00", "Phê duyệt lịch trực ban, trực nhật.");
  addHoSo(kh7, null, tkKH, dvD1, "2026-12-08T10:00");
  const hs6 = addHoSo(null, cv8, tkKH, dvD1, "2026-12-09T15:15");
  addBuoc(hs6, 1, tkD1, dvD1, "TIEPNHAN", null, "2026-12-09T15:20", "Tiếp nhận nhiệm vụ đột xuất.");
  addBuoc(hs6, 2, tkD1, dvD1, "DUYET", null, "2026-12-09T15:30", "Phê duyệt triển khai khẩn.");

  // 6. PhanCongDonVi
  s.phanCongDonVis.push(
    { maCongViec: cv1, maDonVi: dvD1, vaiTro: "CHUTRI", maDonViGiao: dvD1, noiDungPhanViec: "Chủ trì tổ chức sinh hoạt tuần chung toàn Tiểu đoàn.", maNguoiPhuTrach: 1, giaoLuc: "2026-12-01T09:15" },
    { maCongViec: cv1, maDonVi: dvC160, vaiTro: "PHOIHOP", maDonViGiao: dvD1, noiDungPhanViec: "Chuẩn bị hội trường, âm thanh và báo cáo sĩ số đại đội.", maNguoiPhuTrach: 6, giaoLuc: "2026-12-01T09:20" },
    { maCongViec: cv2, maDonVi: dvC157, vaiTro: "CHUTRI", maDonViGiao: dvC157, noiDungPhanViec: "Tổ chức tổng dọn vệ sinh khu nhà ở và sân Đại đội 157.", maNguoiPhuTrach: 3, giaoLuc: "2026-12-01T09:10" },
    { maCongViec: cv6, maDonVi: dvCCLC, vaiTro: "CHUTRI", maDonViGiao: dvD1, noiDungPhanViec: "Chủ trì kiểm kê quân trang, trang bị học tập tại Đại đội Chất lượng cao.", maNguoiPhuTrach: 7, giaoLuc: "2026-12-01T10:30" },
    { maCongViec: cv5, maDonVi: dvC160, vaiTro: "CHUTRI", maDonViGiao: dvD1, noiDungPhanViec: "Tổ chức trực ban nội vụ theo ca trực quy định.", maNguoiPhuTrach: 6, giaoLuc: "2026-12-05T16:15" },
    { maCongViec: cv8, maDonVi: dvC160, vaiTro: "CHUTRI", maDonViGiao: dvD1, noiDungPhanViec: "Chuẩn bị phòng họp, tài liệu và lực lượng đón đoàn kiểm tra.", maNguoiPhuTrach: 6, giaoLuc: "2026-12-09T15:45" },
    { maCongViec: cv8, maDonVi: dvC159, vaiTro: "PHOIHOP", maDonViGiao: dvC160, noiDungPhanViec: "Bảo đảm vệ sinh cảnh quan tuyến đường trục chính.", maNguoiPhuTrach: 5, giaoLuc: "2026-12-09T16:00" }
  );

  const findQnId = (soHieu) => s.quanNhans.find((q) => q.soHieu === soHieu)?.maQuanNhan || 1;
  const qnHV001 = findQnId("HV-001");
  const qnHV002 = findQnId("HV-002");
  const qnHV253 = findQnId("HV-253");
  const qnHV254 = findQnId("HV-254");
  const qnHV255 = findQnId("HV-255");
  const qnHV271 = findQnId("HV-271");

  const addVN = (maCongViec, maDonVi, maViecNhoCha, tenViecNho, noiDung, batDau, ketThuc, maNguoiTao) => {
    const v = { maViecNho: s.seq.viecNho++, maCongViec, maDonVi, maViecNhoCha, tenViecNho, noiDung, batDau, ketThuc, maNguoiTao, taoLuc: "2026-12-09T16:15" };
    s.viecNhos.push(v);
    return v.maViecNho;
  };
  const vn1 = addVN(cv8, dvC160, null, "Chuẩn bị hội trường và trình chiếu", "Kiểm tra máy chiếu, âm thanh, sắp xếp bàn ghế phòng họp Tiểu đoàn.", "2026-12-11T08:00", "2026-12-11T09:30", tkD1);
  const vn2 = addVN(cv8, dvC160, vn1, "Kiểm tra hệ thống âm thanh, micro", "Thử mic không dây và chuẩn bị slide báo cáo Tiểu đoàn.", "2026-12-11T08:00", "2026-12-11T08:45", tkD1);
  const vn3 = addVN(cv2, dvC157, null, "Tổng vệ sinh hành lang tầng 2", "Quét dọn, lau chùi hành lang, cầu thang và khu vực sinh hoạt chung.", "2026-12-01T16:30", "2026-12-01T17:30", tkC157);

  s.phanCongCaNhans.push(
    { maViecNho: vn1, maQuanNhan: qnHV253, giaoLuc: "2026-12-09T16:20" },
    { maViecNho: vn2, maQuanNhan: qnHV254, giaoLuc: "2026-12-09T16:25" },
    { maViecNho: vn3, maQuanNhan: qnHV001, giaoLuc: "2026-12-01T14:00" },
    { maViecNho: vn3, maQuanNhan: qnHV002, giaoLuc: "2026-12-01T14:00" }
  );

  s.lichBans.push(
    { maLichBan: s.seq.lichBan++, maQuanNhan: qnHV255, batDau: "2026-12-11T08:00", ketThuc: "2026-12-11T10:00", loaiBan: "CUNG", lyDo: "Thi kết thúc học phần Xác suất thống kê tại giảng đường H1.", maNguoiNhap: tkD1, nhapLuc: "2026-12-08T10:00" },
    { maLichBan: s.seq.lichBan++, maQuanNhan: qnHV271, batDau: "2026-12-11T08:30", ketThuc: "2026-12-11T10:30", loaiBan: "MEM", lyDo: "Tham gia tập huấn đội văn nghệ xung kích.", maNguoiNhap: tkD1, nhapLuc: "2026-12-09T11:00" }
  );

  // 8. BaoCaoTapThe, ThamGiaThucTe, DanhGiaTapThe, NhanXetCaNhan
  const bc1 = s.seq.baoCaoTT++;
  s.baoCaoTapThes.push({ maBaoCao: bc1, maCongViec: cv1, maDonVi: dvD1, lanBaoCao: 1, thucTeLuc: "2026-12-06T20:30", ketQua: "HOAN_THANH", lyDo: "", noiDung: "Đã tổ chức sinh hoạt tuần nghiêm túc, đúng thành phần, quán triệt đầy đủ nhiệm vụ tuần mới.", maNguoiNhap: tkD1, nhapLuc: "2026-12-06T21:00" });
  const bc2 = s.seq.baoCaoTT++;
  s.baoCaoTapThes.push({ maBaoCao: bc2, maCongViec: cv2, maDonVi: dvC157, lanBaoCao: 1, thucTeLuc: "2026-12-01T17:30", ketQua: "HOAN_THANH", lyDo: "", noiDung: "Toàn Đại đội hoàn thành tổng dọn vệ sinh doanh trại sạch sẽ, gọn gàng.", maNguoiNhap: tkC157, nhapLuc: "2026-12-01T17:45" });

  s.thamGiaThucTes.push(
    { maBaoCao: bc1, maQuanNhan: qnHV253, trangThai: "COMAT", lyDo: "" },
    { maBaoCao: bc1, maQuanNhan: qnHV254, trangThai: "COMAT", lyDo: "" },
    { maBaoCao: bc1, maQuanNhan: qnHV255, trangThai: "VANG", lyDo: "Trực gác vọng gác C2 theo ca." }
  );

  s.nhanXetCaNhans.push({ maNhanXet: s.seq.nhanXetCN++, maBaoCao: bc1, maQuanNhan: qnHV253, loai: "TICHCUC", noiDung: "Chuẩn bị nội dung báo cáo chu đáo, phát biểu xây dựng tốt.", maNguoiNhanXet: tkD1, nhanXetLuc: "2026-12-06T21:15" });
  s.danhGiaTapThes.push({ maDanhGia: s.seq.danhGiaTT++, maBaoCao: bc1, maDonViDanhGia: dvD1, lanDanhGia: 1, hoanThanh: true, maMuc: 1, lyDo: "", nhanXet: "Tổ chức chặt chẽ, bảo đảm chất lượng sinh hoạt.", maNguoiDanhGia: tkD1, danhGiaLuc: "2026-12-07T08:30" });

  // 9. BaoCaoCaNhan & DanhGiaCaNhan
  const bccn1 = s.seq.baoCaoCN++;
  s.baoCaoCaNhans.push({ maBaoCaoCaNhan: bccn1, maViecNho: vn3, maQuanNhan: qnHV001, lanBaoCao: 1, ketQua: "HOAN_THANH", lyDo: "", noiDung: "Đã hoàn thành vệ sinh sạch sẽ hành lang tầng 2.", thucTeLuc: "2026-12-01T17:25", maNguoiNhap: tkC157, nhapLuc: "2026-12-01T17:35" });
  s.danhGiaCaNhans.push({ maDanhGiaCaNhan: s.seq.danhGiaCN++, maBaoCaoCaNhan: bccn1, maDonViDanhGia: dvC157, lanDanhGia: 1, hoanThanh: true, maMuc: null, lyDo: "", nhanXet: "Hoàn thành đúng thời gian quy định.", maNguoiDanhGia: tkC157, danhGiaLuc: "2026-12-01T18:00" });

  // 10. LichSuSaoLuu & NhatKyThaoTac
  s.lichSuSaoLuus.push(
    { maLan: s.seq.saoLuu++, maTaiKhoan: tkD1, loai: "FULL", batDau: "2026-12-01T23:00", ketThuc: "2026-12-01T23:12", thanhCong: true, viTriTep: "D:/Backup/QLKeHoachCongTac_20261201_FULL.bak", maKiemTra: "SHA256:8B9E41D2C5F0" },
    { maLan: s.seq.saoLuu++, maTaiKhoan: tkD1, loai: "DIFF", batDau: "2026-12-08T23:00", ketThuc: "2026-12-08T23:03", thanhCong: true, viTriTep: "D:/Backup/QLKeHoachCongTac_20261208_DIFF.bak", maKiemTra: "SHA256:4A71F0E3B118" }
  );
  s.nhatKys.push(
    { maNhatKy: s.seq.nhatKy++, maTaiKhoan: tkD1, thoiDiem: "2026-12-01T09:00", loaiThaoTac: "DUYET", doiTuong: "HO_SO", maDoiTuong: String(hs1), chiTiet: "Phê duyệt Kế hoạch công tác tháng 12/2026" },
    { maNhatKy: s.seq.nhatKy++, maTaiKhoan: tkD1, thoiDiem: "2026-12-09T15:30", loaiThaoTac: "DUYET", doiTuong: "HO_SO", maDoiTuong: String(hs6), chiTiet: "Phê duyệt công việc đột xuất đón đoàn kiểm tra Học viện" }
  );

  // 11. 31 tai khoan dai dien Lop (LOPCN) — khop curAllLop trong DB_QLYCONGTAC.sql
  for (const dv of s.donVis.filter((d) => d.capDonVi === "LOPCN" && d.hoatDong)) {
    const uName = `lop.${dv.kyHieu.toLowerCase()}`;
    if (!s.taiKhoans.some((t) => t.tenDangNhap === uName)) {
      const qt = s.quaTrinhDonVis.find(
        (q) => q.maDonVi === dv.maDonVi && q.denLuc == null && !s.taiKhoans.some((t) => t.maQuanNhan === q.maQuanNhan)
      );
      if (qt) {
        addAccount(qt.maQuanNhan, uName, "123456");
      }
    }
  }

  // 12. Du lieu mau dexuat.DeXuatKienNghi & dexuat.LichSuXuLyDeXuat
  const seedDeXuat = (tenDangNhap, noiDung, thoiDiem, xuLy = null) => {
    const tk = s.taiKhoans.find((t) => t.tenDangNhap === tenDangNhap);
    if (!tk) return;
    const dvId = s.quaTrinhDonVis.find((q) => q.maQuanNhan === tk.maQuanNhan && q.denLuc == null)?.maDonVi;
    const dv = s.donVis.find((d) => d.maDonVi === dvId);
    if (!dv || dv.maDonViCha == null) return;
    const dx = {
      maDeXuat: s.seq.deXuat++,
      maDonViDeXuat: dv.maDonVi,
      maNguoiDeXuat: tk.maTaiKhoan,
      maDonViNhan: dv.maDonViCha,
      noiDungDeXuat: noiDung,
      thoiDiemDeXuat: thoiDiem,
      trangThai: "MOI",
      maNguoiXuLy: null,
      thoiDiemXuLy: null,
      yKienXuLy: "",
    };
    if (xuLy) {
      const tkXL = s.taiKhoans.find((t) => t.tenDangNhap === xuLy.user);
      const dvXLId = tkXL ? s.quaTrinhDonVis.find((q) => q.maQuanNhan === tkXL.maQuanNhan && q.denLuc == null)?.maDonVi : null;
      if (tkXL && dvXLId) {
        dx.trangThai = xuLy.hanhDong;
        dx.maNguoiXuLy = tkXL.maTaiKhoan;
        dx.thoiDiemXuLy = xuLy.thoiDiem;
        dx.yKienXuLy = xuLy.yKien;
        s.lichSuXuLyDeXuats.push({
          maLichSu: s.seq.lichSuDeXuat++,
          maDeXuat: dx.maDeXuat,
          soBuoc: 1,
          maDonViXuLy: dvXLId,
          maNguoiXuLy: tkXL.maTaiKhoan,
          hanhDong: xuLy.hanhDong,
          thoiDiem: xuLy.thoiDiem,
          yKien: xuLy.yKien,
        });
      }
    }
    s.deXuatKienNghis.push(dx);
  };

  seedDeXuat("lop.c157-ktpm", "Đề xuất cấp thêm thiết bị thực hành mô phỏng mạng cho lớp c157-KTPM.", "2026-12-09T08:15");
  seedDeXuat("lop.c158-cntt", "Đề xuất bố trí thêm 02 giờ tự học buổi tối tại phòng máy tính phục vụ ôn thi kết thúc học phần Cơ sở dữ liệu.", "2026-12-09T09:00");
  seedDeXuat("lop.c158-cntt", "Kiến nghị bổ sung thêm bảng trắng và bút viết bảng cho phòng sinh hoạt chung của lớp c158-CNTT.", "2026-12-09T10:15", {
    user: "daidoi158", hanhDong: "DUYET", thoiDiem: "2026-12-09T14:30", yKien: "Nhất trí đề xuất, Đại đội 158 sẽ cấp phát trong tuần này.",
  });
  seedDeXuat("lop.c159-cntt1", "Kiến nghị sửa chữa quạt trần và bóng đèn tại phòng học tự quản của lớp c159-CNTT1.", "2026-12-09T15:00");
  seedDeXuat("lop.c160-cntt1", "Đề xuất tổ chức buổi trao đổi kinh nghiệm ôn thi giữa các học viên lớp c160-CNTT1.", "2026-12-10T07:45");
  seedDeXuat("lop.c160-cntt2", "Đề xuất mượn phòng máy tính ngoài giờ để nhóm lớp c160-CNTT2 hoàn thiện đồ án môn Cơ sở dữ liệu.", "2026-12-10T08:30");
  seedDeXuat("daidoi158", "Đề nghị phê duyệt kế hoạch tổ chức giao lưu bóng chuyền giữa Đại đội 158 và Đại đội 159 vào chiều thứ Bảy.", "2026-12-10T09:10");
  seedDeXuat("daidoi159", "Đề xuất thay thế hệ thống đèn chiếu sáng hành lang tầng 2 khu nhà ở Đại đội 159.", "2026-12-10T09:40", {
    user: "tieudoan1", hanhDong: "DUYET", thoiDiem: "2026-12-10T10:20", yKien: "Đồng ý phương án, giao ban hậu cần Tiểu đoàn 1 triển khai ngay.",
  });

  return s;
}

// ============================================================================
// Pure helpers operating on state (1:1 port of C++ MockRepository helpers)
// ============================================================================

export function findDonVi(s, id) { return s.donVis.find((d) => d.maDonVi === id) || null; }
export function findQuanNhan(s, id) { return s.quanNhans.find((q) => q.maQuanNhan === id) || null; }
export function findTaiKhoan(s, id) { return s.taiKhoans.find((t) => t.maTaiKhoan === id) || null; }
export function findCapBac(s, id) { return s.capBacs.find((c) => c.maCapBac === id) || null; }
export function findChucVu(s, id) { return s.chucVus.find((c) => c.maChucVu === id) || null; }
export function findMucDanhGia(s, id) { return s.mucDanhGias.find((m) => m.maMuc === id) || null; }
export function findKeHoach(s, id) { return s.keHoachs.find((k) => k.maKeHoach === id) || null; }
export function findMauCongViec(s, id) { return s.mauCongViecs.find((m) => m.maMau === id) || null; }
export function findLichDinhKy(s, id) { return s.lichDinhKys.find((l) => l.maLich === id) || null; }
export function findCongViec(s, id) { return s.congViecs.find((c) => c.maCongViec === id) || null; }
export function findViecNho(s, id) { return s.viecNhos.find((v) => v.maViecNho === id) || null; }
export function findHoSoById(s, id) { return s.hoSoDeXuats.find((h) => h.maHoSo === id) || null; }
export function findHoSoForKeHoach(s, id) { return s.hoSoDeXuats.find((h) => h.maKeHoach === id) || null; }
export function findHoSoForCongViec(s, id) { return s.hoSoDeXuats.find((h) => h.maCongViec === id) || null; }
export function findBaoCaoTapThe(s, id) { return s.baoCaoTapThes.find((b) => b.maBaoCao === id) || null; }
export function findBaoCaoCaNhan(s, id) { return s.baoCaoCaNhans.find((b) => b.maBaoCaoCaNhan === id) || null; }

export function findEffectiveHoSoForCongViec(s, maCongViec) {
  const direct = findHoSoForCongViec(s, maCongViec);
  if (direct) return direct;
  const cv = findCongViec(s, maCongViec);
  if (cv && cv.maKeHoach != null) return findHoSoForKeHoach(s, cv.maKeHoach);
  return null;
}

export function donViHienTaiCuaQuanNhan(s, maQuanNhan) {
  return s.quaTrinhDonVis.find((q) => q.maQuanNhan === maQuanNhan && q.denLuc == null)?.maDonVi || 0;
}

export function currentTaiKhoan(s) { return findTaiKhoan(s, s.currentTaiKhoanId); }
export function currentQuanNhan(s) {
  const tk = currentTaiKhoan(s);
  return tk ? findQuanNhan(s, tk.maQuanNhan) : null;
}
export function currentDonViId(s) {
  const qn = currentQuanNhan(s);
  return qn ? donViHienTaiCuaQuanNhan(s, qn.maQuanNhan) : 0;
}
export function isTopCommander(s) {
  const tk = currentTaiKhoan(s);
  const qn = currentQuanNhan(s);
  const dv = findDonVi(s, currentDonViId(s));
  if (!tk || !qn || !dv || dv.maDonViCha != null) return false;
  const cv = findChucVu(s, qn.maChucVu);
  return tk.tenDangNhap === "tieudoan1" || cv?.tenChucVu === "Tiểu đoàn trưởng";
}
export function currentDisplayName(s) {
  const dv = findDonVi(s, currentDonViId(s));
  if (dv) return dv.tenDonVi;
  return currentQuanNhan(s)?.hoTen || "Tiểu đoàn 1";
}

export function coQuyenXuLyDeXuat(s, dx) {
  const dvXem = findDonVi(s, currentDonViId(s));
  const dvNguon = findDonVi(s, dx?.maDonViDeXuat);
  if (!dvXem || !dvNguon) return false;
  if (dvXem.capDonVi === "TIEUDOAN") return true;
  if (dvXem.capDonVi === "DAIDOI" && dvNguon.capDonVi === "LOPCN" && dvNguon.maDonViCha === dvXem.maDonVi) return true;
  return false;
}

export function tenDonViDayDu(s, maDonVi) {
  const dv = findDonVi(s, maDonVi);
  if (!dv) return "";
  return dv.capDonVi === "TIEUDOAN" ? `${dv.tenDonVi} (${dv.kyHieu})` : dv.tenDonVi;
}

export function tenNguoiDungTaiKhoan(s, maTaiKhoan) {
  const tk = findTaiKhoan(s, maTaiKhoan);
  if (!tk) return "";
  const qn = findQuanNhan(s, tk.maQuanNhan);
  if (!qn) return tk.tenDangNhap;
  const cv = findChucVu(s, qn.maChucVu);
  return cv ? `${qn.hoTen} (${cv.tenChucVu})` : qn.hoTen;
}

export function layToTienDonVi(s, maDonVi) {
  const res = [];
  let cur = maDonVi;
  for (let i = 0; i < 32 && cur > 0; i++) {
    if (res.includes(cur)) break;
    res.push(cur);
    const dv = findDonVi(s, cur);
    if (!dv || dv.maDonViCha == null) break;
    cur = dv.maDonViCha;
  }
  return res;
}

export function layConChauDonVi(s, maDonVi, baoGomChinhNo = true) {
  const res = [];
  if (baoGomChinhNo && findDonVi(s, maDonVi)) res.push(maDonVi);
  const queue = [maDonVi];
  for (let i = 0; i < queue.length; i++) {
    const pid = queue[i];
    for (const dv of s.donVis) {
      if (dv.maDonViCha === pid && !res.includes(dv.maDonVi)) {
        res.push(dv.maDonVi);
        queue.push(dv.maDonVi);
      }
    }
  }
  return res;
}

export function demQuanSoDonVi(s, maDonVi, baoGomCapDuoi = true) {
  const scope = baoGomCapDuoi ? layConChauDonVi(s, maDonVi, true) : [maDonVi];
  let count = 0;
  for (const qt of s.quaTrinhDonVis) {
    if (qt.denLuc == null && scope.includes(qt.maDonVi)) {
      const qn = findQuanNhan(s, qt.maQuanNhan);
      if (qn && qn.hoatDong) count++;
    }
  }
  return count;
}

export function coQuyen(s, maTaiKhoan, maChucNang, maDonViTarget) {
  const tk = findTaiKhoan(s, maTaiKhoan);
  if (!tk || tk.khoa) return false;
  const qn = findQuanNhan(s, tk.maQuanNhan);
  if (!qn || !qn.hoatDong) return false;
  const ancestors = layToTienDonVi(s, maDonViTarget);
  for (let i = 0; i < ancestors.length; i++) {
    const dvId = ancestors[i];
    const isSelf = i === 0;
    for (const cq of s.capQuyens) {
      if (cq.maTaiKhoan === maTaiKhoan && cq.maChucNang === maChucNang && cq.maDonViPhamVi === dvId) {
        if (isSelf || cq.baoGomCapDuoi) return true;
      }
    }
  }
  return false;
}

export function lichSuCuaHoSo(s, maHoSo) {
  return s.lichSuDuyets.filter((l) => l.maHoSo === maHoSo).sort((a, b) => a.soBuoc - b.soBuoc);
}

export function trangThaiHoSoCuaHoSo(s, maHoSo) {
  const hs = findHoSoById(s, maHoSo);
  if (!hs) return { maHoSo, hanhDongCuoi: "", maDonViDangCho: 0, thoiDiem: null, tenTrangThaiHienThi: "Chưa trình" };
  let lastWaitUnit = hs.maDonViNhanDau;
  let lastEntry = null;
  for (const ls of lichSuCuaHoSo(s, maHoSo)) {
    if (ls.hanhDong === "CHUYEN" && ls.maDonViNhan != null) lastWaitUnit = ls.maDonViNhan;
    lastEntry = ls;
  }
  if (!lastEntry) {
    return { maHoSo, hanhDongCuoi: "MOI", maDonViDangCho: hs.maDonViNhanDau, thoiDiem: hs.trinhLuc, tenTrangThaiHienThi: "Đang trình" };
  }
  let label = "Đang trình";
  let wait = lastWaitUnit;
  if (lastEntry.hanhDong === "DUYET") { label = "Đã phê duyệt"; wait = 0; }
  else if (lastEntry.hanhDong === "TUCHOI") { label = "Từ chối"; wait = 0; }
  return { maHoSo, hanhDongCuoi: lastEntry.hanhDong, maDonViXuLy: lastEntry.maDonViXuLy, maDonViNhan: lastEntry.maDonViNhan, maDonViDangCho: wait, thoiDiem: lastEntry.thoiDiem, tenTrangThaiHienThi: label };
}

export function trangThaiHoSoCuaKeHoach(s, maKeHoach) {
  const hs = findHoSoForKeHoach(s, maKeHoach);
  return hs ? trangThaiHoSoCuaHoSo(s, hs.maHoSo) : { tenTrangThaiHienThi: "Chưa trình", hanhDongCuoi: "" };
}

export function trangThaiHoSoCuaCongViec(s, maCongViec) {
  const hs = findEffectiveHoSoForCongViec(s, maCongViec);
  return hs ? trangThaiHoSoCuaHoSo(s, hs.maHoSo) : { tenTrangThaiHienThi: "Chưa trình", hanhDongCuoi: "" };
}

export function isKeHoachFrozen(s, maKeHoach) { return Boolean(findHoSoForKeHoach(s, maKeHoach)); }
export function isCongViecFrozen(s, maCongViec) { return Boolean(findEffectiveHoSoForCongViec(s, maCongViec)); }

export function isCongViecDuocPhanCong(s, maCongViec) {
  const cv = findCongViec(s, maCongViec);
  if (!cv) return false;
  if (cv.loai === "THUONGXUYEN") {
    const l = cv.maLich != null ? findLichDinhKy(s, cv.maLich) : null;
    return Boolean(l && l.hoatDong);
  }
  return trangThaiHoSoCuaCongViec(s, maCongViec).hanhDongCuoi === "DUYET";
}

export function congViecsCuaKeHoach(s, maKeHoach) { return s.congViecs.filter((c) => c.maKeHoach === maKeHoach); }
export function phanCongCuaCongViec(s, maCongViec) { return s.phanCongDonVis.filter((p) => p.maCongViec === maCongViec); }
export function viecNhoCuaCongViec(s, maCongViec) { return s.viecNhos.filter((v) => v.maCongViec === maCongViec); }
export function caNhanCuaViecNho(s, maViecNho) { return s.phanCongCaNhans.filter((p) => p.maViecNho === maViecNho); }
export function baoCaoCuaCongViec(s, maCongViec, maDonVi = 0) {
  return s.baoCaoTapThes.filter((b) => b.maCongViec === maCongViec && (maDonVi === 0 || b.maDonVi === maDonVi));
}
export function baoCaoTapTheMoiNhat(s, maCongViec, maDonVi) {
  return s.baoCaoTapThes.filter((b) => b.maCongViec === maCongViec && b.maDonVi === maDonVi)
    .reduce((best, b) => (!best || b.lanBaoCao > best.lanBaoCao ? b : best), null);
}
export function danhGiaTapTheMoiNhat(s, maBaoCao) {
  return s.danhGiaTapThes.filter((d) => d.maBaoCao === maBaoCao)
    .reduce((best, d) => (!best || d.lanDanhGia > best.lanDanhGia ? d : best), null);
}
export function baoCaoCaNhanMoiNhat(s, maViecNho, maQuanNhan) {
  return s.baoCaoCaNhans.filter((b) => b.maViecNho === maViecNho && b.maQuanNhan === maQuanNhan)
    .reduce((best, b) => (!best || b.lanBaoCao > best.lanBaoCao ? b : best), null);
}
export function danhGiaCaNhanMoiNhat(s, maBaoCaoCaNhan) {
  return s.danhGiaCaNhans.filter((d) => d.maBaoCaoCaNhan === maBaoCaoCaNhan)
    .reduce((best, d) => (!best || d.lanDanhGia > best.lanDanhGia ? d : best), null);
}

export function kiemTraXungDot(s, maQuanNhan, tu, den, excludeViecNhoId = 0) {
  if (!tu || !den || tu >= den) return { mucDo: "KHONG_GHI_NHAN", chiTiet: "" };
  for (const lb of s.lichBans) {
    if (lb.maQuanNhan === maQuanNhan && lb.loaiBan === "CUNG" && lb.batDau < den && tu < lb.ketThuc) {
      return { mucDo: "CUNG", chiTiet: `Lịch bận CỨNG: ${lb.lyDo} (${fmtShortDt(lb.batDau)} - ${fmtShortDt(lb.ketThuc)})` };
    }
  }
  for (const lb of s.lichBans) {
    if (lb.maQuanNhan === maQuanNhan && lb.loaiBan === "MEM" && lb.batDau < den && tu < lb.ketThuc) {
      return { mucDo: "MEM", chiTiet: `Lịch bận MỀM: ${lb.lyDo} (${fmtShortDt(lb.batDau)} - ${fmtShortDt(lb.ketThuc)})` };
    }
  }
  for (const p of s.phanCongCaNhans) {
    if (p.maQuanNhan === maQuanNhan && p.maViecNho !== excludeViecNhoId) {
      const vn = findViecNho(s, p.maViecNho);
      if (vn && vn.batDau < den && tu < vn.ketThuc) {
        return { mucDo: "MEM", chiTiet: `Trùng việc nhỏ "${vn.tenViecNho}" (${fmtShortDt(vn.batDau)} - ${fmtShortDt(vn.ketThuc)})` };
      }
    }
  }
  return { mucDo: "KHONG_GHI_NHAN", chiTiet: "" };
}

export function nextSoKeHoach(s) { return `KH-12/${String(s.seq.keHoach).padStart(3, "0")}`; }
export function nextSoCongViec(s) { return `CV-12/${String(s.seq.congViec).padStart(3, "0")}`; }

export function visibleDonViIdSet(s) {
  const dvId = currentDonViId(s);
  if (!dvId) return new Set(s.donVis.map((d) => d.maDonVi));
  return new Set(layConChauDonVi(s, dvId, true));
}

export function isDonViVisible(s, maDonVi) {
  if (!maDonVi) return false;
  return visibleDonViIdSet(s).has(maDonVi);
}

export function isKeHoachVisible(s, kh) {
  return Boolean(kh && isDonViVisible(s, kh.maDonViLap));
}

export function isCongViecVisible(s, cv) {
  if (!cv) return false;
  const scope = visibleDonViIdSet(s);
  if (scope.has(cv.maDonViQuanLy)) return true;
  return s.phanCongDonVis.some((p) => p.maCongViec === cv.maCongViec && scope.has(p.maDonVi));
}

export function isHoSoVisible(s, hs) {
  if (!hs) return false;
  const scope = visibleDonViIdSet(s);
  if (scope.has(hs.maDonViNhanDau)) return true;
  const st = trangThaiHoSoCuaHoSo(s, hs.maHoSo);
  if (st.maDonViDangCho && scope.has(st.maDonViDangCho)) return true;
  const kh = hs.maKeHoach ? findKeHoach(s, hs.maKeHoach) : null;
  if (kh && scope.has(kh.maDonViLap)) return true;
  const cv = hs.maCongViec ? findCongViec(s, hs.maCongViec) : null;
  if (cv && scope.has(cv.maDonViQuanLy)) return true;
  return false;
}

export function isQuanNhanVisible(s, maQuanNhan) {
  return isDonViVisible(s, donViHienTaiCuaQuanNhan(s, maQuanNhan));
}

export function isTaiKhoanVisible(s, tk) {
  return Boolean(tk && isQuanNhanVisible(s, tk.maQuanNhan));
}

export function buildDonViOptions(s, { includeAll = true, onlyBattalionAndCompany = false, activeOnly = true, scoped = true } = {}) {
  const opts = [];
  const scope = scoped ? visibleDonViIdSet(s) : null;
  if (includeAll) opts.push({ value: 0, label: "-- Tất cả --" });
  for (const dv of s.donVis) {
    if (activeOnly && !dv.hoatDong) continue;
    if (scope && !scope.has(dv.maDonVi)) continue;
    if (onlyBattalionAndCompany && dv.capDonVi !== "TIEUDOAN" && dv.capDonVi !== "DAIDOI") continue;
    const prefix = dv.capDonVi === "LOPCN" ? "   ↳ " : "";
    opts.push({ value: dv.maDonVi, label: prefix + tenDonViDayDu(s, dv.maDonVi) });
  }
  return opts;
}

// ============================================================================
// Mutations (clones state cleanly and returns { nextState, res })
// ============================================================================

function cloneState(s) {
  return structuredClone(s);
}

function appendLog(s, loaiThaoTac, doiTuong, maDoiTuong, chiTiet) {
  s.nhatKys.push({
    maNhatKy: s.seq.nhatKy++,
    maTaiKhoan: s.currentTaiKhoanId,
    thoiDiem: nowSystemIso(s.systemDate),
    loaiThaoTac,
    doiTuong,
    maDoiTuong: String(maDoiTuong),
    chiTiet,
  });
}

export const RepoActions = {
  dangNhap(state, tenDangNhap, matKhau) {
    const user = tenDangNhap.trim().toLowerCase();
    const tk = state.taiKhoans.find((t) => t.tenDangNhap.toLowerCase() === user);
    if (!tk) return { nextState: state, res: fail("Không tìm thấy tài khoản.") };
    if (tk.khoa) return { nextState: state, res: fail("Tài khoản đã bị khóa.") };
    if (tk.matKhauBam !== matKhau) return { nextState: state, res: fail("Mật khẩu không chính xác.") };
    const qn = findQuanNhan(state, tk.maQuanNhan);
    if (!qn || !qn.hoatDong) return { nextState: state, res: fail("Quân nhân gắn với tài khoản đã ngừng hoạt động.") };
    const ns = cloneState(state);
    ns.currentTaiKhoanId = tk.maTaiKhoan;
    appendLog(ns, "DANG_NHAP", "TAI_KHOAN", tk.maTaiKhoan, tk.tenDangNhap);
    return { nextState: ns, res: ok("Đăng nhập thành công.") };
  },

  doiMatKhau(state, matKhauCu, matKhauMoi) {
    if (matKhauMoi.trim().length < 4) return { nextState: state, res: fail("Mật khẩu mới phải có ít nhất 4 ký tự.") };
    const ns = cloneState(state);
    const tk = findTaiKhoan(ns, ns.currentTaiKhoanId);
    if (!tk) return { nextState: state, res: fail("Tài khoản không hợp lệ.") };
    if (tk.matKhauBam !== matKhauCu) return { nextState: state, res: fail("Mật khẩu hiện tại không đúng.") };
    tk.matKhauBam = matKhauMoi;
    appendLog(ns, "DOI_MAT_KHAU", "TAI_KHOAN", tk.maTaiKhoan, tk.tenDangNhap);
    return { nextState: ns, res: ok("Đã cập nhật mật khẩu thành công.") };
  },

  themKeHoach(state, kh, trienKhaiTu = null) {
    if (!kh.soKeHoach?.trim() || !kh.tenKeHoach?.trim()) return { nextState: state, res: fail("Số kế hoạch và tên kế hoạch không được để trống.") };
    if (kh.batDau >= kh.ketThuc) return { nextState: state, res: fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.") };
    if (state.keHoachs.some((k) => k.soKeHoach.toLowerCase() === kh.soKeHoach.trim().toLowerCase())) {
      return { nextState: state, res: fail("Số kế hoạch đã tồn tại.") };
    }
    if (trienKhaiTu && trienKhaiTu.maDonViNhan !== kh.maDonViLap) {
      return { nextState: state, res: fail("Đơn vị lập kế hoạch triển khai phải trùng với đơn vị nhận phân công.") };
    }
    const ns = cloneState(state);
    const item = {
      ...kh,
      maKeHoach: ns.seq.keHoach++,
      soKeHoach: kh.soKeHoach.trim(),
      tenKeHoach: kh.tenKeHoach.trim(),
      maNguoiLap: ns.currentTaiKhoanId,
      nhapLuc: nowSystemIso(ns.systemDate),
    };
    ns.keHoachs.push(item);
    if (trienKhaiTu) ns.trienKhais.push({ maKeHoach: item.maKeHoach, maCongViecGoc: trienKhaiTu.maCongViecGoc, maDonViNhan: trienKhaiTu.maDonViNhan });
    if (isTopCommander(ns)) {
      const now = nowSystemIso(ns.systemDate);
      const hsId = ns.seq.hoSo++;
      ns.hoSoDeXuats.push({
        maHoSo: hsId,
        loaiDoiTuong: "KEHOACH",
        maKeHoach: item.maKeHoach,
        maCongViec: null,
        maNguoiTrinh: ns.currentTaiKhoanId,
        maDonViNhanDau: currentDonViId(ns) || item.maDonViLap,
        trinhLuc: now,
      });
      ns.lichSuDuyets.push({
        maHoSo: hsId,
        soBuoc: 1,
        maNguoiXuLy: ns.currentTaiKhoanId,
        maDonViXuLy: currentDonViId(ns) || item.maDonViLap,
        hanhDong: "DUYET",
        maDonViNhan: null,
        thoiDiem: now,
        yKien: "Tiểu đoàn trưởng ban hành trực tiếp.",
      });
      appendLog(ns, "BAN_HANH_KE_HOACH", "KE_HOACH", item.maKeHoach, item.soKeHoach);
      return { nextState: ns, res: ok("Đã lập và ban hành trực tiếp kế hoạch (Đã phê duyệt).", item.maKeHoach) };
    }
    appendLog(ns, "THEM_KE_HOACH", "KE_HOACH", item.maKeHoach, item.soKeHoach);
    return { nextState: ns, res: ok("Đã lập kế hoạch thành công.", item.maKeHoach) };
  },

  suaKeHoach(state, kh) {
    if (isKeHoachFrozen(state, kh.maKeHoach)) return { nextState: state, res: fail("Kế hoạch đã trình hồ sơ, không được phép sửa hoặc xóa.") };
    if (!kh.soKeHoach?.trim() || !kh.tenKeHoach?.trim()) return { nextState: state, res: fail("Số kế hoạch và tên kế hoạch không được để trống.") };
    if (kh.batDau >= kh.ketThuc) return { nextState: state, res: fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.") };
    if (state.keHoachs.some((k) => k.maKeHoach !== kh.maKeHoach && k.soKeHoach.toLowerCase() === kh.soKeHoach.trim().toLowerCase())) {
      return { nextState: state, res: fail("Số kế hoạch đã tồn tại.") };
    }
    const ns = cloneState(state);
    const target = findKeHoach(ns, kh.maKeHoach);
    if (!target) return { nextState: state, res: fail("Không tìm thấy kế hoạch.") };
    Object.assign(target, { soKeHoach: kh.soKeHoach.trim(), tenKeHoach: kh.tenKeHoach.trim(), noiDung: kh.noiDung, maDonViLap: kh.maDonViLap, batDau: kh.batDau, ketThuc: kh.ketThuc });
    appendLog(ns, "SUA_KE_HOACH", "KE_HOACH", target.maKeHoach, target.soKeHoach);
    return { nextState: ns, res: ok("Đã cập nhật kế hoạch.") };
  },

  xoaKeHoach(state, maKeHoach) {
    if (isKeHoachFrozen(state, maKeHoach)) return { nextState: state, res: fail("Kế hoạch đã trình hồ sơ, không được phép sửa hoặc xóa.") };
    if (congViecsCuaKeHoach(state, maKeHoach).length > 0) return { nextState: state, res: fail("Kế hoạch đang chứa công việc con. Vui lòng xóa công việc trước.") };
    const ns = cloneState(state);
    const idx = ns.keHoachs.findIndex((k) => k.maKeHoach === maKeHoach);
    if (idx < 0) return { nextState: state, res: fail("Không tìm thấy kế hoạch.") };
    const so = ns.keHoachs[idx].soKeHoach;
    ns.keHoachs.splice(idx, 1);
    ns.trienKhais = ns.trienKhais.filter((t) => t.maKeHoach !== maKeHoach);
    appendLog(ns, "XOA_KE_HOACH", "KE_HOACH", maKeHoach, so);
    return { nextState: ns, res: ok("Đã xóa kế hoạch.") };
  },

  themCongViec(state, cv) {
    if (!cv.soCongViec?.trim() || !cv.tenCongViec?.trim()) return { nextState: state, res: fail("Số công việc và tên công việc không được để trống.") };
    if (cv.batDau >= cv.ketThuc) return { nextState: state, res: fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.") };
    if (cv.cheDoDanhGia !== "XACNHAN" && cv.cheDoDanhGia !== "CHATLUONG") return { nextState: state, res: fail("Chế độ đánh giá không hợp lệ.") };
    if (state.congViecs.some((c) => c.soCongViec.toLowerCase() === cv.soCongViec.trim().toLowerCase())) {
      return { nextState: state, res: fail("Số công việc đã tồn tại.") };
    }
    const item = { ...cv, soCongViec: cv.soCongViec.trim(), tenCongViec: cv.tenCongViec.trim() };
    if (item.loai === "KEHOACH") {
      if (!item.maKeHoach || !findKeHoach(state, item.maKeHoach)) return { nextState: state, res: fail("Công việc theo kế hoạch phải chọn kế hoạch hợp lệ.") };
      if (isKeHoachFrozen(state, item.maKeHoach) && !isTopCommander(state)) return { nextState: state, res: fail("Không được thêm công việc vào kế hoạch đã trình hồ sơ.") };
      item.maLich = null; item.ngayLich = null; item.phatSinhLuc = null;
    } else if (item.loai === "DOTXUAT") {
      item.maKeHoach = null; item.maLich = null; item.ngayLich = null;
      item.phatSinhLuc = item.phatSinhLuc || nowSystemIso(state.systemDate);
    } else {
      return { nextState: state, res: fail("Loại công việc không hợp lệ.") };
    }
    const ns = cloneState(state);
    item.maCongViec = ns.seq.congViec++;
    item.maNguoiNhap = ns.currentTaiKhoanId;
    item.nhapLuc = nowSystemIso(ns.systemDate);
    ns.congViecs.push(item);
    if (item.loai === "DOTXUAT" && isTopCommander(ns)) {
      const now = nowSystemIso(ns.systemDate);
      const hsId = ns.seq.hoSo++;
      ns.hoSoDeXuats.push({
        maHoSo: hsId,
        loaiDoiTuong: "CONGVIEC_DOTXUAT",
        maKeHoach: null,
        maCongViec: item.maCongViec,
        maNguoiTrinh: ns.currentTaiKhoanId,
        maDonViNhanDau: currentDonViId(ns) || item.maDonViQuanLy,
        trinhLuc: now,
      });
      ns.lichSuDuyets.push({
        maHoSo: hsId,
        soBuoc: 1,
        maNguoiXuLy: ns.currentTaiKhoanId,
        maDonViXuLy: currentDonViId(ns) || item.maDonViQuanLy,
        hanhDong: "DUYET",
        maDonViNhan: null,
        thoiDiem: now,
        yKien: "Tiểu đoàn trưởng ban hành trực tiếp.",
      });
    }
    appendLog(ns, "THEM_CONG_VIEC", "CONG_VIEC", item.maCongViec, item.soCongViec);
    return { nextState: ns, res: ok("Đã thêm công việc mới.", item.maCongViec) };
  },

  suaCongViec(state, cv) {
    if (isCongViecFrozen(state, cv.maCongViec)) return { nextState: state, res: fail("Công việc thuộc nội dung đã trình hồ sơ, không được sửa/xóa.") };
    if (!cv.soCongViec?.trim() || !cv.tenCongViec?.trim()) return { nextState: state, res: fail("Số công việc và tên công việc không được để trống.") };
    if (cv.batDau >= cv.ketThuc) return { nextState: state, res: fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.") };
    if (cv.loai === "KEHOACH" && (!cv.maKeHoach || isKeHoachFrozen(state, cv.maKeHoach))) {
      return { nextState: state, res: fail("Kế hoạch được chọn không hợp lệ hoặc đã trình hồ sơ.") };
    }
    if (state.congViecs.some((c) => c.maCongViec !== cv.maCongViec && c.soCongViec.toLowerCase() === cv.soCongViec.trim().toLowerCase())) {
      return { nextState: state, res: fail("Số công việc đã tồn tại.") };
    }
    const ns = cloneState(state);
    const target = findCongViec(ns, cv.maCongViec);
    if (!target) return { nextState: state, res: fail("Không tìm thấy công việc.") };
    Object.assign(target, { soCongViec: cv.soCongViec.trim(), tenCongViec: cv.tenCongViec.trim(), noiDung: cv.noiDung, maDonViQuanLy: cv.maDonViQuanLy, cheDoDanhGia: cv.cheDoDanhGia, batDau: cv.batDau, ketThuc: cv.ketThuc });
    if (target.loai === "KEHOACH") target.maKeHoach = cv.maKeHoach;
    appendLog(ns, "SUA_CONG_VIEC", "CONG_VIEC", target.maCongViec, target.soCongViec);
    return { nextState: ns, res: ok("Đã cập nhật công việc.") };
  },

  xoaCongViec(state, maCongViec) {
    if (isCongViecFrozen(state, maCongViec)) return { nextState: state, res: fail("Công việc thuộc nội dung đã trình hồ sơ, không được sửa/xóa.") };
    if (phanCongCuaCongViec(state, maCongViec).length > 0) return { nextState: state, res: fail("Công việc đã có phân công đơn vị, không thể xóa.") };
    const ns = cloneState(state);
    const idx = ns.congViecs.findIndex((c) => c.maCongViec === maCongViec);
    if (idx < 0) return { nextState: state, res: fail("Không tìm thấy công việc.") };
    const so = ns.congViecs[idx].soCongViec;
    ns.congViecs.splice(idx, 1);
    appendLog(ns, "XOA_CONG_VIEC", "CONG_VIEC", maCongViec, so);
    return { nextState: ns, res: ok("Đã xóa công việc.") };
  },

  themMauCongViec(state, mau) {
    if (!mau.tenMau?.trim() || !mau.noiDungMau?.trim()) return { nextState: state, res: fail("Tên mẫu và nội dung mẫu không được để trống.") };
    if (mau.cheDoDanhGia !== "XACNHAN" && mau.cheDoDanhGia !== "CHATLUONG") return { nextState: state, res: fail("Mỗi mẫu công việc chỉ thuộc một chế độ đánh giá (Xác nhận hoặc Chất lượng).") };
    const ns = cloneState(state);
    const item = { maMau: ns.seq.mau++, tenMau: mau.tenMau.trim(), noiDungMau: mau.noiDungMau.trim(), cheDoDanhGia: mau.cheDoDanhGia };
    ns.mauCongViecs.push(item);
    appendLog(ns, "THEM_MAU", "MAU_CONG_VIEC", item.maMau, item.tenMau);
    return { nextState: ns, res: ok("Đã thêm mẫu công việc mới.", item.maMau) };
  },

  suaMauCongViec(state, mau) {
    if (!mau.tenMau?.trim() || !mau.noiDungMau?.trim()) return { nextState: state, res: fail("Tên mẫu và nội dung mẫu không được để trống.") };
    const ns = cloneState(state);
    const target = findMauCongViec(ns, mau.maMau);
    if (!target) return { nextState: state, res: fail("Không tìm thấy mẫu công việc.") };
    Object.assign(target, { tenMau: mau.tenMau.trim(), noiDungMau: mau.noiDungMau.trim(), cheDoDanhGia: mau.cheDoDanhGia });
    appendLog(ns, "SUA_MAU", "MAU_CONG_VIEC", target.maMau, target.tenMau);
    return { nextState: ns, res: ok("Đã cập nhật mẫu công việc.") };
  },

  xoaMauCongViec(state, maMau) {
    if (state.lichDinhKys.some((l) => l.maMau === maMau)) return { nextState: state, res: fail("Mẫu công việc đang được sử dụng trong Lịch định kỳ, không thể xóa.") };
    const ns = cloneState(state);
    const idx = ns.mauCongViecs.findIndex((m) => m.maMau === maMau);
    if (idx < 0) return { nextState: state, res: fail("Không tìm thấy mẫu công việc.") };
    const ten = ns.mauCongViecs[idx].tenMau;
    ns.mauCongViecs.splice(idx, 1);
    appendLog(ns, "XOA_MAU", "MAU_CONG_VIEC", maMau, ten);
    return { nextState: ns, res: ok("Đã xóa mẫu công việc.") };
  },

  themLichDinhKy(state, lich) {
    if (!findMauCongViec(state, lich.maMau) || !findDonVi(state, lich.maDonVi)) return { nextState: state, res: fail("Mẫu công việc hoặc đơn vị không hợp lệ.") };
    if (lich.gioBatDau >= lich.gioKetThuc) return { nextState: state, res: fail("Giờ bắt đầu phải nhỏ hơn giờ kết thúc.") };
    if (lich.denNgay && lich.tuNgay > lich.denNgay) return { nextState: state, res: fail("Từ ngày không được lớn hơn Đến ngày.") };
    if (state.lichDinhKys.some((e) => e.maMau === lich.maMau && e.maDonVi === lich.maDonVi && e.thuTrongTuan === lich.thuTrongTuan && e.gioBatDau === lich.gioBatDau && e.tuNgay === lich.tuNgay)) {
      return { nextState: state, res: fail("Đã tồn tại lịch định kỳ trùng mẫu, đơn vị, thứ, giờ và ngày bắt đầu.") };
    }
    const ns = cloneState(state);
    const item = { ...lich, maLich: ns.seq.lich++ };
    ns.lichDinhKys.push(item);
    appendLog(ns, "THEM_LICH", "LICH_DINH_KY", item.maLich, `DV=${item.maDonVi} | Thu=${item.thuTrongTuan}`);
    return { nextState: ns, res: ok("Đã thêm lịch định kỳ.", item.maLich) };
  },

  suaLichDinhKy(state, lich) {
    if (lich.gioBatDau >= lich.gioKetThuc) return { nextState: state, res: fail("Giờ bắt đầu phải nhỏ hơn giờ kết thúc.") };
    if (lich.denNgay && lich.tuNgay > lich.denNgay) return { nextState: state, res: fail("Từ ngày không được lớn hơn Đến ngày.") };
    if (state.lichDinhKys.some((e) => e.maLich !== lich.maLich && e.maMau === lich.maMau && e.maDonVi === lich.maDonVi && e.thuTrongTuan === lich.thuTrongTuan && e.gioBatDau === lich.gioBatDau && e.tuNgay === lich.tuNgay)) {
      return { nextState: state, res: fail("Trùng thông số lịch định kỳ hiện có.") };
    }
    const ns = cloneState(state);
    const target = findLichDinhKy(ns, lich.maLich);
    if (!target) return { nextState: state, res: fail("Không tìm thấy lịch định kỳ.") };
    Object.assign(target, lich);
    appendLog(ns, "SUA_LICH", "LICH_DINH_KY", target.maLich, "Cập nhật lịch");
    return { nextState: ns, res: ok("Đã cập nhật lịch định kỳ.") };
  },

  daoTrangThaiLichDinhKy(state, maLich) {
    const ns = cloneState(state);
    const l = findLichDinhKy(ns, maLich);
    if (!l) return { nextState: state, res: fail("Không tìm thấy lịch định kỳ.") };
    l.hoatDong = !l.hoatDong;
    appendLog(ns, "TRANG_THAI_LICH", "LICH_DINH_KY", maLich, l.hoatDong ? "Đang hoạt động" : "Ngừng hoạt động");
    return { nextState: ns, res: ok() };
  },

  sinhCongViecDinhKy(state, tuNgay, denNgay, maDonVi, tuDongGiaoDonVi) {
    if (!tuNgay || !denNgay || tuNgay > denNgay) return { nextState: state, res: fail("Khoảng ngày sinh lịch định kỳ không hợp lệ (Từ ngày phải <= Đến ngày).") };
    const days = diffDaysIso(tuNgay, denNgay);
    if (days > 366) return { nextState: state, res: fail("Chỉ cho phép sinh lịch tối đa 366 ngày mỗi lần.") };
    if (maDonVi && !coQuyen(state, state.currentTaiKhoanId, "SINH_LICH_DINH_KY", maDonVi)) {
      return { nextState: state, res: fail("Tài khoản hiện tại không có quyền sinh lịch định kỳ cho đơn vị này.") };
    }
    const ns = cloneState(state);
    let count = 0;
    for (let offset = 0; offset <= days; offset++) {
      const d = addDaysIso(tuNgay, offset);
      const thuISO = dayOfWeekISO(d);
      for (const l of ns.lichDinhKys) {
        if (!l.hoatDong) continue;
        if (maDonVi && l.maDonVi !== maDonVi) continue;
        if (!coQuyen(ns, ns.currentTaiKhoanId, "SINH_LICH_DINH_KY", l.maDonVi)) continue;
        const dv = findDonVi(ns, l.maDonVi);
        const mau = findMauCongViec(ns, l.maMau);
        if (!dv || !dv.hoatDong || !mau) continue;
        if (l.thuTrongTuan !== thuISO) continue;
        if (d < l.tuNgay || (l.denNgay && d > l.denNgay)) continue;
        if (ns.congViecs.some((c) => c.maLich === l.maLich && c.ngayLich === d)) continue;

        let so = `TX-${l.maLich}-${d.replaceAll("-", "")}`;
        const baseSo = so;
        let suffix = 1;
        while (ns.congViecs.some((e) => e.soCongViec === so)) so = `${baseSo}-${++suffix}`;

        const cv = {
          maCongViec: ns.seq.congViec++,
          soCongViec: so,
          maKeHoach: null,
          maDonViQuanLy: l.maDonVi,
          tenCongViec: `${mau.tenMau} (${fmtDate(d)})`,
          noiDung: mau.noiDungMau,
          loai: "THUONGXUYEN",
          maLich: l.maLich,
          ngayLich: d,
          cheDoDanhGia: mau.cheDoDanhGia,
          batDau: `${d}T${l.gioBatDau}`,
          ketThuc: `${d}T${l.gioKetThuc}`,
          phatSinhLuc: null,
          maNguoiNhap: ns.currentTaiKhoanId,
          nhapLuc: nowSystemIso(ns.systemDate),
        };
        ns.congViecs.push(cv);
        if (tuDongGiaoDonVi) {
          ns.phanCongDonVis.push({ maCongViec: cv.maCongViec, maDonVi: l.maDonVi, vaiTro: "CHUTRI", maDonViGiao: l.maDonVi, noiDungPhanViec: cv.noiDung, maNguoiPhuTrach: null, giaoLuc: cv.nhapLuc });
        }
        count++;
      }
    }
    appendLog(ns, "SINH_LICH", "LICH_DINH_KY", maDonVi || "TAT_CA", `${fmtDate(tuNgay)}..${fmtDate(denNgay)} | Số việc tạo ra: ${count}`);
    return { nextState: ns, res: ok(`Đã sinh ${count} công việc thường xuyên.`, count) };
  },

  phanCongDonVi(state, maCongViec, maDonVi, vaiTro, noiDungPhanViec, maNguoiPhuTrach = null, maDonViGiao = null) {
    const cv = findCongViec(state, maCongViec);
    if (!cv) return { nextState: state, res: fail("Công việc không tồn tại.") };
    if (vaiTro !== "CHUTRI" && vaiTro !== "PHOIHOP") return { nextState: state, res: fail("Vai trò phân công đơn vị không hợp lệ.") };
    if (!noiDungPhanViec?.trim()) return { nextState: state, res: fail("Bắt buộc phải nhập nội dung phân việc cho đơn vị nhận.") };
    if (!isCongViecDuocPhanCong(state, maCongViec)) return { nextState: state, res: fail("Chỉ được phân công công việc đã được phê duyệt hoặc lịch thường xuyên đang hoạt động.") };
    const dv = findDonVi(state, maDonVi);
    if (!dv || !dv.hoatDong) return { nextState: state, res: fail("Đơn vị nhận phân công không tồn tại hoặc đã ngừng hoạt động.") };
    if (state.phanCongDonVis.some((p) => p.maCongViec === maCongViec && p.maDonVi === maDonVi)) return { nextState: state, res: fail("Đơn vị này đã được phân công trong công việc.") };

    const ct = state.phanCongDonVis.find((p) => p.maCongViec === maCongViec && p.vaiTro === "CHUTRI");
    const maDVChuTri = ct ? ct.maDonVi : 0;
    if (vaiTro === "CHUTRI" && maDVChuTri > 0) return { nextState: state, res: fail("Mỗi công việc chỉ được có đúng 1 đơn vị CHỦ TRÌ.") };
    if (vaiTro === "PHOIHOP" && maDVChuTri === 0) return { nextState: state, res: fail("Phải giao đúng 1 đơn vị CHỦ TRÌ trước khi giao các đơn vị PHỐI HỢP.") };

    if (vaiTro === "CHUTRI") {
      if (!coQuyen(state, state.currentTaiKhoanId, "PHAN_CONG", cv.maDonViQuanLy)) return { nextState: state, res: fail("Không có quyền giao đơn vị CHỦ TRÌ cho công việc này.") };
    } else {
      const okQL = coQuyen(state, state.currentTaiKhoanId, "PHAN_CONG", cv.maDonViQuanLy);
      const okCT = coQuyen(state, state.currentTaiKhoanId, "PHAN_CONG", maDVChuTri);
      if (!okQL && !okCT) return { nextState: state, res: fail("Chỉ đơn vị CHỦ TRÌ hoặc cấp quản lý mới được giao đơn vị PHỐI HỢP.") };
    }

    const ns = cloneState(state);
    const dvGiao = maDonViGiao ?? (vaiTro === "CHUTRI" ? cv.maDonViQuanLy : maDVChuTri);
    ns.phanCongDonVis.push({ maCongViec, maDonVi, vaiTro, maDonViGiao: dvGiao, noiDungPhanViec: noiDungPhanViec.trim(), maNguoiPhuTrach, giaoLuc: nowSystemIso(ns.systemDate) });
    appendLog(ns, "PHAN_CONG_DV", "PHAN_CONG_DON_VI", `${maCongViec}:${maDonVi}`, `${vaiTro} | Giao bởi ${tenDonViDayDu(ns, dvGiao)}`);
    return { nextState: ns, res: ok("Đã phân công đơn vị thành công.") };
  },

  suaPhanCongDonVi(state, maCongViec, maDonVi, noiDungPhanViec, maNguoiPhuTrach) {
    if (!noiDungPhanViec?.trim()) return { nextState: state, res: fail("Nội dung phân việc không được để trống.") };
    const ns = cloneState(state);
    const p = ns.phanCongDonVis.find((x) => x.maCongViec === maCongViec && x.maDonVi === maDonVi);
    if (!p) return { nextState: state, res: fail("Không tìm thấy bản ghi phân công đơn vị.") };
    p.noiDungPhanViec = noiDungPhanViec.trim();
    p.maNguoiPhuTrach = maNguoiPhuTrach;
    appendLog(ns, "SUA_PHAN_CONG_DV", "PHAN_CONG_DON_VI", `${maCongViec}:${maDonVi}`, p.noiDungPhanViec);
    return { nextState: ns, res: ok("Đã cập nhật nội dung phân công.") };
  },

  xoaPhanCongDonVi(state, maCongViec, maDonVi) {
    if (state.viecNhos.some((v) => v.maCongViec === maCongViec && v.maDonVi === maDonVi)) return { nextState: state, res: fail("Đơn vị đã chia việc nhỏ trong phân công này, không thể xóa.") };
    if (state.baoCaoTapThes.some((b) => b.maCongViec === maCongViec && b.maDonVi === maDonVi)) return { nextState: state, res: fail("Đơn vị đã nộp báo cáo tập thể cho công việc này, không thể xóa.") };
    const ns = cloneState(state);
    const idx = ns.phanCongDonVis.findIndex((p) => p.maCongViec === maCongViec && p.maDonVi === maDonVi);
    if (idx < 0) return { nextState: state, res: fail("Không tìm thấy phân công đơn vị.") };
    if (ns.phanCongDonVis[idx].vaiTro === "CHUTRI" && ns.phanCongDonVis.some((o) => o.maCongViec === maCongViec && o.maDonVi !== maDonVi)) {
      return { nextState: state, res: fail("Không thể xóa đơn vị CHỦ TRÌ khi vẫn còn đơn vị PHỐI HỢP.") };
    }
    ns.phanCongDonVis.splice(idx, 1);
    appendLog(ns, "XOA_PHAN_CONG_DV", "PHAN_CONG_DON_VI", `${maCongViec}:${maDonVi}`, "Xóa phân công");
    return { nextState: ns, res: ok("Đã xóa phân công đơn vị.") };
  },

  chiaViecNho(state, vn) {
    if (!vn.tenViecNho?.trim() || !vn.noiDung?.trim()) return { nextState: state, res: fail("Tên việc nhỏ và nội dung không được để trống.") };
    if (vn.batDau >= vn.ketThuc) return { nextState: state, res: fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.") };
    if (!state.phanCongDonVis.some((p) => p.maCongViec === vn.maCongViec && p.maDonVi === vn.maDonVi)) {
      return { nextState: state, res: fail("Đơn vị chưa được phân công công việc này để chia việc nhỏ.") };
    }
    if (!isCongViecDuocPhanCong(state, vn.maCongViec)) return { nextState: state, res: fail("Công việc gốc chưa được phê duyệt hoặc lịch không còn hiệu lực.") };
    const cvGoc = findCongViec(state, vn.maCongViec);
    if (cvGoc && (vn.batDau < cvGoc.batDau || vn.ketThuc > cvGoc.ketThuc)) {
      return { nextState: state, res: fail("Thời gian việc nhỏ phải nằm trong khung thời gian của công việc gốc.") };
    }
    if (vn.maViecNhoCha) {
      const cha = findViecNho(state, vn.maViecNhoCha);
      if (!cha || cha.maCongViec !== vn.maCongViec || cha.maDonVi !== vn.maDonVi) return { nextState: state, res: fail("Việc nhỏ cha phải thuộc cùng phân công đơn vị.") };
      if (vn.batDau < cha.batDau || vn.ketThuc > cha.ketThuc) {
        return { nextState: state, res: fail("Thời gian việc nhỏ con phải nằm trong khung thời gian của việc nhỏ cha.") };
      }
    }
    const ns = cloneState(state);
    const item = { ...vn, maViecNho: ns.seq.viecNho++, tenViecNho: vn.tenViecNho.trim(), noiDung: vn.noiDung.trim(), maNguoiTao: ns.currentTaiKhoanId, taoLuc: nowSystemIso(ns.systemDate) };
    ns.viecNhos.push(item);
    appendLog(ns, "CHIA_VIEC_NHO", "VIEC_NHO", item.maViecNho, item.tenViecNho);
    return { nextState: ns, res: ok("Đã chia việc nhỏ thành công.", item.maViecNho) };
  },

  phanCongCaNhan(state, maViecNho, maQuanNhan, choPhepXungDotMem) {
    const vn = findViecNho(state, maViecNho);
    if (!vn) return { nextState: state, res: fail("Việc nhỏ không tồn tại.") };
    if (!isCongViecDuocPhanCong(state, vn.maCongViec)) return { nextState: state, res: fail("Chỉ được phân công việc nhỏ thuộc công việc đã duyệt hoặc lịch còn hiệu lực.") };
    const qn = findQuanNhan(state, maQuanNhan);
    if (!qn || !qn.hoatDong) return { nextState: state, res: fail("Quân nhân không tồn tại hoặc đã ngừng hoạt động.") };
    if (state.phanCongCaNhans.some((p) => p.maViecNho === maViecNho && p.maQuanNhan === maQuanNhan)) {
      return { nextState: state, res: fail("Quân nhân đã được phân công việc nhỏ này.") };
    }
    const xd = kiemTraXungDot(state, maQuanNhan, vn.batDau, vn.ketThuc, maViecNho);
    if (xd.mucDo === "CUNG") {
      return { nextState: state, res: fail(`KHÔNG THỂ PHÂN CÔNG: Quân nhân ${qn.hoTen} (${qn.soHieu}) đang có lịch bận CỨNG trùng khung giờ.\nChi tiết: ${xd.chiTiet}`, false) };
    }
    if (xd.mucDo === "MEM" && !choPhepXungDotMem) {
      return { nextState: state, res: fail(`CẢNH BÁO XUNG ĐỘT MỀM: Quân nhân ${qn.hoTen} (${qn.soHieu}) đang bận trong khung giờ này.\nChi tiết: ${xd.chiTiet}\n\nBạn có muốn cho phép xung đột mềm và tiếp tục phân công?`, true) };
    }
    const ns = cloneState(state);
    ns.phanCongCaNhans.push({ maViecNho, maQuanNhan, giaoLuc: nowSystemIso(ns.systemDate) });
    appendLog(ns, "PHAN_CONG_CN", "PHAN_CONG_CA_NHAN", `${maViecNho}:${maQuanNhan}`, xd.mucDo);
    return { nextState: ns, res: ok("Đã phân công cá nhân thành công.") };
  },

  xoaPhanCongCaNhan(state, maViecNho, maQuanNhan) {
    if (state.baoCaoCaNhans.some((b) => b.maViecNho === maViecNho && b.maQuanNhan === maQuanNhan)) {
      return { nextState: state, res: fail("Quân nhân đã nộp báo cáo cá nhân cho việc nhỏ này, không thể gỡ.") };
    }
    const ns = cloneState(state);
    const idx = ns.phanCongCaNhans.findIndex((p) => p.maViecNho === maViecNho && p.maQuanNhan === maQuanNhan);
    if (idx < 0) return { nextState: state, res: fail("Không tìm thấy phân công cá nhân.") };
    ns.phanCongCaNhans.splice(idx, 1);
    appendLog(ns, "GO_PHAN_CONG_CN", "PHAN_CONG_CA_NHAN", `${maViecNho}:${maQuanNhan}`, "Gỡ phân công");
    return { nextState: ns, res: ok("Đã gỡ phân công cá nhân.") };
  },

  themLichBan(state, lb) {
    if (!findQuanNhan(state, lb.maQuanNhan)) return { nextState: state, res: fail("Quân nhân không tồn tại.") };
    if (lb.batDau >= lb.ketThuc) return { nextState: state, res: fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.") };
    if (!lb.lyDo?.trim()) return { nextState: state, res: fail("Bắt buộc phải nhập lý do lịch bận.") };
    const ns = cloneState(state);
    const item = { ...lb, maLichBan: ns.seq.lichBan++, lyDo: lb.lyDo.trim(), maNguoiNhap: ns.currentTaiKhoanId, nhapLuc: nowSystemIso(ns.systemDate) };
    ns.lichBans.push(item);
    appendLog(ns, "THEM_LICH_BAN", "LICH_BAN", item.maLichBan, item.loaiBan);
    return { nextState: ns, res: ok("Đã ghi nhận lịch bận quân nhân.", item.maLichBan) };
  },

  xoaLichBan(state, maLichBan) {
    const ns = cloneState(state);
    const idx = ns.lichBans.findIndex((l) => l.maLichBan === maLichBan);
    if (idx < 0) return { nextState: state, res: fail("Không tìm thấy lịch bận.") };
    ns.lichBans.splice(idx, 1);
    appendLog(ns, "XOA_LICH_BAN", "LICH_BAN", maLichBan, "Xóa lịch bận");
    return { nextState: ns, res: ok("Đã xóa lịch bận.") };
  },

  trinhHoSo(state, maKeHoach, maCongViec, maDonViNhanDau) {
    if ((maKeHoach != null) === (maCongViec != null)) return { nextState: state, res: fail("Hồ sơ phải gắn đúng một kế hoạch hoặc một công việc đột xuất.") };
    const dvNhan = findDonVi(state, maDonViNhanDau);
    if (!dvNhan || !dvNhan.hoatDong) return { nextState: state, res: fail("Đơn vị nhận đầu không tồn tại hoặc đã ngừng hoạt động.") };

    let dvNguon = 0;
    if (maKeHoach != null) {
      const kh = findKeHoach(state, maKeHoach);
      if (!kh) return { nextState: state, res: fail("Kế hoạch không tồn tại.") };
      if (congViecsCuaKeHoach(state, maKeHoach).length === 0) return { nextState: state, res: fail("Kế hoạch chưa có công việc nào để trình duyệt.") };
      if (findHoSoForKeHoach(state, maKeHoach)) return { nextState: state, res: fail("Kế hoạch này đã được trình hồ sơ trước đó.") };
      dvNguon = kh.maDonViLap;
    } else {
      const cv = findCongViec(state, maCongViec);
      if (!cv) return { nextState: state, res: fail("Công việc không tồn tại.") };
      if (cv.loai !== "DOTXUAT") return { nextState: state, res: fail("Chỉ công việc loại Đột xuất mới được trình hồ sơ độc lập.") };
      if (findHoSoForCongViec(state, maCongViec)) return { nextState: state, res: fail("Công việc này đã được trình hồ sơ trước đó.") };
      dvNguon = cv.maDonViQuanLy;
    }

    if (!coQuyen(state, state.currentTaiKhoanId, "TRINH_HO_SO", dvNguon)) return { nextState: state, res: fail("Tài khoản hiện tại không có quyền trình hồ sơ trong phạm vi đơn vị.") };
    if (!layToTienDonVi(state, dvNguon).includes(maDonViNhanDau)) return { nextState: state, res: fail("Đơn vị nhận đầu phải là đơn vị lập hoặc cấp trên trực tiếp/gián tiếp.") };

    const ns = cloneState(state);
    const hs = { maHoSo: ns.seq.hoSo++, maKeHoach, maCongViec, maNguoiTrinh: ns.currentTaiKhoanId, maDonViNhanDau, trinhLuc: nowSystemIso(ns.systemDate) };
    ns.hoSoDeXuats.push(hs);
    ns.lichSuDuyets.push({
      maHoSo: hs.maHoSo,
      soBuoc: 1,
      maNguoiXuLy: ns.currentTaiKhoanId,
      maDonViXuLy: dvNguon,
      hanhDong: "TRINH",
      maDonViNhan: null,
      thoiDiem: hs.trinhLuc,
      yKien: "Đã trình hồ sơ phê duyệt.",
    });
    appendLog(ns, "TRINH_HO_SO", "HO_SO", hs.maHoSo, `Đơn vị nhận đầu: ${tenDonViDayDu(ns, maDonViNhanDau)}`);
    return { nextState: ns, res: ok("Đã trình hồ sơ đề xuất phê duyệt.", hs.maHoSo) };
  },

  xuLyHoSo(state, maHoSo, maDonViXuLy, hanhDong, maDonViNhan, yKien) {
    const hs = findHoSoById(state, maHoSo);
    if (!hs) return { nextState: state, res: fail("Hồ sơ không tồn tại.") };
    if (!["TIEPNHAN", "CHUYEN", "DUYET", "TUCHOI"].includes(hanhDong)) return { nextState: state, res: fail("Hành động xử lý hồ sơ không hợp lệ.") };
    const dvXuLy = findDonVi(state, maDonViXuLy);
    if (!dvXuLy || !dvXuLy.hoatDong) return { nextState: state, res: fail("Đơn vị xử lý không tồn tại hoặc đã ngừng hoạt động.") };
    if (!coQuyen(state, state.currentTaiKhoanId, "XU_LY_HO_SO", maDonViXuLy)) return { nextState: state, res: fail("Tài khoản không có quyền xử lý hồ sơ tại đơn vị này.") };

    const st = trangThaiHoSoCuaHoSo(state, maHoSo);
    let donViCho = st.maDonViDangCho;
    if (st.hanhDongCuoi === "DUYET" || st.hanhDongCuoi === "TUCHOI") {
      if (hanhDong !== "DUYET" && hanhDong !== "TUCHOI") {
        return { nextState: state, res: fail("Hồ sơ đã kết thúc; chỉ có thể sửa lại quyết định (Phê duyệt / Từ chối) tại đơn vị đã xử lý.") };
      }
      donViCho = st.maDonViXuLy ?? maDonViXuLy;
    }
    if (hanhDong === "TIEPNHAN" && st.hanhDongCuoi === "TIEPNHAN") return { nextState: state, res: fail("Hồ sơ đã được tiếp nhận ở bước hiện tại.") };
    if (donViCho !== maDonViXuLy) return { nextState: state, res: fail(`Hồ sơ đang chờ đơn vị khác xử lý (${tenDonViDayDu(state, donViCho)}).`) };

    if (hanhDong === "CHUYEN") {
      if (!maDonViNhan || maDonViNhan === maDonViXuLy) return { nextState: state, res: fail("Chuyển hồ sơ cần chọn đơn vị cấp trên nhận.") };
      if (dvXuLy.maDonViCha !== maDonViNhan) return { nextState: state, res: fail("Hồ sơ chỉ được chuyển lên đơn vị cha trực tiếp đang hoạt động.") };
      const dvCha = findDonVi(state, maDonViNhan);
      if (!dvCha || !dvCha.hoatDong) return { nextState: state, res: fail("Đơn vị cha trực tiếp đã ngừng hoạt động.") };
    } else if (maDonViNhan != null) {
      return { nextState: state, res: fail("Chỉ hành động CHUYỂN mới có đơn vị nhận.") };
    }

    const ns = cloneState(state);
    const nextBuoc = lichSuCuaHoSo(ns, maHoSo).length + 1;
    ns.lichSuDuyets.push({ maHoSo, soBuoc: nextBuoc, maNguoiXuLy: ns.currentTaiKhoanId, maDonViXuLy, hanhDong, maDonViNhan: hanhDong === "CHUYEN" ? maDonViNhan : null, thoiDiem: nowSystemIso(ns.systemDate), yKien: (yKien || "").trim() });
    appendLog(ns, hanhDong, "HO_SO", maHoSo, (yKien || "").trim());
    return { nextState: ns, res: ok("Đã ghi nhận xử lý hồ sơ.") };
  },

  nopBaoCaoTapThe(state, maCongViec, maDonVi, thucTeLuc, ketQua, lyDo, noiDung) {
    if (!thucTeLuc) return { nextState: state, res: fail("Phải nhập thời điểm thực hiện thực tế.") };
    if (ketQua === "KHONG_HOAN_THANH" && !lyDo?.trim()) return { nextState: state, res: fail("Báo cáo KHÔNG HOÀN THÀNH bắt buộc phải nhập lý do.") };
    if (!isCongViecDuocPhanCong(state, maCongViec)) return { nextState: state, res: fail("Công việc chưa được phê duyệt hoặc lịch không còn hiệu lực.") };
    if (!state.phanCongDonVis.some((p) => p.maCongViec === maCongViec && p.maDonVi === maDonVi)) return { nextState: state, res: fail("Đơn vị chưa được giao công việc này.") };
    if (!coQuyen(state, state.currentTaiKhoanId, "NOP_BAO_CAO", maDonVi)) return { nextState: state, res: fail("Không có quyền nộp báo cáo trong phạm vi đơn vị này.") };

    const ns = cloneState(state);
    const maxLan = ns.baoCaoTapThes.filter((b) => b.maCongViec === maCongViec && b.maDonVi === maDonVi).reduce((m, b) => Math.max(m, b.lanBaoCao), 0);
    const bc = { maBaoCao: ns.seq.baoCaoTT++, maCongViec, maDonVi, lanBaoCao: maxLan + 1, thucTeLuc, ketQua, lyDo: (lyDo || "").trim(), noiDung: (noiDung || "").trim(), maNguoiNhap: ns.currentTaiKhoanId, nhapLuc: nowSystemIso(ns.systemDate) };
    ns.baoCaoTapThes.push(bc);
    appendLog(ns, "NOP_BAO_CAO", "PHAN_CONG_DON_VI", `${maCongViec}:${maDonVi}`, `Lần ${bc.lanBaoCao} - ${ketQua}`);
    return { nextState: ns, res: ok(`Đã nộp báo cáo tập thể lần ${bc.lanBaoCao}.`, bc.maBaoCao) };
  },

  diemDanhNhanhTheoDonVi(state, maBaoCao) {
    const bc = state.baoCaoTapThes.find((b) => b.maBaoCao === maBaoCao);
    if (!bc) return { nextState: state, res: fail("Báo cáo tập thể không tồn tại.") };
    if (!coQuyen(state, state.currentTaiKhoanId, "NOP_BAO_CAO", bc.maDonVi)) {
      return { nextState: state, res: fail("Không có quyền điểm danh trong phạm vi đơn vị này.") };
    }
    const ns = cloneState(state);
    const dvSet = new Set(layConChauDonVi(ns, bc.maDonVi, true));
    let count = 0;
    for (const qt of ns.quaTrinhDonVis) {
      if (qt.denLuc != null || !dvSet.has(qt.maDonVi)) continue;
      const qn = findQuanNhan(ns, qt.maQuanNhan);
      if (!qn || !qn.hoatDong) continue;
      if (ns.thamGiaThucTes.some((t) => t.maBaoCao === maBaoCao && t.maQuanNhan === qn.maQuanNhan)) continue;
      ns.thamGiaThucTes.push({ maBaoCao, maQuanNhan: qn.maQuanNhan, trangThai: "COMAT", lyDo: "" });
      count++;
    }
    appendLog(ns, "DIEM_DANH_NHANH", "THAM_GIA_THUC_TE", maBaoCao, `Điểm danh Có mặt cho ${count} quân nhân`);
    return { nextState: ns, res: ok(count > 0 ? `Đã điểm danh Có mặt cho ${count} quân nhân thuộc đơn vị.` : "Tất cả quân nhân thuộc đơn vị đã được điểm danh.") };
  },

  datLaiMatKhau(state, maTaiKhoanDich, matKhauMoi) {
    const pass = String(matKhauMoi || "").trim();
    if (pass.length < 4) return { nextState: state, res: fail("Mật khẩu mới phải có ít nhất 4 ký tự.") };
    const ns = cloneState(state);
    const tk = findTaiKhoan(ns, maTaiKhoanDich);
    if (!tk) return { nextState: state, res: fail("Không tìm thấy tài khoản.") };
    if (maTaiKhoanDich !== ns.currentTaiKhoanId) {
      const dvDich = donViHienTaiCuaQuanNhan(ns, tk.maQuanNhan) || currentDonViId(ns);
      if (!coQuyen(ns, ns.currentTaiKhoanId, "QUAN_TRI_TAI_KHOAN", dvDich)) {
        return { nextState: state, res: fail("Tài khoản hiện tại không có quyền đặt lại mật khẩu trong phạm vi đơn vị này.") };
      }
    }
    tk.matKhauBam = pass;
    appendLog(ns, maTaiKhoanDich === ns.currentTaiKhoanId ? "DOI_MAT_KHAU" : "DAT_LAI_MAT_KHAU", "TAI_KHOAN", maTaiKhoanDich, tk.tenDangNhap);
    return { nextState: ns, res: ok(`Đã đặt lại mật khẩu cho tài khoản ${tk.tenDangNhap}.`) };
  },

  ghiNhanThamGiaThucTe(state, maBaoCao, maQuanNhan, trangThai, lyDo) {
    if (trangThai !== "COMAT" && !lyDo?.trim()) return { nextState: state, res: fail("Trạng thái VẮNG hoặc MIỄN bắt buộc phải nhập lý do.") };
    if (!findBaoCaoTapThe(state, maBaoCao)) return { nextState: state, res: fail("Báo cáo tập thể không tồn tại.") };
    const ns = cloneState(state);
    const tg = ns.thamGiaThucTes.find((t) => t.maBaoCao === maBaoCao && t.maQuanNhan === maQuanNhan);
    const cleanLyDo = trangThai === "COMAT" ? "" : lyDo.trim();
    if (tg) { tg.trangThai = trangThai; tg.lyDo = cleanLyDo; }
    else ns.thamGiaThucTes.push({ maBaoCao, maQuanNhan, trangThai, lyDo: cleanLyDo });
    appendLog(ns, "GHI_THAM_GIA", "THAM_GIA_THUC_TE", `${maBaoCao}:${maQuanNhan}`, trangThai);
    return { nextState: ns, res: ok("Đã ghi nhận tham gia thực tế.") };
  },

  themNhanXetCaNhan(state, maBaoCao, maQuanNhan, loai, noiDung) {
    if (!noiDung?.trim()) return { nextState: state, res: fail("Nội dung nhận xét không được để trống.") };
    if (!state.thamGiaThucTes.some((t) => t.maBaoCao === maBaoCao && t.maQuanNhan === maQuanNhan)) {
      return { nextState: state, res: fail("Quân nhân chưa có trong danh sách tham gia thực tế của báo cáo này.") };
    }
    const ns = cloneState(state);
    ns.nhanXetCaNhans.push({ maNhanXet: ns.seq.nhanXetCN++, maBaoCao, maQuanNhan, loai, noiDung: noiDung.trim(), maNguoiNhanXet: ns.currentTaiKhoanId, nhanXetLuc: nowSystemIso(ns.systemDate) });
    appendLog(ns, "NHAN_XET_CN", "NHAN_XET_CA_NHAN", `${maBaoCao}:${maQuanNhan}`, loai);
    return { nextState: ns, res: ok("Đã thêm nhận xét cá nhân.") };
  },

  danhGiaTapThe(state, maBaoCao, maDonViDanhGia, hoanThanh, maMuc, lyDo, nhanXet) {
    const bc = findBaoCaoTapThe(state, maBaoCao);
    if (!bc) return { nextState: state, res: fail("Báo cáo tập thể không tồn tại.") };
    const cv = findCongViec(state, bc.maCongViec);
    if (!cv) return { nextState: state, res: fail("Công việc không tồn tại.") };
    if (!coQuyen(state, state.currentTaiKhoanId, "DANH_GIA", maDonViDanhGia)) return { nextState: state, res: fail("Không có quyền đánh giá trong phạm vi đơn vị này.") };
    const validEvaluators = [...layToTienDonVi(state, bc.maDonVi), ...layToTienDonVi(state, cv.maDonViQuanLy)];
    if (!validEvaluators.includes(maDonViDanhGia)) return { nextState: state, res: fail("Đơn vị đánh giá không có thẩm quyền trên báo cáo này.") };

    if (hoanThanh) {
      if (lyDo?.trim()) return { nextState: state, res: fail("Đánh giá Hoàn thành không được kèm lý do không hoàn thành.") };
      if (cv.cheDoDanhGia === "CHATLUONG" && !maMuc) return { nextState: state, res: fail("Công việc chế độ Chất lượng bắt buộc phải chọn Mức đánh giá.") };
    } else {
      if (maMuc || !lyDo?.trim()) return { nextState: state, res: fail("Đánh giá Không hoàn thành không chọn mức đánh giá và bắt buộc phải nhập lý do.") };
    }

    const ns = cloneState(state);
    const maxLan = ns.danhGiaTapThes.filter((d) => d.maBaoCao === maBaoCao && d.maDonViDanhGia === maDonViDanhGia).reduce((m, d) => Math.max(m, d.lanDanhGia), 0);
    const dg = { maDanhGia: ns.seq.danhGiaTT++, maBaoCao, maDonViDanhGia, lanDanhGia: maxLan + 1, hoanThanh, maMuc: hoanThanh ? maMuc : null, lyDo: hoanThanh ? "" : lyDo.trim(), nhanXet: (nhanXet || "").trim(), maNguoiDanhGia: ns.currentTaiKhoanId, danhGiaLuc: nowSystemIso(ns.systemDate) };
    ns.danhGiaTapThes.push(dg);
    appendLog(ns, "DANH_GIA_TT", "BAO_CAO_TAP_THE", maBaoCao, `Lần ${dg.lanDanhGia} | ${hoanThanh ? "Hoàn thành" : "Không hoàn thành"}`);
    return { nextState: ns, res: ok(`Đã ghi nhận đánh giá tập thể lần ${dg.lanDanhGia}.`, dg.maDanhGia) };
  },

  nopBaoCaoCaNhan(state, maViecNho, maQuanNhan, thucTeLuc, ketQua, lyDo, noiDung) {
    if (!thucTeLuc) return { nextState: state, res: fail("Phải nhập thời điểm thực hiện.") };
    if (ketQua === "KHONG_HOAN_THANH" && !lyDo?.trim()) return { nextState: state, res: fail("Báo cáo KHÔNG HOÀN THÀNH bắt buộc phải nhập lý do.") };
    if (!findViecNho(state, maViecNho)) return { nextState: state, res: fail("Việc nhỏ không tồn tại.") };
    if (!state.phanCongCaNhans.some((p) => p.maViecNho === maViecNho && p.maQuanNhan === maQuanNhan)) return { nextState: state, res: fail("Quân nhân chưa được giao việc nhỏ này.") };

    const ns = cloneState(state);
    const maxLan = ns.baoCaoCaNhans.filter((b) => b.maViecNho === maViecNho && b.maQuanNhan === maQuanNhan).reduce((m, b) => Math.max(m, b.lanBaoCao), 0);
    const bc = { maBaoCaoCaNhan: ns.seq.baoCaoCN++, maViecNho, maQuanNhan, lanBaoCao: maxLan + 1, ketQua, lyDo: ketQua === "KHONG_HOAN_THANH" ? lyDo.trim() : "", noiDung: (noiDung || "").trim(), thucTeLuc, maNguoiNhap: ns.currentTaiKhoanId, nhapLuc: nowSystemIso(ns.systemDate) };
    ns.baoCaoCaNhans.push(bc);
    appendLog(ns, "NOP_BAO_CAO_CN", "PHAN_CONG_CA_NHAN", `${maViecNho}:${maQuanNhan}`, `Lần ${bc.lanBaoCao} - ${ketQua}`);
    return { nextState: ns, res: ok(`Đã nộp báo cáo cá nhân lần ${bc.lanBaoCao}.`, bc.maBaoCaoCaNhan) };
  },

  danhGiaCaNhan(state, maBaoCaoCaNhan, maDonViDanhGia, hoanThanh, maMuc, lyDo, nhanXet) {
    const bc = findBaoCaoCaNhan(state, maBaoCaoCaNhan);
    if (!bc) return { nextState: state, res: fail("Báo cáo cá nhân không tồn tại.") };
    const vn = findViecNho(state, bc.maViecNho);
    const cv = vn ? findCongViec(state, vn.maCongViec) : null;
    if (!vn || !cv) return { nextState: state, res: fail("Dữ liệu công việc không tồn tại.") };
    if (!coQuyen(state, state.currentTaiKhoanId, "DANH_GIA", maDonViDanhGia)) return { nextState: state, res: fail("Không có quyền đánh giá trong phạm vi đơn vị này.") };
    if (hoanThanh) {
      if (lyDo?.trim()) return { nextState: state, res: fail("Đánh giá Hoàn thành không được kèm lý do không hoàn thành.") };
      if (cv.cheDoDanhGia === "CHATLUONG" && !maMuc) return { nextState: state, res: fail("Công việc chế độ Chất lượng bắt buộc phải chọn Mức đánh giá.") };
    } else if (maMuc || !lyDo?.trim()) {
      return { nextState: state, res: fail("Đánh giá Không hoàn thành không chọn mức đánh giá và bắt buộc phải nhập lý do.") };
    }
    const ns = cloneState(state);
    const maxLan = ns.danhGiaCaNhans.filter((d) => d.maBaoCaoCaNhan === maBaoCaoCaNhan && d.maDonViDanhGia === maDonViDanhGia).reduce((m, d) => Math.max(m, d.lanDanhGia), 0);
    const dg = { maDanhGiaCaNhan: ns.seq.danhGiaCN++, maBaoCaoCaNhan, maDonViDanhGia, lanDanhGia: maxLan + 1, hoanThanh, maMuc: hoanThanh ? maMuc : null, lyDo: hoanThanh ? "" : lyDo.trim(), nhanXet: (nhanXet || "").trim(), maNguoiDanhGia: ns.currentTaiKhoanId, danhGiaLuc: nowSystemIso(ns.systemDate) };
    ns.danhGiaCaNhans.push(dg);
    appendLog(ns, "DANH_GIA_CN", "BAO_CAO_CA_NHAN", maBaoCaoCaNhan, `Lần ${dg.lanDanhGia}`);
    return { nextState: ns, res: ok(`Đã ghi nhận đánh giá cá nhân lần ${dg.lanDanhGia}.`, dg.maDanhGiaCaNhan) };
  },

  themDonVi(state, dv) {
    if (!dv.kyHieu?.trim() || !dv.tenDonVi?.trim()) return { nextState: state, res: fail("Ký hiệu và tên đơn vị không được để trống.") };
    if (state.donVis.some((d) => d.kyHieu.toLowerCase() === dv.kyHieu.trim().toLowerCase())) return { nextState: state, res: fail("Ký hiệu đơn vị đã tồn tại.") };
    const ns = cloneState(state);
    const item = { ...dv, maDonVi: ns.seq.donVi++, kyHieu: dv.kyHieu.trim(), tenDonVi: dv.tenDonVi.trim() };
    ns.donVis.push(item);
    appendLog(ns, "THEM_DON_VI", "DON_VI", item.maDonVi, item.kyHieu);
    return { nextState: ns, res: ok("Đã thêm đơn vị mới.", item.maDonVi) };
  },

  suaDonVi(state, dv) {
    if (!dv.kyHieu?.trim() || !dv.tenDonVi?.trim()) return { nextState: state, res: fail("Ký hiệu và tên đơn vị không được để trống.") };
    if (dv.maDonViCha != null) {
      if (dv.maDonViCha === dv.maDonVi) return { nextState: state, res: fail("Đơn vị không thể tự làm đơn vị cha của chính mình.") };
      if (layConChauDonVi(state, dv.maDonVi, true).includes(dv.maDonViCha)) return { nextState: state, res: fail("Cây đơn vị không được tạo chu trình.") };
    }
    if (state.donVis.some((d) => d.maDonVi !== dv.maDonVi && d.kyHieu.toLowerCase() === dv.kyHieu.trim().toLowerCase())) {
      return { nextState: state, res: fail("Ký hiệu đơn vị đã tồn tại.") };
    }
    const ns = cloneState(state);
    const target = findDonVi(ns, dv.maDonVi);
    if (!target) return { nextState: state, res: fail("Không tìm thấy đơn vị.") };
    Object.assign(target, { kyHieu: dv.kyHieu.trim(), tenDonVi: dv.tenDonVi.trim(), capDonVi: dv.capDonVi, maDonViCha: dv.maDonViCha, hoatDong: dv.hoatDong });
    appendLog(ns, "SUA_DON_VI", "DON_VI", target.maDonVi, target.kyHieu);
    return { nextState: ns, res: ok("Đã cập nhật thông tin đơn vị.") };
  },

  daoTrangThaiDonVi(state, maDonVi) {
    const ns = cloneState(state);
    const d = findDonVi(ns, maDonVi);
    if (!d) return { nextState: state, res: fail("Không tìm thấy đơn vị.") };
    if (d.hoatDong) {
      if (ns.donVis.some((c) => c.maDonViCha === maDonVi && c.hoatDong)) {
        return { nextState: state, res: fail("Không thể ngừng hoạt động đơn vị khi vẫn còn đơn vị con đang hoạt động.") };
      }
      if (ns.quaTrinhDonVis.some((q) => q.maDonVi === maDonVi && q.denLuc == null && findQuanNhan(ns, q.maQuanNhan)?.hoatDong)) {
        return { nextState: state, res: fail("Không thể ngừng hoạt động đơn vị khi vẫn còn quân nhân đang công tác tại đơn vị.") };
      }
    }
    d.hoatDong = !d.hoatDong;
    appendLog(ns, "TRANG_THAI_DV", "DON_VI", maDonVi, d.hoatDong ? "Hoạt động" : "Ngừng hoạt động");
    return { nextState: ns, res: ok() };
  },

  themQuanNhan(state, qn, maDonViBanDau, tuLuc) {
    if (!qn.soHieu?.trim() || !qn.hoTen?.trim()) return { nextState: state, res: fail("Số hiệu và họ tên quân nhân không được để trống.") };
    if (!findDonVi(state, maDonViBanDau)) return { nextState: state, res: fail("Đơn vị công tác ban đầu không hợp lệ.") };
    if (state.quanNhans.some((q) => q.soHieu.toLowerCase() === qn.soHieu.trim().toLowerCase())) return { nextState: state, res: fail("Số hiệu quân nhân đã tồn tại.") };
    const ns = cloneState(state);
    const item = { ...qn, maQuanNhan: ns.seq.quanNhan++, soHieu: qn.soHieu.trim(), hoTen: qn.hoTen.trim(), hoatDong: true };
    ns.quanNhans.push(item);
    ns.quaTrinhDonVis.push({ maQuanNhan: item.maQuanNhan, tuLuc, maDonVi: maDonViBanDau, denLuc: null });
    appendLog(ns, "THEM_QUAN_NHAN", "QUAN_NHAN", item.maQuanNhan, item.soHieu);
    return { nextState: ns, res: ok("Đã thêm quân nhân mới.", item.maQuanNhan) };
  },

  dieuChuyenQuanNhan(state, maQuanNhan, maDonViMoi, thoiDiem) {
    if (!findQuanNhan(state, maQuanNhan) || !findDonVi(state, maDonViMoi)) return { nextState: state, res: fail("Quân nhân hoặc đơn vị mới không hợp lệ.") };
    const ns = cloneState(state);
    const cur = ns.quaTrinhDonVis.find((q) => q.maQuanNhan === maQuanNhan && q.denLuc == null);
    if (cur) {
      if (cur.tuLuc >= thoiDiem) return { nextState: state, res: fail(`Thời điểm điều chuyển phải lớn hơn thời điểm bắt đầu ở đơn vị cũ (${fmtDateTime(cur.tuLuc)}).`) };
      if (cur.maDonVi === maDonViMoi) return { nextState: state, res: fail("Quân nhân hiện đang thuộc đơn vị này.") };
      cur.denLuc = thoiDiem;
    }
    ns.quaTrinhDonVis.push({ maQuanNhan, tuLuc: thoiDiem, maDonVi: maDonViMoi, denLuc: null });
    appendLog(ns, "DIEU_CHUYEN_DV", "QUAN_NHAN", maQuanNhan, tenDonViDayDu(ns, maDonViMoi));
    return { nextState: ns, res: ok("Đã cập nhật quá trình công tác đơn vị.") };
  },

  themDanhMuc(state, kind, ten) {
    const t = (ten || "").trim();
    if (!t) return { nextState: state, res: fail("Tên danh mục không được để trống.") };
    const ns = cloneState(state);
    if (kind === "CAPBAC") {
      if (ns.capBacs.some((c) => c.tenCapBac.toLowerCase() === t.toLowerCase())) return { nextState: state, res: fail("Cấp bậc này đã tồn tại.") };
      ns.capBacs.push({ maCapBac: ns.seq.capBac++, tenCapBac: t });
      appendLog(ns, "THEM_CAP_BAC", "CAP_BAC", ns.seq.capBac - 1, t);
    } else if (kind === "CHUCVU") {
      if (ns.chucVus.some((c) => c.tenChucVu.toLowerCase() === t.toLowerCase())) return { nextState: state, res: fail("Chức vụ này đã tồn tại.") };
      ns.chucVus.push({ maChucVu: ns.seq.chucVu++, tenChucVu: t });
      appendLog(ns, "THEM_CHUC_VU", "CHUC_VU", ns.seq.chucVu - 1, t);
    } else if (kind === "MUCDG") {
      if (ns.mucDanhGias.some((c) => c.tenMuc.toLowerCase() === t.toLowerCase())) return { nextState: state, res: fail("Mức đánh giá này đã tồn tại.") };
      ns.mucDanhGias.push({ maMuc: ns.seq.mucDanhGia++, tenMuc: t });
      appendLog(ns, "THEM_MUC_DG", "MUC_DANH_GIA", ns.seq.mucDanhGia - 1, t);
    }
    return { nextState: ns, res: ok("Đã thêm danh mục mới.") };
  },

  themTaiKhoan(state, maQuanNhan, tenDangNhap, matKhau) {
    const u = (tenDangNhap || "").trim();
    if (!u || !matKhau) return { nextState: state, res: fail("Tên đăng nhập và mật khẩu không được để trống.") };
    if (!findQuanNhan(state, maQuanNhan)) return { nextState: state, res: fail("Quân nhân không tồn tại.") };
    if (state.taiKhoans.some((t) => t.maQuanNhan === maQuanNhan)) return { nextState: state, res: fail("Quân nhân này đã có tài khoản.") };
    if (state.taiKhoans.some((t) => t.tenDangNhap.toLowerCase() === u.toLowerCase())) return { nextState: state, res: fail("Tên đăng nhập đã tồn tại.") };
    const ns = cloneState(state);
    const tk = { maTaiKhoan: ns.seq.taiKhoan++, maQuanNhan, tenDangNhap: u, matKhauBam: matKhau, khoa: false };
    ns.taiKhoans.push(tk);
    appendLog(ns, "THEM_TAI_KHOAN", "TAI_KHOAN", tk.maTaiKhoan, u);
    return { nextState: ns, res: ok("Đã tạo tài khoản mới.", tk.maTaiKhoan) };
  },

  daoKhoaTaiKhoan(state, maTaiKhoan) {
    if (maTaiKhoan === state.currentTaiKhoanId) return { nextState: state, res: fail("Không thể tự khóa tài khoản đang đăng nhập.") };
    const ns = cloneState(state);
    const t = findTaiKhoan(ns, maTaiKhoan);
    if (!t) return { nextState: state, res: fail("Không tìm thấy tài khoản.") };
    t.khoa = !t.khoa;
    appendLog(ns, "KHOA_TAI_KHOAN", "TAI_KHOAN", maTaiKhoan, t.khoa ? "Khóa" : "Mở khóa");
    return { nextState: ns, res: ok() };
  },

  capQuyen(state, cq) {
    if (state.capQuyens.some((e) => e.maTaiKhoan === cq.maTaiKhoan && e.maChucNang === cq.maChucNang && e.maDonViPhamVi === cq.maDonViPhamVi)) {
      return { nextState: state, res: fail("Quyền này trong phạm vi đơn vị đã được cấp cho tài khoản.") };
    }
    const ns = cloneState(state);
    ns.capQuyens.push(cq);
    appendLog(ns, "CAP_QUYEN", "CAP_QUYEN", `${cq.maTaiKhoan}:${cq.maChucNang}:${cq.maDonViPhamVi}`, cq.baoGomCapDuoi ? "Bao gồm cấp dưới" : "Chỉ đơn vị này");
    return { nextState: ns, res: ok("Đã cấp quyền thành công.") };
  },

  thuHoiQuyen(state, maTaiKhoan, maChucNang, maDonViPhamVi) {
    const ns = cloneState(state);
    const idx = ns.capQuyens.findIndex((e) => e.maTaiKhoan === maTaiKhoan && e.maChucNang === maChucNang && e.maDonViPhamVi === maDonViPhamVi);
    if (idx < 0) return { nextState: state, res: fail("Không tìm thấy phân quyền cần thu hồi.") };
    ns.capQuyens.splice(idx, 1);
    appendLog(ns, "THU_HOI_QUYEN", "CAP_QUYEN", `${maTaiKhoan}:${maChucNang}:${maDonViPhamVi}`, "Thu hồi quyền");
    return { nextState: ns, res: ok() };
  },

  ghiNhanSaoLuu(state, loai, batDau, ketThuc, thanhCong, viTriTep, maKiemTra) {
    if (!coQuyen(state, state.currentTaiKhoanId, "QUAN_TRI_SAO_LUU", currentDonViId(state))) {
      return { nextState: state, res: fail("Tài khoản không có quyền quản trị sao lưu.") };
    }
    if (!viTriTep?.trim()) return { nextState: state, res: fail("Phải chỉ rõ vị trí tệp sao lưu.") };
    if (ketThuc && batDau > ketThuc) return { nextState: state, res: fail("Thời gian bắt đầu không được lớn hơn thời gian kết thúc.") };
    const ns = cloneState(state);
    const sl = { maLan: ns.seq.saoLuu++, maTaiKhoan: ns.currentTaiKhoanId, loai, batDau, ketThuc, thanhCong, viTriTep: viTriTep.trim(), maKiemTra: (maKiemTra || "").trim() };
    ns.lichSuSaoLuus.push(sl);
    appendLog(ns, loai, "SAO_LUU", sl.maLan, sl.viTriTep);
    return { nextState: ns, res: ok("Đã ghi nhận lịch sử sao lưu.", sl.maLan) };
  },

  guiDeXuatKienNghi(state, noiDungDeXuat) {
    const dv = findDonVi(state, currentDonViId(state));
    if (!dv || dv.capDonVi === "TIEUDOAN" || dv.maDonViCha == null) {
      return { nextState: state, res: fail("Tài khoản cấp Tiểu đoàn không sử dụng chức năng Đề xuất kiến nghị.") };
    }
    const clean = (noiDungDeXuat || "").trim();
    if (!clean) return { nextState: state, res: fail("Vui lòng nhập nội dung ý kiến đề xuất.") };
    const ns = cloneState(state);
    if (!Array.isArray(ns.deXuatKienNghis)) ns.deXuatKienNghis = [];
    if (!ns.seq.deXuat) ns.seq.deXuat = ns.deXuatKienNghis.length + 1;
    const dx = {
      maDeXuat: ns.seq.deXuat++,
      maDonViDeXuat: dv.maDonVi,
      maNguoiDeXuat: ns.currentTaiKhoanId,
      maDonViNhan: dv.maDonViCha,
      noiDungDeXuat: clean,
      thoiDiemDeXuat: nowIso(ns),
      trangThai: "MOI",
      maNguoiXuLy: null,
      thoiDiemXuLy: null,
      yKienXuLy: "",
    };
    ns.deXuatKienNghis.push(dx);
    appendLog(ns, "DE_XUAT", "DE_XUAT_KIEN_NGHI", dx.maDeXuat, clean.slice(0, 200));
    return { nextState: ns, res: ok("Đã gửi đề xuất kiến nghị thành công.", dx.maDeXuat) };
  },

  xuLyDeXuatKienNghi(state, maDeXuat, hanhDong, yKien) {
    if (hanhDong !== "DUYET" && hanhDong !== "TUCHOI") {
      return { nextState: state, res: fail("Hành động xử lý chỉ được là DUYET hoặc TUCHOI.") };
    }
    const dvXL = findDonVi(state, currentDonViId(state));
    if (!dvXL) return { nextState: state, res: fail("Không xác định được đơn vị xử lý.") };
    if (dvXL.capDonVi === "LOPCN") {
      return { nextState: state, res: fail("Tài khoản cấp Lớp không có quyền phê duyệt hoặc thay đổi trạng thái.") };
    }
    const dxOrig = (state.deXuatKienNghis || []).find((d) => d.maDeXuat === maDeXuat);
    if (!dxOrig) return { nextState: state, res: fail("Đề xuất kiến nghị không tồn tại.") };
    const dvNguon = findDonVi(state, dxOrig.maDonViDeXuat);
    if (dvXL.capDonVi === "DAIDOI" && (!dvNguon || dvNguon.capDonVi !== "LOPCN" || dvNguon.maDonViCha !== dvXL.maDonVi)) {
      return { nextState: state, res: fail("Tài khoản cấp Đại đội chỉ được phép phê duyệt/từ chối đề xuất của cấp Lớp trực thuộc Đại đội mình.") };
    }
    const ns = cloneState(state);
    const dx = ns.deXuatKienNghis.find((d) => d.maDeXuat === maDeXuat);
    if (!Array.isArray(ns.lichSuXuLyDeXuats)) ns.lichSuXuLyDeXuats = [];
    if (!ns.seq.lichSuDeXuat) ns.seq.lichSuDeXuat = ns.lichSuXuLyDeXuats.length + 1;
    const cleanYK = (yKien || "").trim();
    const ts = nowIso(ns);
    dx.trangThai = hanhDong;
    dx.maNguoiXuLy = ns.currentTaiKhoanId;
    dx.thoiDiemXuLy = ts;
    dx.yKienXuLy = cleanYK;
    const maxBuoc = ns.lichSuXuLyDeXuats
      .filter((l) => l.maDeXuat === maDeXuat)
      .reduce((m, l) => Math.max(m, l.soBuoc), 0);
    ns.lichSuXuLyDeXuats.push({
      maLichSu: ns.seq.lichSuDeXuat++,
      maDeXuat,
      soBuoc: maxBuoc + 1,
      maDonViXuLy: dvXL.maDonVi,
      maNguoiXuLy: ns.currentTaiKhoanId,
      hanhDong,
      thoiDiem: ts,
      yKien: cleanYK,
    });
    appendLog(ns, hanhDong, "DE_XUAT_KIEN_NGHI", maDeXuat, cleanYK.slice(0, 200));
    return { nextState: ns, res: ok(hanhDong === "DUYET" ? "Đã phê duyệt đề xuất kiến nghị." : "Đã từ chối đề xuất kiến nghị.") };
  },
};
