namespace QuanLyCongTac.Models;

public sealed class CapBac
{
    public int MaCapBac { get; set; }
    public string TenCapBac { get; set; } = string.Empty;
}

public sealed class ChucVu
{
    public int MaChucVu { get; set; }
    public string TenChucVu { get; set; } = string.Empty;
}

public sealed class DonVi
{
    public int MaDonVi { get; set; }
    public string KyHieu { get; set; } = string.Empty;
    public string TenDonVi { get; set; } = string.Empty;
    public string CapDonVi { get; set; } = string.Empty; // TIEUDOAN, DAIDOI, TRUNGDOI, LOPCN, TIEUDOI
    public int? MaDonViCha { get; set; }
    public bool HoatDong { get; set; } = true;
}

public sealed class QuanNhan
{
    public int MaQuanNhan { get; set; }
    public string SoHieu { get; set; } = string.Empty;
    public string HoTen { get; set; } = string.Empty;
    public int MaCapBac { get; set; }
    public int MaChucVu { get; set; }
    public bool HoatDong { get; set; } = true;
}

public sealed class QuaTrinhDonVi
{
    public int MaQuanNhan { get; set; }
    public DateTime TuLuc { get; set; }
    public int MaDonVi { get; set; }
    public DateTime? DenLuc { get; set; }
}

public sealed class TaiKhoan
{
    public int MaTaiKhoan { get; set; }
    public int MaQuanNhan { get; set; }
    public string TenDangNhap { get; set; } = string.Empty;
    public string MatKhauBam { get; set; } = string.Empty;
    public bool Khoa { get; set; }
}

public sealed class ChucNang
{
    public string MaChucNang { get; set; } = string.Empty;
    public string TenChucNang { get; set; } = string.Empty;
}

public sealed class CapQuyen
{
    public int MaTaiKhoan { get; set; }
    public string MaChucNang { get; set; } = string.Empty;
    public int MaDonViPhamVi { get; set; }
    public bool BaoGomCapDuoi { get; set; }
}

public sealed class KeHoach
{
    public int MaKeHoach { get; set; }
    public string SoKeHoach { get; set; } = string.Empty;
    public string TenKeHoach { get; set; } = string.Empty;
    public string NoiDung { get; set; } = string.Empty;
    public int MaDonViLap { get; set; }
    public int MaNguoiLap { get; set; }
    public DateTime BatDau { get; set; }
    public DateTime KetThuc { get; set; }
    public DateTime NhapLuc { get; set; }
}

public sealed class MauCongViec
{
    public int MaMau { get; set; }
    public string TenMau { get; set; } = string.Empty;
    public string NoiDungMau { get; set; } = string.Empty;
    public string CheDoDanhGia { get; set; } = "XACNHAN"; // XACNHAN, CHATLUONG
}

public sealed class LichDinhKy
{
    public int MaLich { get; set; }
    public int MaMau { get; set; }
    public int MaDonVi { get; set; }
    public int ThuTrongTuan { get; set; } = 1; // 1 = Thu Hai .. 7 = Chu Nhat
    public TimeSpan GioBatDau { get; set; }
    public TimeSpan GioKetThuc { get; set; }
    public DateTime TuNgay { get; set; }
    public DateTime? DenNgay { get; set; }
    public bool HoatDong { get; set; } = true;
}

public sealed class CongViec
{
    public int MaCongViec { get; set; }
    public string SoCongViec { get; set; } = string.Empty;
    public int? MaKeHoach { get; set; }
    public int MaDonViQuanLy { get; set; }
    public string TenCongViec { get; set; } = string.Empty;
    public string NoiDung { get; set; } = string.Empty;
    public string Loai { get; set; } = "KEHOACH"; // KEHOACH, THUONGXUYEN, DOTXUAT
    public int? MaLich { get; set; }
    public DateTime? NgayLich { get; set; }
    public string CheDoDanhGia { get; set; } = "XACNHAN";
    public DateTime BatDau { get; set; }
    public DateTime KetThuc { get; set; }
    public DateTime? PhatSinhLuc { get; set; }
    public int MaNguoiNhap { get; set; }
    public DateTime NhapLuc { get; set; }
}

public sealed class PhanCongDonVi
{
    public int MaCongViec { get; set; }
    public int MaDonVi { get; set; }
    public string VaiTro { get; set; } = "CHUTRI"; // CHUTRI, PHOIHOP
    public int? MaDonViGiao { get; set; }
    public string NoiDungPhanViec { get; set; } = string.Empty;
    public int? MaNguoiPhuTrach { get; set; }
    public DateTime GiaoLuc { get; set; }
}

public sealed class TrienKhai
{
    public int MaKeHoach { get; set; }
    public int MaCongViecGoc { get; set; }
    public int MaDonViNhan { get; set; }
}

public sealed class ViecNho
{
    public int MaViecNho { get; set; }
    public int MaCongViec { get; set; }
    public int MaDonVi { get; set; }
    public int? MaViecNhoCha { get; set; }
    public string TenViecNho { get; set; } = string.Empty;
    public string NoiDung { get; set; } = string.Empty;
    public DateTime BatDau { get; set; }
    public DateTime KetThuc { get; set; }
    public int MaNguoiTao { get; set; }
    public DateTime TaoLuc { get; set; }
}

public sealed class PhanCongCaNhan
{
    public int MaViecNho { get; set; }
    public int MaQuanNhan { get; set; }
    public DateTime GiaoLuc { get; set; }
}

public sealed class LichBan
{
    public long MaLichBan { get; set; }
    public int MaQuanNhan { get; set; }
    public DateTime BatDau { get; set; }
    public DateTime KetThuc { get; set; }
    public string LoaiBan { get; set; } = "MEM"; // CUNG, MEM
    public string LyDo { get; set; } = string.Empty;
    public int MaNguoiNhap { get; set; }
    public DateTime NhapLuc { get; set; }
}

public sealed class HoSoDeXuat
{
    public long MaHoSo { get; set; }
    public int? MaKeHoach { get; set; }
    public int? MaCongViec { get; set; }
    public int MaNguoiTrinh { get; set; }
    public int MaDonViNhanDau { get; set; }
    public DateTime TrinhLuc { get; set; }
}

public sealed class LichSuDuyet
{
    public long MaHoSo { get; set; }
    public int SoBuoc { get; set; }
    public int MaNguoiXuLy { get; set; }
    public int MaDonViXuLy { get; set; }
    public string HanhDong { get; set; } = string.Empty; // TIEPNHAN, CHUYEN, DUYET, TUCHOI
    public int? MaDonViNhan { get; set; }
    public DateTime ThoiDiem { get; set; }
    public string YKien { get; set; } = string.Empty;
}

public sealed class BaoCaoTapThe
{
    public long MaBaoCao { get; set; }
    public int MaCongViec { get; set; }
    public int MaDonVi { get; set; }
    public int LanBaoCao { get; set; } = 1;
    public DateTime ThucTeLuc { get; set; }
    public string KetQua { get; set; } = "HOAN_THANH"; // DANG_LAM, HOAN_THANH, KHONG_HOAN_THANH
    public string LyDo { get; set; } = string.Empty;
    public string NoiDung { get; set; } = string.Empty;
    public int MaNguoiNhap { get; set; }
    public DateTime NhapLuc { get; set; }
}

public sealed class ThamGiaThucTe
{
    public long MaBaoCao { get; set; }
    public int MaQuanNhan { get; set; }
    public string TrangThai { get; set; } = "COMAT"; // COMAT, VANG, MIEN
    public string LyDo { get; set; } = string.Empty;
}

public sealed class MucDanhGia
{
    public int MaMuc { get; set; }
    public string TenMuc { get; set; } = string.Empty;
}

public sealed class DanhGiaTapThe
{
    public long MaDanhGia { get; set; }
    public long MaBaoCao { get; set; }
    public int MaDonViDanhGia { get; set; }
    public int LanDanhGia { get; set; } = 1;
    public bool HoanThanh { get; set; } = true;
    public int? MaMuc { get; set; }
    public string LyDo { get; set; } = string.Empty;
    public string NhanXet { get; set; } = string.Empty;
    public int MaNguoiDanhGia { get; set; }
    public DateTime DanhGiaLuc { get; set; }
}

public sealed class NhanXetCaNhan
{
    public long MaNhanXet { get; set; }
    public long MaBaoCao { get; set; }
    public int MaQuanNhan { get; set; }
    public string Loai { get; set; } = "TICHCUC"; // TICHCUC, CANRUTKINHNGHIEM
    public string NoiDung { get; set; } = string.Empty;
    public int MaNguoiNhanXet { get; set; }
    public DateTime NhanXetLuc { get; set; }
}

public sealed class BaoCaoCaNhan
{
    public long MaBaoCaoCaNhan { get; set; }
    public int MaViecNho { get; set; }
    public int MaQuanNhan { get; set; }
    public int LanBaoCao { get; set; } = 1;
    public string KetQua { get; set; } = "HOAN_THANH";
    public string LyDo { get; set; } = string.Empty;
    public string NoiDung { get; set; } = string.Empty;
    public DateTime ThucTeLuc { get; set; }
    public int MaNguoiNhap { get; set; }
    public DateTime NhapLuc { get; set; }
}

public sealed class DanhGiaCaNhan
{
    public long MaDanhGiaCaNhan { get; set; }
    public long MaBaoCaoCaNhan { get; set; }
    public int MaDonViDanhGia { get; set; }
    public int LanDanhGia { get; set; } = 1;
    public bool HoanThanh { get; set; } = true;
    public int? MaMuc { get; set; }
    public string LyDo { get; set; } = string.Empty;
    public string NhanXet { get; set; } = string.Empty;
    public int MaNguoiDanhGia { get; set; }
    public DateTime DanhGiaLuc { get; set; }
}

public sealed class NhatKyThaoTac
{
    public long MaNhatKy { get; set; }
    public int? MaTaiKhoan { get; set; }
    public DateTime ThoiDiem { get; set; }
    public string LoaiThaoTac { get; set; } = string.Empty;
    public string DoiTuong { get; set; } = string.Empty;
    public string MaDoiTuong { get; set; } = string.Empty;
    public string ChiTiet { get; set; } = string.Empty;
}

public sealed class LichSuSaoLuu
{
    public long MaLan { get; set; }
    public int? MaTaiKhoan { get; set; }
    public string Loai { get; set; } = "FULL"; // FULL, DIFF, LOG, RESTORE
    public DateTime BatDau { get; set; }
    public DateTime? KetThuc { get; set; }
    public bool? ThanhCong { get; set; }
    public string ViTriTep { get; set; } = string.Empty;
    public string MaKiemTra { get; set; } = string.Empty;
}

public sealed class TrangThaiHoSo
{
    public long MaHoSo { get; set; }
    public string HanhDongCuoi { get; set; } = string.Empty;
    public int? MaDonViXuLy { get; set; }
    public int? MaDonViNhan { get; set; }
    public int MaDonViDangCho { get; set; }
    public DateTime ThoiDiem { get; set; }
    public string TenTrangThaiHienThi { get; set; } = "Chưa trình";
}

public sealed class XungDotResult
{
    public string MucDo { get; set; } = "KHONG_GHI_NHAN"; // KHONG_GHI_NHAN, MEM, CUNG
    public string ChiTiet { get; set; } = string.Empty;
}

public sealed class OpResult
{
    public bool Ok { get; set; }
    public bool RequiresSoftConflictConfirm { get; set; }
    public string Message { get; set; } = string.Empty;
    public long CreatedId { get; set; }

    public static OpResult Success(string msg = "", long id = 0) => new()
    {
        Ok = true,
        Message = msg,
        CreatedId = id
    };

    public static OpResult Fail(string msg, bool softConflict = false) => new()
    {
        Ok = false,
        RequiresSoftConflictConfirm = softConflict,
        Message = msg
    };
}

public static class DomainFormatters
{
    public static string FormatCapDonVi(string cap) => cap switch
    {
        "TIEUDOAN" => "Tiểu đoàn",
        "DAIDOI" => "Đại đội",
        "TRUNGDOI" => "Trung đội",
        "LOPCN" => "Lớp chuyên ngành",
        "TIEUDOI" => "Tiểu đội",
        _ => cap
    };

    public static string FormatLoaiCongViec(string loai) => loai switch
    {
        "KEHOACH" => "Kế hoạch",
        "THUONGXUYEN" => "Thường xuyên",
        "DOTXUAT" => "Đột xuất",
        _ => loai
    };

    public static string FormatCheDoDanhGia(string cheDo) => cheDo switch
    {
        "XACNHAN" => "Xác nhận",
        "CHATLUONG" => "Chất lượng",
        _ => cheDo
    };

    public static string FormatVaiTro(string vaiTro) => vaiTro switch
    {
        "CHUTRI" => "Chủ trì",
        "PHOIHOP" => "Phối hợp",
        _ => vaiTro
    };

    public static string FormatThuTrongTuan(int thuIso) => thuIso switch
    {
        1 => "Thứ Hai",
        2 => "Thứ Ba",
        3 => "Thứ Tư",
        4 => "Thứ Năm",
        5 => "Thứ Sáu",
        6 => "Thứ Bảy",
        7 => "Chủ Nhật",
        _ => thuIso.ToString()
    };

    public static int ToIsoDayOfWeek(DayOfWeek dow) => dow switch
    {
        DayOfWeek.Monday => 1,
        DayOfWeek.Tuesday => 2,
        DayOfWeek.Wednesday => 3,
        DayOfWeek.Thursday => 4,
        DayOfWeek.Friday => 5,
        DayOfWeek.Saturday => 6,
        DayOfWeek.Sunday => 7,
        _ => 1
    };

    public static string FormatHanhDongDuyet(string hd) => hd switch
    {
        "MOI" => "Chờ tiếp nhận",
        "TRINH" => "Trình hồ sơ",
        "TIEPNHAN" => "Tiếp nhận",
        "CHUYEN" => "Chuyển cấp trên",
        "DUYET" => "Phê duyệt",
        "TUCHOI" => "Từ chối",
        _ => hd
    };

    public static string FormatKetQuaBaoCao(string kq) => kq switch
    {
        "DANG_LAM" => "Đang thực hiện",
        "HOAN_THANH" => "Hoàn thành",
        "KHONG_HOAN_THANH" => "Không hoàn thành",
        _ => kq
    };

    public static string FormatTrangThaiThamGia(string tt) => tt switch
    {
        "COMAT" => "Có mặt",
        "VANG" => "Vắng",
        "MIEN" => "Miễn",
        _ => tt
    };

    public static string FormatLoaiLichBan(string lb) => lb switch
    {
        "CUNG" => "Bận cứng",
        "MEM" => "Bận mềm",
        _ => lb
    };

    public static string FormatLoaiNhanXet(string loai) => loai switch
    {
        "TICHCUC" => "Tích cực",
        "CANRUTKINHNGHIEM" => "Cần rút kinh nghiệm",
        _ => loai
    };
}

public sealed class DeXuatKienNghi
{
    public long MaDeXuat { get; set; }
    public int MaDonViDeXuat { get; set; }
    public int MaNguoiDeXuat { get; set; }
    public int MaDonViNhan { get; set; }
    public string NoiDungDeXuat { get; set; } = string.Empty;
    public DateTime ThoiDiemDeXuat { get; set; }
    public string TrangThai { get; set; } = "MOI"; // MOI, DUYET, TUCHOI
    public int? MaNguoiXuLy { get; set; }
    public DateTime? ThoiDiemXuLy { get; set; }
    public string YKienXuLy { get; set; } = string.Empty;
}

public sealed class LichSuXuLyDeXuat
{
    public long MaLichSu { get; set; }
    public long MaDeXuat { get; set; }
    public int SoBuoc { get; set; }
    public int MaDonViXuLy { get; set; }
    public int MaNguoiXuLy { get; set; }
    public string HanhDong { get; set; } = "DUYET"; // DUYET, TUCHOI
    public DateTime ThoiDiem { get; set; }
    public string YKien { get; set; } = string.Empty;
}
