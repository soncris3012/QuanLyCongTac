#pragma once

#include <QDate>
#include <QDateTime>
#include <QString>
#include <QTime>
#include <optional>

namespace Domain {

// ============================================================================
// 1.1. To chuc va quan so
// ============================================================================

struct CapBac {
    int maCapBac = 0;
    QString tenCapBac;
};

struct ChucVu {
    int maChucVu = 0;
    QString tenChucVu;
};

struct DonVi {
    int maDonVi = 0;
    QString kyHieu;
    QString tenDonVi;
    QString capDonVi; // TIEUDOAN, DAIDOI, TRUNGDOI, LOPCN, TIEUDOI
    std::optional<int> maDonViCha;
    bool hoatDong = true;
};

struct QuanNhan {
    int maQuanNhan = 0;
    QString soHieu;
    QString hoTen;
    int maCapBac = 0;
    int maChucVu = 0;
    bool hoatDong = true;
};

struct QuaTrinhDonVi {
    int maQuanNhan = 0;
    QDateTime tuLuc;
    int maDonVi = 0;
    std::optional<QDateTime> denLuc;
};

// ============================================================================
// 1.2. Tai khoan va phan quyen theo pham vi
// ============================================================================

struct TaiKhoan {
    int maTaiKhoan = 0;
    int maQuanNhan = 0;
    QString tenDangNhap;
    QString matKhauBam;
    bool khoa = false;
};

struct ChucNang {
    QString maChucNang;
    QString tenChucNang;
};

struct CapQuyen {
    int maTaiKhoan = 0;
    QString maChucNang;
    int maDonViPhamVi = 0;
    bool baoGomCapDuoi = false;
};

// ============================================================================
// 1.3. Ke hoach va lich dinh ky
// ============================================================================

struct KeHoach {
    int maKeHoach = 0;
    QString soKeHoach;
    QString tenKeHoach;
    QString noiDung;
    int maDonViLap = 0;
    int maNguoiLap = 0;
    QDateTime batDau;
    QDateTime ketThuc;
    QDateTime nhapLuc;
};

struct MauCongViec {
    int maMau = 0;
    QString tenMau;
    QString noiDungMau;
    QString cheDoDanhGia; // XACNHAN, CHATLUONG
};

struct LichDinhKy {
    int maLich = 0;
    int maMau = 0;
    int maDonVi = 0;
    int thuTrongTuan = 1; // 1 = Thu Hai .. 7 = Chu Nhat (ISO)
    QTime gioBatDau;
    QTime gioKetThuc;
    QDate tuNgay;
    std::optional<QDate> denNgay;
    bool hoatDong = true;
};

// ============================================================================
// 1.4. Cong viec, phan cong va trien khai
// ============================================================================

struct CongViec {
    int maCongViec = 0;
    QString soCongViec;
    std::optional<int> maKeHoach;
    int maDonViQuanLy = 0;
    QString tenCongViec;
    QString noiDung;
    QString loai; // KEHOACH, THUONGXUYEN, DOTXUAT
    std::optional<int> maLich;
    std::optional<QDate> ngayLich;
    QString cheDoDanhGia; // XACNHAN, CHATLUONG
    QDateTime batDau;
    QDateTime ketThuc;
    std::optional<QDateTime> phatSinhLuc;
    int maNguoiNhap = 0;
    QDateTime nhapLuc;
};

struct PhanCongDonVi {
    int maCongViec = 0;
    int maDonVi = 0;
    QString vaiTro; // CHUTRI, PHOIHOP
    std::optional<int> maDonViGiao;
    QString noiDungPhanViec;
    std::optional<int> maNguoiPhuTrach;
    QDateTime giaoLuc;
};

struct TrienKhai {
    int maKeHoach = 0;
    int maCongViecGoc = 0;
    int maDonViNhan = 0;
};

struct ViecNho {
    int maViecNho = 0;
    int maCongViec = 0;
    int maDonVi = 0;
    std::optional<int> maViecNhoCha;
    QString tenViecNho;
    QString noiDung;
    QDateTime batDau;
    QDateTime ketThuc;
    int maNguoiTao = 0;
    QDateTime taoLuc;
};

struct PhanCongCaNhan {
    int maViecNho = 0;
    int maQuanNhan = 0;
    QDateTime giaoLuc;
};

// ============================================================================
// 1.5. Dieu phoi lich ban
// ============================================================================

struct LichBan {
    qint64 maLichBan = 0;
    int maQuanNhan = 0;
    QDateTime batDau;
    QDateTime ketThuc;
    QString loaiBan; // CUNG, MEM
    QString lyDo;
    int maNguoiNhap = 0;
    QDateTime nhapLuc;
};

// ============================================================================
// 1.6. Trinh va phe duyet ho so
// ============================================================================

struct HoSoDeXuat {
    qint64 maHoSo = 0;
    std::optional<int> maKeHoach;
    std::optional<int> maCongViec;
    int maNguoiTrinh = 0;
    int maDonViNhanDau = 0;
    QDateTime trinhLuc;
};

struct LichSuDuyet {
    qint64 maHoSo = 0;
    int soBuoc = 0;
    int maNguoiXuLy = 0;
    int maDonViXuLy = 0;
    QString hanhDong; // TIEPNHAN, CHUYEN, DUYET, TUCHOI
    std::optional<int> maDonViNhan;
    QDateTime thoiDiem;
    QString yKien;
};

// ============================================================================
// 1.7. Bao cao tap the, tham gia thuc te va danh gia tap the
// ============================================================================

struct BaoCaoTapThe {
    qint64 maBaoCao = 0;
    int maCongViec = 0;
    int maDonVi = 0;
    int lanBaoCao = 1;
    QDateTime thucTeLuc;
    QString ketQua; // DANG_LAM, HOAN_THANH, KHONG_HOAN_THANH
    QString lyDo;
    QString noiDung;
    int maNguoiNhap = 0;
    QDateTime nhapLuc;
};

struct ThamGiaThucTe {
    qint64 maBaoCao = 0;
    int maQuanNhan = 0;
    QString trangThai; // COMAT, VANG, MIEN
    QString lyDo;
};

struct MucDanhGia {
    int maMuc = 0;
    QString tenMuc;
};

struct DanhGiaTapThe {
    qint64 maDanhGia = 0;
    qint64 maBaoCao = 0;
    int maDonViDanhGia = 0;
    int lanDanhGia = 1;
    bool hoanThanh = true;
    std::optional<int> maMuc;
    QString lyDo;
    QString nhanXet;
    int maNguoiDanhGia = 0;
    QDateTime danhGiaLuc;
};

struct NhanXetCaNhan {
    qint64 maNhanXet = 0;
    qint64 maBaoCao = 0;
    int maQuanNhan = 0;
    QString loai; // TICHCUC, CANRUTKINHNGHIEM
    QString noiDung;
    int maNguoiNhanXet = 0;
    QDateTime nhanXetLuc;
};

// ============================================================================
// 1.8. Bao cao va danh gia cong viec ca nhan
// ============================================================================

struct BaoCaoCaNhan {
    qint64 maBaoCaoCaNhan = 0;
    int maViecNho = 0;
    int maQuanNhan = 0;
    int lanBaoCao = 1;
    QString ketQua; // DANG_LAM, HOAN_THANH, KHONG_HOAN_THANH
    QString lyDo;
    QString noiDung;
    QDateTime thucTeLuc;
    int maNguoiNhap = 0;
    QDateTime nhapLuc;
};

struct DanhGiaCaNhan {
    qint64 maDanhGiaCaNhan = 0;
    qint64 maBaoCaoCaNhan = 0;
    int maDonViDanhGia = 0;
    int lanDanhGia = 1;
    bool hoanThanh = true;
    std::optional<int> maMuc;
    QString lyDo;
    QString nhanXet;
    int maNguoiDanhGia = 0;
    QDateTime danhGiaLuc;
};

// ============================================================================
// 1.9. Van hanh, nhat ky va sao luu
// ============================================================================

struct NhatKyThaoTac {
    qint64 maNhatKy = 0;
    std::optional<int> maTaiKhoan;
    QDateTime thoiDiem;
    QString loaiThaoTac;
    QString doiTuong;
    QString maDoiTuong;
    QString chiTiet;
};

struct LichSuSaoLuu {
    qint64 maLan = 0;
    std::optional<int> maTaiKhoan;
    QString loai; // FULL, DIFF, LOG, RESTORE
    QDateTime batDau;
    std::optional<QDateTime> ketThuc;
    std::optional<bool> thanhCong;
    QString viTriTep;
    QString maKiemTra;
};

// ============================================================================
// View / Helper DTOs
// ============================================================================

struct TrangThaiHoSo {
    qint64 maHoSo = 0;
    QString hanhDongCuoi; // MOI, TIEPNHAN, CHUYEN, DUYET, TUCHOI
    std::optional<int> maDonViXuLy;
    std::optional<int> maDonViNhan;
    int maDonViDangCho = 0;
    QDateTime thoiDiem;
    QString tenTrangThaiHienThi; // Chua trinh, Dang trinh, Da phe duyet, Tu choi
};

struct XungDotResult {
    QString mucDo; // KHONG_GHI_NHAN, MEM, CUNG
    QString chiTiet;
};

struct OpResult {
    bool ok = false;
    bool requiresSoftConflictConfirm = false;
    QString message;
    qint64 createdId = 0;

    static OpResult success(const QString &msg = QString(), qint64 id = 0) {
        OpResult r;
        r.ok = true;
        r.message = msg;
        r.createdId = id;
        return r;
    }

    static OpResult fail(const QString &msg, bool softConflict = false) {
        OpResult r;
        r.ok = false;
        r.requiresSoftConflictConfirm = softConflict;
        r.message = msg;
        return r;
    }
};

// ============================================================================
// Dinh dang hien thi tieng Viet chuan
// ============================================================================

inline QString formatCapDonVi(const QString &cap) {
    if (cap == QStringLiteral("TIEUDOAN")) return QStringLiteral("Tiểu đoàn");
    if (cap == QStringLiteral("DAIDOI"))   return QStringLiteral("Đại đội");
    if (cap == QStringLiteral("TRUNGDOI")) return QStringLiteral("Trung đội");
    if (cap == QStringLiteral("LOPCN"))    return QStringLiteral("Lớp chuyên ngành");
    if (cap == QStringLiteral("TIEUDOI"))  return QStringLiteral("Tiểu đội");
    return cap;
}

inline QString formatLoaiCongViec(const QString &loai) {
    if (loai == QStringLiteral("KEHOACH"))     return QStringLiteral("Kế hoạch");
    if (loai == QStringLiteral("THUONGXUYEN")) return QStringLiteral("Thường xuyên");
    if (loai == QStringLiteral("DOTXUAT"))     return QStringLiteral("Đột xuất");
    return loai;
}

inline QString formatCheDoDanhGia(const QString &cheDo) {
    if (cheDo == QStringLiteral("XACNHAN"))   return QStringLiteral("Xác nhận");
    if (cheDo == QStringLiteral("CHATLUONG")) return QStringLiteral("Chất lượng");
    return cheDo;
}

inline QString formatVaiTro(const QString &vaiTro) {
    if (vaiTro == QStringLiteral("CHUTRI"))  return QStringLiteral("Chủ trì");
    if (vaiTro == QStringLiteral("PHOIHOP")) return QStringLiteral("Phối hợp");
    return vaiTro;
}

inline QString formatThuTrongTuan(int thuISO) {
    switch (thuISO) {
    case 1: return QStringLiteral("Thứ Hai");
    case 2: return QStringLiteral("Thứ Ba");
    case 3: return QStringLiteral("Thứ Tư");
    case 4: return QStringLiteral("Thứ Năm");
    case 5: return QStringLiteral("Thứ Sáu");
    case 6: return QStringLiteral("Thứ Bảy");
    case 7: return QStringLiteral("Chủ Nhật");
    default: return QString::number(thuISO);
    }
}

inline QString formatHanhDongDuyet(const QString &hd) {
    if (hd == QStringLiteral("MOI"))      return QStringLiteral("Chờ tiếp nhận");
    if (hd == QStringLiteral("TIEPNHAN")) return QStringLiteral("Tiếp nhận");
    if (hd == QStringLiteral("CHUYEN"))   return QStringLiteral("Chuyển cấp trên");
    if (hd == QStringLiteral("DUYET"))    return QStringLiteral("Phê duyệt");
    if (hd == QStringLiteral("TUCHOI"))   return QStringLiteral("Từ chối");
    return hd;
}

inline QString formatKetQuaBaoCao(const QString &kq) {
    if (kq == QStringLiteral("DANG_LAM"))         return QStringLiteral("Đang thực hiện");
    if (kq == QStringLiteral("HOAN_THANH"))       return QStringLiteral("Hoàn thành");
    if (kq == QStringLiteral("KHONG_HOAN_THANH")) return QStringLiteral("Không hoàn thành");
    return kq;
}

inline QString formatTrangThaiThamGia(const QString &tt) {
    if (tt == QStringLiteral("COMAT")) return QStringLiteral("Có mặt");
    if (tt == QStringLiteral("VANG"))  return QStringLiteral("Vắng");
    if (tt == QStringLiteral("MIEN"))  return QStringLiteral("Miễn");
    return tt;
}

inline QString formatLoaiLichBan(const QString &lb) {
    if (lb == QStringLiteral("CUNG")) return QStringLiteral("Bận cứng");
    if (lb == QStringLiteral("MEM"))  return QStringLiteral("Bận mềm");
    return lb;
}

inline QString formatLoaiNhanXet(const QString &loai) {
    if (loai == QStringLiteral("TICHCUC"))         return QStringLiteral("Tích cực");
    if (loai == QStringLiteral("CANRUTKINHNGHIEM")) return QStringLiteral("Cần rút kinh nghiệm");
    return loai;
}

} // namespace Domain
