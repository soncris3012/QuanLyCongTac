using QuanLyCongTac.Models;

namespace QuanLyCongTac.Data;

public sealed partial class MockRepository
{
    public static MockRepository Instance { get; } = new();

    public event Action? DataChanged;
    public event Action? SessionChanged;

    public DateTime SystemDate { get; } = new(2026, 12, 10);
    public int CurrentTaiKhoanId { get; private set; } = 1;

    public List<CapBac> CapBacs { get; } = [];
    public List<ChucVu> ChucVus { get; } = [];
    public List<DonVi> DonVis { get; } = [];
    public List<QuanNhan> QuanNhans { get; } = [];
    public List<QuaTrinhDonVi> QuaTrinhDonVis { get; } = [];
    public List<TaiKhoan> TaiKhoans { get; } = [];
    public List<ChucNang> ChucNangs { get; } = [];
    public List<CapQuyen> CapQuyens { get; } = [];
    public List<KeHoach> KeHoachs { get; } = [];
    public List<MauCongViec> MauCongViecs { get; } = [];
    public List<LichDinhKy> LichDinhKys { get; } = [];
    public List<CongViec> CongViecs { get; } = [];
    public List<PhanCongDonVi> PhanCongDonVis { get; } = [];
    public List<TrienKhai> TrienKhais { get; } = [];
    public List<ViecNho> ViecNhos { get; } = [];
    public List<PhanCongCaNhan> PhanCongCaNhans { get; } = [];
    public List<LichBan> LichBans { get; } = [];
    public List<HoSoDeXuat> HoSoDeXuats { get; } = [];
    public List<LichSuDuyet> LichSuDuyets { get; } = [];
    public List<BaoCaoTapThe> BaoCaoTapThes { get; } = [];
    public List<ThamGiaThucTe> ThamGiaThucTes { get; } = [];
    public List<MucDanhGia> MucDanhGias { get; } = [];
    public List<DanhGiaTapThe> DanhGiaTapThes { get; } = [];
    public List<NhanXetCaNhan> NhanXetCaNhans { get; } = [];
    public List<BaoCaoCaNhan> BaoCaoCaNhans { get; } = [];
    public List<DanhGiaCaNhan> DanhGiaCaNhans { get; } = [];
    public List<NhatKyThaoTac> NhatKys { get; } = [];
    public List<LichSuSaoLuu> LichSuSaoLuus { get; } = [];
    public List<DeXuatKienNghi> DeXuatKienNghis { get; } = [];
    public List<LichSuXuLyDeXuat> LichSuXuLyDeXuats { get; } = [];

    private int _nextCapBacId = 1;
    private int _nextChucVuId = 1;
    private int _nextDonViId = 1;
    private int _nextQuanNhanId = 1;
    private int _nextTaiKhoanId = 1;
    private int _nextKeHoachId = 1;
    private int _nextMauId = 1;
    private int _nextLichId = 1;
    private int _nextCongViecId = 1;
    private int _nextViecNhoId = 1;
    private long _nextLichBanId = 1;
    private long _nextHoSoId = 1;
    private long _nextBaoCaoTTId = 1;
    private int _nextMucDanhGiaId = 1;
    private long _nextDanhGiaTTId = 1;
    private long _nextNhanXetCNId = 1;
    private long _nextBaoCaoCNId = 1;
    private long _nextDanhGiaCNId = 1;
    private long _nextNhatKyId = 1;
    private long _nextSaoLuuId = 1;
    private long _nextDeXuatId = 1;
    private long _nextLichSuDeXuatId = 1;

    private MockRepository()
    {
        InitSeedData();
    }

    public OpResult ResetDataWithResult()
    {
        if (IsSqlConnected)
            return SqlResetData();
        ResetDataLocal();
        return OpResult.Success("Đã khôi phục toàn bộ dữ liệu mẫu.");
    }

    public void ResetData() => ResetDataWithResult();

    private void ResetDataLocal()
    {
        CapBacs.Clear();
        ChucVus.Clear();
        DonVis.Clear();
        QuanNhans.Clear();
        QuaTrinhDonVis.Clear();
        TaiKhoans.Clear();
        ChucNangs.Clear();
        CapQuyens.Clear();
        KeHoachs.Clear();
        MauCongViecs.Clear();
        LichDinhKys.Clear();
        CongViecs.Clear();
        PhanCongDonVis.Clear();
        TrienKhais.Clear();
        ViecNhos.Clear();
        PhanCongCaNhans.Clear();
        LichBans.Clear();
        HoSoDeXuats.Clear();
        LichSuDuyets.Clear();
        BaoCaoTapThes.Clear();
        ThamGiaThucTes.Clear();
        MucDanhGias.Clear();
        DanhGiaTapThes.Clear();
        NhanXetCaNhans.Clear();
        BaoCaoCaNhans.Clear();
        DanhGiaCaNhans.Clear();
        NhatKys.Clear();
        LichSuSaoLuus.Clear();
        DeXuatKienNghis.Clear();
        LichSuXuLyDeXuats.Clear();

        _nextCapBacId = 1;
        _nextChucVuId = 1;
        _nextDonViId = 1;
        _nextQuanNhanId = 1;
        _nextTaiKhoanId = 1;
        _nextKeHoachId = 1;
        _nextMauId = 1;
        _nextLichId = 1;
        _nextCongViecId = 1;
        _nextViecNhoId = 1;
        _nextLichBanId = 1;
        _nextHoSoId = 1;
        _nextBaoCaoTTId = 1;
        _nextMucDanhGiaId = 1;
        _nextDanhGiaTTId = 1;
        _nextNhanXetCNId = 1;
        _nextBaoCaoCNId = 1;
        _nextDanhGiaCNId = 1;
        _nextNhatKyId = 1;
        _nextSaoLuuId = 1;

        InitSeedData();
        SessionChanged?.Invoke();
        DataChanged?.Invoke();
    }

    private void InitSeedData()
    {
        SeedUnitsAndPersonnel();
        SeedWorkflowData();
    }

    private void SeedWorkflowData()
    {
        int dvD1 = FindDonViByKyHieu("d1")!.MaDonVi;
        int dvC157 = FindDonViByKyHieu("c157")!.MaDonVi;
        int dvC158 = FindDonViByKyHieu("c158")!.MaDonVi;
        int dvC159 = FindDonViByKyHieu("c159")!.MaDonVi;
        int dvC160 = FindDonViByKyHieu("c160")!.MaDonVi;
        int dvCCLC = FindDonViByKyHieu("cCLC")!.MaDonVi;

        const int tkD1 = 1;
        const int tkKH = 2;
        const int tkC157 = 3;
        const int tkC158 = 4;

        int AddMau(string ten, string noiDung, string cheDo)
        {
            var m = new MauCongViec
            {
                MaMau = _nextMauId++,
                TenMau = ten,
                NoiDungMau = noiDung,
                CheDoDanhGia = cheDo
            };
            MauCongViecs.Add(m);
            return m.MaMau;
        }

        int m1 = AddMau("Sinh hoạt tuần", "Tổ chức sinh hoạt, đánh giá kết quả tuần, triển khai nhiệm vụ tuần tới.", "CHATLUONG");
        int m2 = AddMau("Vệ sinh doanh trại", "Tổng dọn vệ sinh khu vực ở, khuôn viên, hành lang, nhà ăn.", "XACNHAN");
        int m3 = AddMau("Kiểm tra nội vụ", "Kiểm tra trật tự nội vụ, vệ sinh, sắp xếp quân tư trang.", "CHATLUONG");
        int m4 = AddMau("Trực ban, trực nhật", "Tổ chức lực lượng trực ban, trực nhật theo phân công.", "XACNHAN");
        int m5 = AddMau("Kiểm tra quản trị trang bị", "Kiểm tra, thống kê, bảo quản quân trang, quân dụng.", "CHATLUONG");
        AddMau("Sinh hoạt chính trị", "Tổ chức sinh hoạt chính trị, quán triệt chỉ thị, nghị quyết.", "CHATLUONG");
        int m7 = AddMau("Vệ sinh khu vực", "Vệ sinh khu vực giảng đường, sân bãi và khu sinh hoạt chung.", "XACNHAN");

        int AddLich(int maMau, int maDonVi, int thu, TimeSpan gb, TimeSpan gk, DateTime tu, DateTime? den, bool hd)
        {
            var l = new LichDinhKy
            {
                MaLich = _nextLichId++,
                MaMau = maMau,
                MaDonVi = maDonVi,
                ThuTrongTuan = thu,
                GioBatDau = gb,
                GioKetThuc = gk,
                TuNgay = tu,
                DenNgay = den,
                HoatDong = hd
            };
            LichDinhKys.Add(l);
            return l.MaLich;
        }

        AddLich(m1, dvD1,   1, new TimeSpan(19, 0, 0), new TimeSpan(20, 30, 0), new DateTime(2026, 12, 1), new DateTime(2026, 12, 31), true);
        int l2 = AddLich(m2, dvC157, 2, new TimeSpan(16, 30, 0), new TimeSpan(17, 30, 0), new DateTime(2026, 12, 1), new DateTime(2026, 12, 31), true);
        AddLich(m3, dvC158, 4, new TimeSpan(20, 0, 0), new TimeSpan(21, 0, 0), new DateTime(2026, 12, 3), new DateTime(2026, 12, 31), true);
        int l4 = AddLich(m7, dvC159, 5, new TimeSpan(16, 30, 0), new TimeSpan(17, 30, 0), new DateTime(2026, 12, 4), new DateTime(2026, 12, 25), true);
        AddLich(m4, dvC160, 6, new TimeSpan(8, 0, 0), new TimeSpan(10, 0, 0), new DateTime(2026, 12, 6), new DateTime(2026, 12, 27), true);
        AddLich(m5, dvCCLC, 3, new TimeSpan(20, 0, 0), new TimeSpan(21, 0, 0), new DateTime(2026, 12, 2), new DateTime(2026, 12, 30), true);

        int AddKh(string so, string ten, string nd, int dvLap, int nguoiLap, DateTime bd, DateTime kt, DateTime nhap)
        {
            var k = new KeHoach
            {
                MaKeHoach = _nextKeHoachId++,
                SoKeHoach = so,
                TenKeHoach = ten,
                NoiDung = nd,
                MaDonViLap = dvLap,
                MaNguoiLap = nguoiLap,
                BatDau = bd,
                KetThuc = kt,
                NhapLuc = nhap
            };
            KeHoachs.Add(k);
            return k.MaKeHoach;
        }

        int kh1 = AddKh("KH-12/001", "Kế hoạch công tác tháng 12/2026",
            "Triển khai toàn diện nhiệm vụ quản lý, học tập, rèn luyện tháng 12/2026 của Tiểu đoàn 1.",
            dvD1, tkKH, new DateTime(2026, 12, 1, 7, 0, 0), new DateTime(2026, 12, 31, 17, 30, 0), new DateTime(2026, 12, 1, 8, 0, 0));
        int kh2 = AddKh("KH-12/002", "Kế hoạch sinh hoạt tuần 1 (30/11 - 06/12/2026)",
            "Tổ chức sinh hoạt rút kinh nghiệm tuần đầu tháng 12 và phổ biến lịch công tác tuần tới.",
            dvD1, tkKH, new DateTime(2026, 11, 30, 19, 0, 0), new DateTime(2026, 12, 6, 21, 0, 0), new DateTime(2026, 12, 1, 8, 30, 0));
        int kh3 = AddKh("KH-12/003", "Kế hoạch vệ sinh doanh trại tháng 12/2026",
            "Phân công các đại đội tổng dọn vệ sinh doanh trại, cảnh quan môi trường.",
            dvD1, tkKH, new DateTime(2026, 12, 1, 7, 0, 0), new DateTime(2026, 12, 31, 17, 0, 0), new DateTime(2026, 12, 3, 9, 0, 0));
        AddKh("KH-12/004", "Kế hoạch kiểm tra nội vụ tháng 12/2026",
            "Kiểm tra trật tự nội vụ vệ sinh tại các phòng ở và giảng đường.",
            dvC158, tkC158, new DateTime(2026, 12, 1, 7, 0, 0), new DateTime(2026, 12, 31, 21, 0, 0), new DateTime(2026, 12, 3, 14, 0, 0));
        int kh5 = AddKh("KH-12/005", "Kế hoạch huấn luyện điều lệnh tuần 2",
            "Huấn luyện điều lệnh đội ngũ cho các lớp chuyên ngành thuộc Đại đội 157.",
            dvC157, tkC157, new DateTime(2026, 12, 7, 14, 0, 0), new DateTime(2026, 12, 13, 17, 0, 0), new DateTime(2026, 12, 5, 10, 0, 0));
        int kh6 = AddKh("KH-12/006", "Kế hoạch trực ban, trực nhật tháng 12/2026",
            "Bố trí lịch trực ban nội vụ Tiểu đoàn và trực nhật các Đại đội.",
            dvD1, tkKH, new DateTime(2026, 12, 1, 6, 0, 0), new DateTime(2026, 12, 31, 22, 0, 0), new DateTime(2026, 12, 5, 15, 0, 0));
        int kh7 = AddKh("KH-12/007", "Kế hoạch công tác thi đua, khen thưởng",
            "Bình xét thi đua, khen thưởng tổng kết cuối học kỳ I năm học 2026-2027.",
            dvD1, tkKH, new DateTime(2026, 12, 10, 8, 0, 0), new DateTime(2026, 12, 31, 17, 0, 0), new DateTime(2026, 12, 8, 9, 0, 0));

        int AddCv(string so, int? maKh, int dvQl, string ten, string nd, string loai,
            int? maLich, DateTime? ngayLich, string cheDo, DateTime bd, DateTime kt, DateTime? phatSinh,
            int nguoiNhap, DateTime nhapLuc)
        {
            var c = new CongViec
            {
                MaCongViec = _nextCongViecId++,
                SoCongViec = so,
                MaKeHoach = maKh,
                MaDonViQuanLy = dvQl,
                TenCongViec = ten,
                NoiDung = nd,
                Loai = loai,
                MaLich = maLich,
                NgayLich = ngayLich,
                CheDoDanhGia = cheDo,
                BatDau = bd,
                KetThuc = kt,
                PhatSinhLuc = phatSinh,
                MaNguoiNhap = nguoiNhap,
                NhapLuc = nhapLuc
            };
            CongViecs.Add(c);
            return c.MaCongViec;
        }

        int cv1 = AddCv("CV-12/001", kh2, dvD1, "Sinh hoạt tuần",
            "Sinh hoạt giao ban đánh giá kết quả thực hiện nhiệm vụ tuần 1 tháng 12.",
            "KEHOACH", null, null, "CHATLUONG",
            new DateTime(2026, 11, 30, 19, 0, 0), new DateTime(2026, 12, 6, 20, 30, 0), null,
            tkKH, new DateTime(2026, 12, 1, 8, 30, 0));
        int cv2 = AddCv("CV-12/002", null, dvC157, "Vệ sinh doanh trại (01/12/2026)",
            "Tổng dọn vệ sinh khu vực ở, khuôn viên, hành lang, nhà ăn.",
            "THUONGXUYEN", l2, new DateTime(2026, 12, 1), "XACNHAN",
            new DateTime(2026, 12, 1, 16, 30, 0), new DateTime(2026, 12, 1, 17, 30, 0), null,
            tkD1, new DateTime(2026, 12, 1, 9, 0, 0));
        AddCv("CV-12/003", kh3, dvC158, "Kiểm tra nội vụ",
            "Kiểm tra nền nếp chính quy, sắp xếp nội vụ tại khu nhà ở Đại đội 158.",
            "KEHOACH", null, null, "CHATLUONG",
            new DateTime(2026, 12, 5, 8, 0, 0), new DateTime(2026, 12, 5, 11, 30, 0), null,
            tkD1, new DateTime(2026, 12, 3, 9, 15, 0));
        AddCv("CV-12/004", null, dvC159, "Vệ sinh khu vực (04/12/2026)",
            "Vệ sinh khu vực giảng đường, sân bãi và khu sinh hoạt chung.",
            "THUONGXUYEN", l4, new DateTime(2026, 12, 4), "XACNHAN",
            new DateTime(2026, 12, 4, 16, 30, 0), new DateTime(2026, 12, 4, 17, 30, 0), null,
            tkD1, new DateTime(2026, 12, 4, 8, 0, 0));
        int cv5 = AddCv("CV-12/005", kh6, dvC160, "Trực ban, trực nhật tháng 12",
            "Duy trì nghiêm chế độ trực ban, trực nhật bảo đảm an toàn đơn vị.",
            "KEHOACH", null, null, "XACNHAN",
            new DateTime(2026, 12, 6, 7, 0, 0), new DateTime(2026, 12, 6, 21, 0, 0), null,
            tkKH, new DateTime(2026, 12, 5, 15, 20, 0));
        int cv6 = AddCv("CV-12/006", kh1, dvCCLC, "Kiểm tra quản trị trang bị",
            "Kiểm tra, rà soát sổ sách, quân trang, trang bị học tập Đại đội Chất lượng cao.",
            "KEHOACH", null, null, "CHATLUONG",
            new DateTime(2026, 12, 4, 14, 0, 0), new DateTime(2026, 12, 4, 17, 0, 0), null,
            tkKH, new DateTime(2026, 12, 1, 10, 0, 0));
        AddCv("CV-12/007", kh7, dvD1, "Sinh hoạt chính trị, tư tưởng",
            "Tổ chức sinh hoạt chính trị, tổng kết phong trào thi đua quyết thắng.",
            "KEHOACH", null, null, "CHATLUONG",
            new DateTime(2026, 12, 12, 19, 0, 0), new DateTime(2026, 12, 12, 21, 0, 0), null,
            tkD1, new DateTime(2026, 12, 8, 9, 30, 0));
        int cv8 = AddCv("CV-12/008", null, dvD1, "Bảo đảm phục vụ đoàn kiểm tra Học viện",
            "Nhiệm vụ đột xuất đón và phục vụ đoàn công tác Học viện kiểm tra Tiểu đoàn.",
            "DOTXUAT", null, null, "CHATLUONG",
            new DateTime(2026, 12, 11, 8, 0, 0), new DateTime(2026, 12, 11, 11, 30, 0),
            new DateTime(2026, 12, 9, 15, 0, 0), tkD1, new DateTime(2026, 12, 9, 15, 5, 0));
        AddCv("CV-12/009", kh5, dvC157, "Luyện tập điều lệnh đội ngũ từng người",
            "Tổ chức luyện tập điều lệnh đội ngũ theo phân đội.",
            "KEHOACH", null, null, "CHATLUONG",
            new DateTime(2026, 12, 8, 14, 0, 0), new DateTime(2026, 12, 10, 17, 0, 0), null,
            tkC157, new DateTime(2026, 12, 5, 10, 30, 0));
        AddCv("CV-12/010", null, dvC160, "Khắc phục sự cố đường truyền phòng máy",
            "Phối hợp kiểm tra, khôi phục đường truyền mạng học tập tại giảng đường.",
            "DOTXUAT", null, null, "XACNHAN",
            new DateTime(2026, 12, 10, 13, 30, 0), new DateTime(2026, 12, 10, 17, 0, 0),
            new DateTime(2026, 12, 10, 7, 15, 0), tkD1, new DateTime(2026, 12, 10, 7, 20, 0));

        long AddHoSo(int? kh, int? cv, int nguoiTrinh, int dvNhanDau, DateTime trinhLuc)
        {
            var hs = new HoSoDeXuat
            {
                MaHoSo = _nextHoSoId++,
                MaKeHoach = kh,
                MaCongViec = cv,
                MaNguoiTrinh = nguoiTrinh,
                MaDonViNhanDau = dvNhanDau,
                TrinhLuc = trinhLuc
            };
            HoSoDeXuats.Add(hs);
            return hs.MaHoSo;
        }

        void AddBuoc(long hs, int buoc, int nguoi, int dvXuLy, string hd, int? dvNhan, DateTime td, string yk)
        {
            LichSuDuyets.Add(new LichSuDuyet
            {
                MaHoSo = hs,
                SoBuoc = buoc,
                MaNguoiXuLy = nguoi,
                MaDonViXuLy = dvXuLy,
                HanhDong = hd,
                MaDonViNhan = dvNhan,
                ThoiDiem = td,
                YKien = yk
            });
        }

        long hs1 = AddHoSo(kh1, null, tkKH, dvD1, new DateTime(2026, 12, 1, 8, 15, 0));
        AddBuoc(hs1, 1, tkD1, dvD1, "TIEPNHAN", null, new DateTime(2026, 12, 1, 8, 30, 0), "Tiếp nhận kế hoạch công tác tháng 12/2026.");
        AddBuoc(hs1, 2, tkD1, dvD1, "DUYET", null, new DateTime(2026, 12, 1, 9, 0, 0), "Phê duyệt triển khai thực hiện trong toàn Tiểu đoàn.");

        long hs2 = AddHoSo(kh2, null, tkKH, dvD1, new DateTime(2026, 12, 1, 8, 45, 0));
        AddBuoc(hs2, 1, tkD1, dvD1, "TIEPNHAN", null, new DateTime(2026, 12, 1, 8, 50, 0), "Tiếp nhận hồ sơ.");
        AddBuoc(hs2, 2, tkD1, dvD1, "DUYET", null, new DateTime(2026, 12, 1, 9, 10, 0), "Đồng ý tổ chức sinh hoạt tuần.");

        long hs3 = AddHoSo(kh3, null, tkD1, dvD1, new DateTime(2026, 12, 3, 9, 30, 0));
        AddBuoc(hs3, 1, tkD1, dvD1, "TIEPNHAN", null, new DateTime(2026, 12, 3, 10, 0, 0), "Đang rà soát chỉ tiêu phân công các đại đội.");

        long hs4 = AddHoSo(kh6, null, tkKH, dvD1, new DateTime(2026, 12, 5, 15, 30, 0));
        AddBuoc(hs4, 1, tkD1, dvD1, "DUYET", null, new DateTime(2026, 12, 5, 16, 0, 0), "Phê duyệt lịch trực ban, trực nhật.");

        AddHoSo(kh7, null, tkD1, dvD1, new DateTime(2026, 12, 8, 10, 0, 0));

        long hs6 = AddHoSo(null, cv8, tkD1, dvD1, new DateTime(2026, 12, 9, 15, 15, 0));
        AddBuoc(hs6, 1, tkD1, dvD1, "TIEPNHAN", null, new DateTime(2026, 12, 9, 15, 20, 0), "Tiếp nhận nhiệm vụ đột xuất.");
        AddBuoc(hs6, 2, tkD1, dvD1, "DUYET", null, new DateTime(2026, 12, 9, 15, 30, 0), "Phê duyệt triển khai khẩn.");

        PhanCongDonVis.AddRange(
        [
            new PhanCongDonVi { MaCongViec = cv1, MaDonVi = dvD1, VaiTro = "CHUTRI", MaDonViGiao = dvD1, NoiDungPhanViec = "Chủ trì tổ chức sinh hoạt tuần chung toàn Tiểu đoàn.", MaNguoiPhuTrach = 1, GiaoLuc = new DateTime(2026, 12, 1, 9, 15, 0) },
            new PhanCongDonVi { MaCongViec = cv1, MaDonVi = dvC160, VaiTro = "PHOIHOP", MaDonViGiao = dvD1, NoiDungPhanViec = "Chuẩn bị hội trường, âm thanh và báo cáo sĩ số đại đội.", MaNguoiPhuTrach = 6, GiaoLuc = new DateTime(2026, 12, 1, 9, 20, 0) },
            new PhanCongDonVi { MaCongViec = cv2, MaDonVi = dvC157, VaiTro = "CHUTRI", MaDonViGiao = dvC157, NoiDungPhanViec = "Tổ chức tổng dọn vệ sinh khu nhà ở và sân Đại đội 157.", MaNguoiPhuTrach = 3, GiaoLuc = new DateTime(2026, 12, 1, 9, 10, 0) },
            new PhanCongDonVi { MaCongViec = cv6, MaDonVi = dvCCLC, VaiTro = "CHUTRI", MaDonViGiao = dvD1, NoiDungPhanViec = "Chủ trì kiểm kê quân trang, trang bị học tập tại Đại đội Chất lượng cao.", MaNguoiPhuTrach = 7, GiaoLuc = new DateTime(2026, 12, 1, 10, 30, 0) },
            new PhanCongDonVi { MaCongViec = cv5, MaDonVi = dvC160, VaiTro = "CHUTRI", MaDonViGiao = dvD1, NoiDungPhanViec = "Tổ chức trực ban nội vụ theo ca trực quy định.", MaNguoiPhuTrach = 6, GiaoLuc = new DateTime(2026, 12, 5, 16, 15, 0) },
            new PhanCongDonVi { MaCongViec = cv8, MaDonVi = dvC160, VaiTro = "CHUTRI", MaDonViGiao = dvD1, NoiDungPhanViec = "Chuẩn bị phòng họp, tài liệu và lực lượng đón đoàn kiểm tra.", MaNguoiPhuTrach = 6, GiaoLuc = new DateTime(2026, 12, 9, 15, 45, 0) },
            new PhanCongDonVi { MaCongViec = cv8, MaDonVi = dvC159, VaiTro = "PHOIHOP", MaDonViGiao = dvC160, NoiDungPhanViec = "Bảo đảm vệ sinh cảnh quan tuyến đường trục chính.", MaNguoiPhuTrach = 5, GiaoLuc = new DateTime(2026, 12, 9, 16, 0, 0) }
        ]);

        int FindQnId(string soHieu) => QuanNhans.FirstOrDefault(q => q.SoHieu == soHieu)?.MaQuanNhan ?? 1;
        int qnHV001 = FindQnId("HV-001");
        int qnHV002 = FindQnId("HV-002");
        int qnHV253 = FindQnId("HV-253");
        int qnHV254 = FindQnId("HV-254");
        int qnHV255 = FindQnId("HV-255");
        int qnHV271 = FindQnId("HV-271");

        int AddVn(int maCv, int maDv, int? cha, string ten, string nd, DateTime bd, DateTime kt, int nguoi)
        {
            var v = new ViecNho
            {
                MaViecNho = _nextViecNhoId++,
                MaCongViec = maCv,
                MaDonVi = maDv,
                MaViecNhoCha = cha,
                TenViecNho = ten,
                NoiDung = nd,
                BatDau = bd,
                KetThuc = kt,
                MaNguoiTao = nguoi,
                TaoLuc = new DateTime(2026, 12, 9, 16, 15, 0)
            };
            ViecNhos.Add(v);
            return v.MaViecNho;
        }

        int vn1 = AddVn(cv8, dvC160, null, "Chuẩn bị hội trường và trình chiếu",
            "Kiểm tra máy chiếu, âm thanh, sắp xếp bàn ghế phòng họp Tiểu đoàn.",
            new DateTime(2026, 12, 11, 8, 0, 0), new DateTime(2026, 12, 11, 9, 30, 0), tkD1);
        int vn2 = AddVn(cv8, dvC160, vn1, "Kiểm tra hệ thống âm thanh, micro",
            "Thử mic không dây và chuẩn bị slide báo cáo Tiểu đoàn.",
            new DateTime(2026, 12, 11, 8, 0, 0), new DateTime(2026, 12, 11, 8, 45, 0), tkD1);
        int vn3 = AddVn(cv2, dvC157, null, "Tổng vệ sinh hành lang tầng 2",
            "Quét dọn, lau chùi hành lang, cầu thang và khu vực sinh hoạt chung.",
            new DateTime(2026, 12, 1, 16, 30, 0), new DateTime(2026, 12, 1, 17, 30, 0), tkC157);

        PhanCongCaNhans.AddRange(
        [
            new PhanCongCaNhan { MaViecNho = vn1, MaQuanNhan = qnHV253, GiaoLuc = new DateTime(2026, 12, 9, 16, 20, 0) },
            new PhanCongCaNhan { MaViecNho = vn2, MaQuanNhan = qnHV254, GiaoLuc = new DateTime(2026, 12, 9, 16, 25, 0) },
            new PhanCongCaNhan { MaViecNho = vn3, MaQuanNhan = qnHV001, GiaoLuc = new DateTime(2026, 12, 1, 14, 0, 0) },
            new PhanCongCaNhan { MaViecNho = vn3, MaQuanNhan = qnHV002, GiaoLuc = new DateTime(2026, 12, 1, 14, 0, 0) }
        ]);

        LichBans.AddRange(
        [
            new LichBan { MaLichBan = _nextLichBanId++, MaQuanNhan = qnHV255, BatDau = new DateTime(2026, 12, 11, 8, 0, 0), KetThuc = new DateTime(2026, 12, 11, 10, 0, 0), LoaiBan = "CUNG", LyDo = "Thi kết thúc học phần Xác suất thống kê tại giảng đường H1.", MaNguoiNhap = tkD1, NhapLuc = new DateTime(2026, 12, 8, 10, 0, 0) },
            new LichBan { MaLichBan = _nextLichBanId++, MaQuanNhan = qnHV271, BatDau = new DateTime(2026, 12, 11, 8, 30, 0), KetThuc = new DateTime(2026, 12, 11, 10, 30, 0), LoaiBan = "MEM", LyDo = "Tham gia tập huấn đội văn nghệ xung kích.", MaNguoiNhap = tkD1, NhapLuc = new DateTime(2026, 12, 9, 11, 0, 0) }
        ]);

        long bc1 = _nextBaoCaoTTId++;
        BaoCaoTapThes.Add(new BaoCaoTapThe { MaBaoCao = bc1, MaCongViec = cv1, MaDonVi = dvD1, LanBaoCao = 1, ThucTeLuc = new DateTime(2026, 12, 6, 20, 30, 0), KetQua = "HOAN_THANH", NoiDung = "Đã tổ chức sinh hoạt tuần nghiêm túc, đúng thành phần, quán triệt đầy đủ nhiệm vụ tuần mới.", MaNguoiNhap = tkD1, NhapLuc = new DateTime(2026, 12, 6, 21, 0, 0) });

        long bc2 = _nextBaoCaoTTId++;
        BaoCaoTapThes.Add(new BaoCaoTapThe { MaBaoCao = bc2, MaCongViec = cv2, MaDonVi = dvC157, LanBaoCao = 1, ThucTeLuc = new DateTime(2026, 12, 1, 17, 30, 0), KetQua = "HOAN_THANH", NoiDung = "Toàn Đại đội hoàn thành tổng dọn vệ sinh doanh trại sạch sẽ, gọn gàng.", MaNguoiNhap = tkC157, NhapLuc = new DateTime(2026, 12, 1, 17, 45, 0) });

        ThamGiaThucTes.AddRange(
        [
            new ThamGiaThucTe { MaBaoCao = bc1, MaQuanNhan = qnHV253, TrangThai = "COMAT" },
            new ThamGiaThucTe { MaBaoCao = bc1, MaQuanNhan = qnHV254, TrangThai = "COMAT" },
            new ThamGiaThucTe { MaBaoCao = bc1, MaQuanNhan = qnHV255, TrangThai = "VANG", LyDo = "Trực gác vọng gác C2 theo ca." }
        ]);

        NhanXetCaNhans.Add(new NhanXetCaNhan { MaNhanXet = _nextNhanXetCNId++, MaBaoCao = bc1, MaQuanNhan = qnHV253, Loai = "TICHCUC", NoiDung = "Chuẩn bị nội dung báo cáo chu đáo, phát biểu xây dựng tốt.", MaNguoiNhanXet = tkD1, NhanXetLuc = new DateTime(2026, 12, 6, 21, 15, 0) });
        DanhGiaTapThes.Add(new DanhGiaTapThe { MaDanhGia = _nextDanhGiaTTId++, MaBaoCao = bc1, MaDonViDanhGia = dvD1, LanDanhGia = 1, HoanThanh = true, MaMuc = 1, NhanXet = "Tổ chức chặt chẽ, bảo đảm chất lượng sinh hoạt.", MaNguoiDanhGia = tkD1, DanhGiaLuc = new DateTime(2026, 12, 7, 8, 30, 0) });

        long bccn1 = _nextBaoCaoCNId++;
        BaoCaoCaNhans.Add(new BaoCaoCaNhan { MaBaoCaoCaNhan = bccn1, MaViecNho = vn3, MaQuanNhan = qnHV001, LanBaoCao = 1, KetQua = "HOAN_THANH", NoiDung = "Đã hoàn thành vệ sinh sạch sẽ hành lang tầng 2.", ThucTeLuc = new DateTime(2026, 12, 1, 17, 25, 0), MaNguoiNhap = tkC157, NhapLuc = new DateTime(2026, 12, 1, 17, 35, 0) });
        DanhGiaCaNhans.Add(new DanhGiaCaNhan { MaDanhGiaCaNhan = _nextDanhGiaCNId++, MaBaoCaoCaNhan = bccn1, MaDonViDanhGia = dvC157, LanDanhGia = 1, HoanThanh = true, NhanXet = "Hoàn thành đúng thời gian quy định.", MaNguoiDanhGia = tkC157, DanhGiaLuc = new DateTime(2026, 12, 1, 18, 0, 0) });

        LichSuSaoLuus.AddRange(
        [
            new LichSuSaoLuu { MaLan = _nextSaoLuuId++, MaTaiKhoan = tkD1, Loai = "FULL", BatDau = new DateTime(2026, 12, 1, 23, 0, 0), KetThuc = new DateTime(2026, 12, 1, 23, 12, 0), ThanhCong = true, ViTriTep = "D:/Backup/QLKeHoachCongTac_20261201_FULL.bak", MaKiemTra = "SHA256:8B9E41D2C5F0" },
            new LichSuSaoLuu { MaLan = _nextSaoLuuId++, MaTaiKhoan = tkD1, Loai = "DIFF", BatDau = new DateTime(2026, 12, 8, 23, 0, 0), KetThuc = new DateTime(2026, 12, 8, 23, 3, 0), ThanhCong = true, ViTriTep = "D:/Backup/QLKeHoachCongTac_20261208_DIFF.bak", MaKiemTra = "SHA256:4A71F0E3B118" }
        ]);

        NhatKys.AddRange(
        [
            new NhatKyThaoTac { MaNhatKy = _nextNhatKyId++, MaTaiKhoan = tkD1, ThoiDiem = new DateTime(2026, 12, 1, 9, 0, 0), LoaiThaoTac = "DUYET", DoiTuong = "HO_SO", MaDoiTuong = hs1.ToString(), ChiTiet = "Phê duyệt Kế hoạch công tác tháng 12/2026" },
            new NhatKyThaoTac { MaNhatKy = _nextNhatKyId++, MaTaiKhoan = tkD1, ThoiDiem = new DateTime(2026, 12, 9, 15, 30, 0), LoaiThaoTac = "DUYET", DoiTuong = "HO_SO", MaDoiTuong = hs6.ToString(), ChiTiet = "Phê duyệt công việc đột xuất đón đoàn kiểm tra Học viện" }
        ]);

        // 31 tai khoan dai dien Lop (LOPCN)
        foreach (var dvLop in DonVis.Where(d => d.CapDonVi == "LOPCN" && d.HoatDong).ToList())
        {
            string uLop = "lop." + dvLop.KyHieu.ToLowerInvariant();
            if (!TaiKhoans.Any(t => t.TenDangNhap.Equals(uLop, StringComparison.OrdinalIgnoreCase)))
            {
                var qt = QuaTrinhDonVis.FirstOrDefault(q => q.MaDonVi == dvLop.MaDonVi && q.DenLuc == null && !TaiKhoans.Any(t => t.MaQuanNhan == q.MaQuanNhan));
                if (qt != null)
                    TaiKhoans.Add(new TaiKhoan { MaTaiKhoan = _nextTaiKhoanId++, MaQuanNhan = qt.MaQuanNhan, TenDangNhap = uLop, MatKhauBam = "123456", Khoa = false });
            }
        }

        // Du lieu mau dexuat.DeXuatKienNghi
        void SeedDX(string user, string nd, DateTime luc, string? xlUser = null, string? hd = null, DateTime? xlLuc = null, string? yk = null)
        {
            var tk = TaiKhoans.FirstOrDefault(t => t.TenDangNhap == user);
            if (tk == null) return;
            int dvId = DonViHienTaiCuaQuanNhan(tk.MaQuanNhan);
            var dv = FindDonVi(dvId);
            if (dv?.MaDonViCha == null) return;
            var dx = new DeXuatKienNghi
            {
                MaDeXuat = _nextDeXuatId++,
                MaDonViDeXuat = dv.MaDonVi,
                MaNguoiDeXuat = tk.MaTaiKhoan,
                MaDonViNhan = dv.MaDonViCha.Value,
                NoiDungDeXuat = nd,
                ThoiDiemDeXuat = luc,
                TrangThai = "MOI"
            };
            if (!string.IsNullOrEmpty(xlUser) && !string.IsNullOrEmpty(hd))
            {
                var tkXL = TaiKhoans.FirstOrDefault(t => t.TenDangNhap == xlUser);
                int dvXL = tkXL != null ? DonViHienTaiCuaQuanNhan(tkXL.MaQuanNhan) : 0;
                if (tkXL != null && dvXL > 0)
                {
                    dx.TrangThai = hd;
                    dx.MaNguoiXuLy = tkXL.MaTaiKhoan;
                    dx.ThoiDiemXuLy = xlLuc ?? luc;
                    dx.YKienXuLy = yk ?? string.Empty;
                    LichSuXuLyDeXuats.Add(new LichSuXuLyDeXuat
                    {
                        MaLichSu = _nextLichSuDeXuatId++,
                        MaDeXuat = dx.MaDeXuat,
                        SoBuoc = 1,
                        MaDonViXuLy = dvXL,
                        MaNguoiXuLy = tkXL.MaTaiKhoan,
                        HanhDong = hd,
                        ThoiDiem = xlLuc ?? luc,
                        YKien = yk ?? string.Empty
                    });
                }
            }
            DeXuatKienNghis.Add(dx);
        }

        SeedDX("lop.c157-ktpm", "Đề xuất cấp thêm thiết bị thực hành mô phỏng mạng cho lớp c157-KTPM.", new DateTime(2026, 12, 9, 8, 15, 0));
        SeedDX("lop.c158-cntt", "Đề xuất bố trí thêm 02 giờ tự học buổi tối tại phòng máy tính phục vụ ôn thi kết thúc học phần Cơ sở dữ liệu.", new DateTime(2026, 12, 9, 9, 0, 0));
        SeedDX("lop.c158-cntt", "Kiến nghị bổ sung thêm bảng trắng và bút viết bảng cho phòng sinh hoạt chung của lớp c158-CNTT.", new DateTime(2026, 12, 9, 10, 15, 0), "daidoi158", "DUYET", new DateTime(2026, 12, 9, 14, 30, 0), "Nhất trí đề xuất, Đại đội 158 sẽ cấp phát trong tuần này.");
        SeedDX("lop.c159-cntt1", "Kiến nghị sửa chữa quạt trần và bóng đèn tại phòng học tự quản của lớp c159-CNTT1.", new DateTime(2026, 12, 9, 15, 0, 0));
        SeedDX("lop.c160-cntt1", "Đề xuất tổ chức buổi trao đổi kinh nghiệm ôn thi giữa các học viên lớp c160-CNTT1.", new DateTime(2026, 12, 10, 7, 45, 0));
        SeedDX("lop.c160-cntt2", "Đề xuất mượn phòng máy tính ngoài giờ để nhóm lớp c160-CNTT2 hoàn thiện đồ án môn Cơ sở dữ liệu.", new DateTime(2026, 12, 10, 8, 30, 0));
        SeedDX("daidoi158", "Đề nghị phê duyệt kế hoạch tổ chức giao lưu bóng chuyền giữa Đại đội 158 và Đại đội 159 vào chiều thứ Bảy.", new DateTime(2026, 12, 10, 9, 10, 0));
        SeedDX("daidoi159", "Đề xuất thay thế hệ thống đèn chiếu sáng hành lang tầng 2 khu nhà ở Đại đội 159.", new DateTime(2026, 12, 10, 9, 40, 0), "tieudoan1", "DUYET", new DateTime(2026, 12, 10, 10, 20, 0), "Đồng ý phương án, giao ban hậu cần Tiểu đoàn 1 triển khai ngay.");
    }

    // =========================================================================
    // Session & Lookups
    // =========================================================================
    public TaiKhoan? CurrentTaiKhoan => FindTaiKhoan(CurrentTaiKhoanId);
    public QuanNhan? CurrentQuanNhan => CurrentTaiKhoan is { } tk ? FindQuanNhan(tk.MaQuanNhan) : null;
    public int CurrentDonViId => CurrentQuanNhan is { } qn ? DonViHienTaiCuaQuanNhan(qn.MaQuanNhan) : 0;
    public bool IsTopCommander
    {
        get
        {
            var tk = CurrentTaiKhoan;
            var qn = CurrentQuanNhan;
            var dv = FindDonVi(CurrentDonViId);
            if (tk == null || qn == null || dv == null || dv.MaDonViCha.HasValue) return false;
            var cv = FindChucVu(qn.MaChucVu);
            return tk.TenDangNhap.Equals("tieudoan1", StringComparison.OrdinalIgnoreCase)
                || string.Equals(cv?.TenChucVu, "Tiểu đoàn trưởng", StringComparison.OrdinalIgnoreCase);
        }
    }

    public string CurrentDisplayName()
    {
        var dv = FindDonVi(CurrentDonViId);
        if (dv != null) return dv.TenDonVi;
        return CurrentQuanNhan?.HoTen ?? "Tiểu đoàn 1";
    }

    public DonVi? FindDonVi(int id) => DonVis.FirstOrDefault(d => d.MaDonVi == id);
    public DonVi? FindDonViByKyHieu(string kyHieu) => DonVis.FirstOrDefault(d => d.KyHieu.Equals(kyHieu, StringComparison.OrdinalIgnoreCase));
    public QuanNhan? FindQuanNhan(int id) => QuanNhans.FirstOrDefault(q => q.MaQuanNhan == id);
    public TaiKhoan? FindTaiKhoan(int id) => TaiKhoans.FirstOrDefault(t => t.MaTaiKhoan == id);
    public CapBac? FindCapBac(int id) => CapBacs.FirstOrDefault(c => c.MaCapBac == id);
    public ChucVu? FindChucVu(int id) => ChucVus.FirstOrDefault(c => c.MaChucVu == id);
    public MucDanhGia? FindMucDanhGia(int id) => MucDanhGias.FirstOrDefault(m => m.MaMuc == id);
    public KeHoach? FindKeHoach(int id) => KeHoachs.FirstOrDefault(k => k.MaKeHoach == id);
    public MauCongViec? FindMauCongViec(int id) => MauCongViecs.FirstOrDefault(m => m.MaMau == id);
    public LichDinhKy? FindLichDinhKy(int id) => LichDinhKys.FirstOrDefault(l => l.MaLich == id);
    public CongViec? FindCongViec(int id) => CongViecs.FirstOrDefault(c => c.MaCongViec == id);
    public ViecNho? FindViecNho(int id) => ViecNhos.FirstOrDefault(v => v.MaViecNho == id);
    public HoSoDeXuat? FindHoSoById(long id) => HoSoDeXuats.FirstOrDefault(h => h.MaHoSo == id);
    public HoSoDeXuat? FindHoSoForKeHoach(int id) => HoSoDeXuats.FirstOrDefault(h => h.MaKeHoach == id);
    public HoSoDeXuat? FindHoSoForCongViec(int id) => HoSoDeXuats.FirstOrDefault(h => h.MaCongViec == id);
    public BaoCaoTapThe? FindBaoCaoTapThe(long id) => BaoCaoTapThes.FirstOrDefault(b => b.MaBaoCao == id);
    public BaoCaoCaNhan? FindBaoCaoCaNhan(long id) => BaoCaoCaNhans.FirstOrDefault(b => b.MaBaoCaoCaNhan == id);

    public HoSoDeXuat? FindEffectiveHoSoForCongViec(int maCongViec)
    {
        var direct = FindHoSoForCongViec(maCongViec);
        if (direct != null) return direct;
        var cv = FindCongViec(maCongViec);
        return cv?.MaKeHoach is int khId ? FindHoSoForKeHoach(khId) : null;
    }

    public int DonViHienTaiCuaQuanNhan(int maQuanNhan)
    {
        return QuaTrinhDonVis.FirstOrDefault(q => q.MaQuanNhan == maQuanNhan && q.DenLuc == null)?.MaDonVi ?? 0;
    }

    public string TenDonViDayDu(int maDonVi)
    {
        var dv = FindDonVi(maDonVi);
        if (dv == null) return string.Empty;
        return dv.CapDonVi == "TIEUDOAN" ? $"{dv.TenDonVi} ({dv.KyHieu})" : dv.TenDonVi;
    }

    public string TenNguoiDungTaiKhoan(int maTaiKhoan)
    {
        var tk = FindTaiKhoan(maTaiKhoan);
        if (tk == null) return string.Empty;
        var qn = FindQuanNhan(tk.MaQuanNhan);
        if (qn == null) return tk.TenDangNhap;
        var cv = FindChucVu(qn.MaChucVu);
        return cv != null ? $"{qn.HoTen} ({cv.TenChucVu})" : qn.HoTen;
    }

    // =========================================================================
    // Hierarchy & Permission Queries
    // =========================================================================
    public List<int> LayToTienDonVi(int maDonVi)
    {
        var res = new List<int>();
        int? cur = maDonVi;
        for (int depth = 0; depth < 32 && cur is > 0; depth++)
        {
            if (res.Contains(cur.Value)) break;
            res.Add(cur.Value);
            cur = FindDonVi(cur.Value)?.MaDonViCha;
        }
        return res;
    }

    public List<int> LayConChauDonVi(int maDonVi, bool baoGomChinhNo = true)
    {
        var res = new List<int>();
        if (baoGomChinhNo && FindDonVi(maDonVi) != null) res.Add(maDonVi);
        var queue = new Queue<int>();
        queue.Enqueue(maDonVi);
        while (queue.Count > 0)
        {
            int parentId = queue.Dequeue();
            foreach (var dv in DonVis)
            {
                if (dv.MaDonViCha == parentId && !res.Contains(dv.MaDonVi))
                {
                    res.Add(dv.MaDonVi);
                    queue.Enqueue(dv.MaDonVi);
                }
            }
        }
        return res;
    }

    public int DemQuanSoDonVi(int maDonVi, bool baoGomCapDuoi = true)
    {
        var scope = baoGomCapDuoi ? LayConChauDonVi(maDonVi, true) : [maDonVi];
        return QuaTrinhDonVis.Count(qt => qt.DenLuc == null && scope.Contains(qt.MaDonVi) && (FindQuanNhan(qt.MaQuanNhan)?.HoatDong ?? false));
    }

    public bool CoQuyen(int maTaiKhoan, string maChucNang, int maDonViTarget)
    {
        var tk = FindTaiKhoan(maTaiKhoan);
        if (tk == null || tk.Khoa) return false;
        var qn = FindQuanNhan(tk.MaQuanNhan);
        if (qn == null || !qn.HoatDong) return false;

        var ancestors = LayToTienDonVi(maDonViTarget);
        for (int i = 0; i < ancestors.Count; i++)
        {
            int dvId = ancestors[i];
            bool isSelf = i == 0;
            foreach (var cq in CapQuyens)
            {
                if (cq.MaTaiKhoan == maTaiKhoan && cq.MaChucNang == maChucNang && cq.MaDonViPhamVi == dvId)
                {
                    if (isSelf || cq.BaoGomCapDuoi) return true;
                }
            }
        }
        return false;
    }

    // =========================================================================
    // Status & Conflict Helpers
    // =========================================================================
    public TrangThaiHoSo TrangThaiHoSoCuaHoSo(long maHoSo)
    {
        var st = new TrangThaiHoSo { MaHoSo = maHoSo };
        var hs = FindHoSoById(maHoSo);
        if (hs == null)
        {
            st.TenTrangThaiHienThi = "Chưa trình";
            return st;
        }

        int lastBuoc = 0;
        int lastWaitUnit = hs.MaDonViNhanDau;
        LichSuDuyet? lastEntry = null;
        foreach (var ls in LichSuDuyets)
        {
            if (ls.MaHoSo == maHoSo)
            {
                if (ls.HanhDong == "CHUYEN" && ls.MaDonViNhan is int nextDv) lastWaitUnit = nextDv;
                if (ls.SoBuoc > lastBuoc)
                {
                    lastBuoc = ls.SoBuoc;
                    lastEntry = ls;
                }
            }
        }

        if (lastEntry == null)
        {
            st.HanhDongCuoi = "MOI";
            st.MaDonViDangCho = hs.MaDonViNhanDau;
            st.ThoiDiem = hs.TrinhLuc;
            st.TenTrangThaiHienThi = "Đang trình";
            return st;
        }

        st.HanhDongCuoi = lastEntry.HanhDong;
        st.MaDonViXuLy = lastEntry.MaDonViXuLy;
        st.MaDonViNhan = lastEntry.MaDonViNhan;
        st.ThoiDiem = lastEntry.ThoiDiem;

        if (lastEntry.HanhDong == "DUYET")
        {
            st.MaDonViDangCho = 0;
            st.TenTrangThaiHienThi = "Đã phê duyệt";
        }
        else if (lastEntry.HanhDong == "TUCHOI")
        {
            st.MaDonViDangCho = 0;
            st.TenTrangThaiHienThi = "Từ chối";
        }
        else
        {
            st.MaDonViDangCho = lastWaitUnit;
            st.TenTrangThaiHienThi = "Đang trình";
        }
        return st;
    }

    public TrangThaiHoSo TrangThaiHoSoCuaKeHoach(int maKeHoach)
    {
        var hs = FindHoSoForKeHoach(maKeHoach);
        return hs == null ? new TrangThaiHoSo { TenTrangThaiHienThi = "Chưa trình" } : TrangThaiHoSoCuaHoSo(hs.MaHoSo);
    }

    public TrangThaiHoSo TrangThaiHoSoCuaCongViec(int maCongViec)
    {
        var hs = FindEffectiveHoSoForCongViec(maCongViec);
        return hs == null ? new TrangThaiHoSo { TenTrangThaiHienThi = "Chưa trình" } : TrangThaiHoSoCuaHoSo(hs.MaHoSo);
    }

    public bool IsKeHoachFrozen(int maKeHoach) => FindHoSoForKeHoach(maKeHoach) != null;
    public bool IsCongViecFrozen(int maCongViec) => FindEffectiveHoSoForCongViec(maCongViec) != null;

    public bool IsCongViecDuocPhanCong(int maCongViec)
    {
        var cv = FindCongViec(maCongViec);
        if (cv == null) return false;
        if (cv.Loai == "THUONGXUYEN")
        {
            return cv.MaLich is int lid && (FindLichDinhKy(lid)?.HoatDong ?? false);
        }
        return TrangThaiHoSoCuaCongViec(maCongViec).HanhDongCuoi == "DUYET";
    }

    public List<CongViec> CongViecsCuaKeHoach(int maKeHoach) => CongViecs.Where(c => c.MaKeHoach == maKeHoach).ToList();
    public List<PhanCongDonVi> PhanCongCuaCongViec(int maCongViec) => PhanCongDonVis.Where(p => p.MaCongViec == maCongViec).ToList();
    public List<ViecNho> ViecNhoCuaCongViec(int maCongViec) => ViecNhos.Where(v => v.MaCongViec == maCongViec).ToList();
    public List<PhanCongCaNhan> CaNhanCuaViecNho(int maViecNho) => PhanCongCaNhans.Where(p => p.MaViecNho == maViecNho).ToList();
    public List<LichSuDuyet> LichSuCuaHoSo(long maHoSo) => LichSuDuyets.Where(l => l.MaHoSo == maHoSo).OrderBy(l => l.SoBuoc).ToList();
    public List<BaoCaoTapThe> BaoCaoCuaCongViec(int maCongViec, int maDonVi = 0) => BaoCaoTapThes.Where(b => b.MaCongViec == maCongViec && (maDonVi == 0 || b.MaDonVi == maDonVi)).ToList();

    public BaoCaoTapThe? BaoCaoTapTheMoiNhat(int maCongViec, int maDonVi) =>
        BaoCaoTapThes.Where(b => b.MaCongViec == maCongViec && b.MaDonVi == maDonVi).OrderByDescending(b => b.LanBaoCao).FirstOrDefault();

    public DanhGiaTapThe? DanhGiaTapTheMoiNhat(long maBaoCao) =>
        DanhGiaTapThes.Where(d => d.MaBaoCao == maBaoCao).OrderByDescending(d => d.LanDanhGia).FirstOrDefault();

    public BaoCaoCaNhan? BaoCaoCaNhanMoiNhat(int maViecNho, int maQuanNhan) =>
        BaoCaoCaNhans.Where(b => b.MaViecNho == maViecNho && b.MaQuanNhan == maQuanNhan).OrderByDescending(b => b.LanBaoCao).FirstOrDefault();

    public DanhGiaCaNhan? DanhGiaCaNhanMoiNhat(long maBaoCaoCaNhan) =>
        DanhGiaCaNhans.Where(d => d.MaBaoCaoCaNhan == maBaoCaoCaNhan).OrderByDescending(d => d.LanDanhGia).FirstOrDefault();

    public XungDotResult KiemTraXungDot(int maQuanNhan, DateTime tu, DateTime den, int excludeViecNhoId = 0)
    {
        if (tu >= den) return new XungDotResult { MucDo = "KHONG_GHI_NHAN" };

        foreach (var lb in LichBans)
        {
            if (lb.MaQuanNhan == maQuanNhan && lb.LoaiBan == "CUNG" && lb.BatDau < den && tu < lb.KetThuc)
            {
                return new XungDotResult
                {
                    MucDo = "CUNG",
                    ChiTiet = $"Lịch bận CỨNG: {lb.LyDo} ({lb.BatDau:dd/MM HH:mm} - {lb.KetThuc:dd/MM HH:mm})"
                };
            }
        }
        foreach (var lb in LichBans)
        {
            if (lb.MaQuanNhan == maQuanNhan && lb.LoaiBan == "MEM" && lb.BatDau < den && tu < lb.KetThuc)
            {
                return new XungDotResult
                {
                    MucDo = "MEM",
                    ChiTiet = $"Lịch bận MỀM: {lb.LyDo} ({lb.BatDau:dd/MM HH:mm} - {lb.KetThuc:dd/MM HH:mm})"
                };
            }
        }
        foreach (var p in PhanCongCaNhans)
        {
            if (p.MaQuanNhan == maQuanNhan && p.MaViecNho != excludeViecNhoId)
            {
                var vn = FindViecNho(p.MaViecNho);
                if (vn != null && vn.BatDau < den && tu < vn.KetThuc)
                {
                    return new XungDotResult
                    {
                        MucDo = "MEM",
                        ChiTiet = $"Trùng việc nhỏ \"{vn.TenViecNho}\" ({vn.BatDau:dd/MM HH:mm} - {vn.KetThuc:dd/MM HH:mm})"
                    };
                }
            }
        }
        return new XungDotResult { MucDo = "KHONG_GHI_NHAN" };
    }

    // =========================================================================
    // Auth & System Mutations
    // =========================================================================
    public OpResult DangNhap(string tenDangNhap, string matKhau)
    {
        if (IsSqlConnected) return SqlDangNhap(tenDangNhap, matKhau);
        string user = tenDangNhap.Trim();
        var tk = TaiKhoans.FirstOrDefault(t => t.TenDangNhap.Equals(user, StringComparison.OrdinalIgnoreCase));
        if (tk == null) return OpResult.Fail("Không tìm thấy tài khoản.");
        if (tk.Khoa) return OpResult.Fail("Tài khoản đã bị khóa.");
        if (tk.MatKhauBam != matKhau) return OpResult.Fail("Mật khẩu không chính xác.");
        var qn = FindQuanNhan(tk.MaQuanNhan);
        if (qn == null || !qn.HoatDong) return OpResult.Fail("Quân nhân gắn với tài khoản đã ngừng hoạt động.");

        CurrentTaiKhoanId = tk.MaTaiKhoan;
        AppendLog("DANG_NHAP", "TAI_KHOAN", tk.MaTaiKhoan.ToString(), tk.TenDangNhap);
        SessionChanged?.Invoke();
        DataChanged?.Invoke();
        return OpResult.Success("Đăng nhập thành công.");
    }

    public OpResult DoiMatKhau(string matKhauCu, string matKhauMoi)
    {
        if (IsSqlConnected) return SqlDoiMatKhau(matKhauCu, matKhauMoi);
        if (matKhauMoi.Trim().Length < 4) return OpResult.Fail("Mật khẩu mới phải có ít nhất 4 ký tự.");
        var tk = CurrentTaiKhoan;
        if (tk == null) return OpResult.Fail("Tài khoản không hợp lệ.");
        if (tk.MatKhauBam != matKhauCu) return OpResult.Fail("Mật khẩu hiện tại không đúng.");
        tk.MatKhauBam = matKhauMoi;
        AppendLog("DOI_MAT_KHAU", "TAI_KHOAN", tk.MaTaiKhoan.ToString(), tk.TenDangNhap);
        DataChanged?.Invoke();
        return OpResult.Success("Đã cập nhật mật khẩu thành công.");
    }

    // =========================================================================
    // Group 1 Mutations: KeHoach, CongViec, MauCongViec, LichDinhKy
    // =========================================================================
    public string NextSoKeHoach() => $"KH-12/{_nextKeHoachId:D3}";
    public string NextSoCongViec() => $"CV-12/{_nextCongViecId:D3}";

    public OpResult ThemKeHoach(KeHoach kh, (int MaCongViecGoc, int MaDonViNhan)? trienKhaiTu = null)
    {
        if (IsSqlConnected) return SqlThemKeHoach(kh, trienKhaiTu);
        if (string.IsNullOrWhiteSpace(kh.SoKeHoach) || string.IsNullOrWhiteSpace(kh.TenKeHoach))
            return OpResult.Fail("Số kế hoạch và tên kế hoạch không được để trống.");
        if (kh.BatDau >= kh.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        if (KeHoachs.Any(k => k.SoKeHoach.Equals(kh.SoKeHoach.Trim(), StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Số kế hoạch đã tồn tại.");
        if (trienKhaiTu.HasValue && trienKhaiTu.Value.MaDonViNhan != kh.MaDonViLap)
            return OpResult.Fail("Đơn vị lập kế hoạch triển khai phải trùng với đơn vị nhận phân công.");

        var item = new KeHoach
        {
            MaKeHoach = _nextKeHoachId++,
            SoKeHoach = kh.SoKeHoach.Trim(),
            TenKeHoach = kh.TenKeHoach.Trim(),
            NoiDung = kh.NoiDung,
            MaDonViLap = kh.MaDonViLap,
            MaNguoiLap = CurrentTaiKhoanId,
            BatDau = kh.BatDau,
            KetThuc = kh.KetThuc,
            NhapLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        };
        KeHoachs.Add(item);
        if (trienKhaiTu.HasValue)
        {
            TrienKhais.Add(new TrienKhai { MaKeHoach = item.MaKeHoach, MaCongViecGoc = trienKhaiTu.Value.MaCongViecGoc, MaDonViNhan = trienKhaiTu.Value.MaDonViNhan });
        }
        if (IsTopCommander)
        {
            var now = SystemDate.Date + DateTime.Now.TimeOfDay;
            long hsId = _nextHoSoId++;
            int dvDuyet = CurrentDonViId > 0 ? CurrentDonViId : item.MaDonViLap;
            HoSoDeXuats.Add(new HoSoDeXuat
            {
                MaHoSo = hsId,
                MaKeHoach = item.MaKeHoach,
                MaNguoiTrinh = CurrentTaiKhoanId,
                MaDonViNhanDau = dvDuyet,
                TrinhLuc = now
            });
            LichSuDuyets.Add(new LichSuDuyet
            {
                MaHoSo = hsId,
                SoBuoc = 1,
                MaNguoiXuLy = CurrentTaiKhoanId,
                MaDonViXuLy = dvDuyet,
                HanhDong = "DUYET",
                ThoiDiem = now,
                YKien = "Tiểu đoàn trưởng ban hành trực tiếp."
            });
            AppendLog("BAN_HANH_KE_HOACH", "KE_HOACH", item.MaKeHoach.ToString(), item.SoKeHoach);
            DataChanged?.Invoke();
            return OpResult.Success("Đã lập và ban hành trực tiếp kế hoạch (Đã phê duyệt).", item.MaKeHoach);
        }
        AppendLog("THEM_KE_HOACH", "KE_HOACH", item.MaKeHoach.ToString(), item.SoKeHoach);
        DataChanged?.Invoke();
        return OpResult.Success("Đã lập kế hoạch thành công.", item.MaKeHoach);
    }

    public OpResult SuaKeHoach(KeHoach kh)
    {
        if (IsSqlConnected) return SqlSuaKeHoach(kh);
        if (IsKeHoachFrozen(kh.MaKeHoach))
            return OpResult.Fail("Kế hoạch đã trình hồ sơ, không được phép sửa hoặc xóa.");
        if (string.IsNullOrWhiteSpace(kh.SoKeHoach) || string.IsNullOrWhiteSpace(kh.TenKeHoach))
            return OpResult.Fail("Số kế hoạch và tên kế hoạch không được để trống.");
        if (kh.BatDau >= kh.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        if (KeHoachs.Any(k => k.MaKeHoach != kh.MaKeHoach && k.SoKeHoach.Equals(kh.SoKeHoach.Trim(), StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Số kế hoạch đã tồn tại.");

        var cur = FindKeHoach(kh.MaKeHoach);
        if (cur == null) return OpResult.Fail("Không tìm thấy kế hoạch.");
        cur.SoKeHoach = kh.SoKeHoach.Trim();
        cur.TenKeHoach = kh.TenKeHoach.Trim();
        cur.NoiDung = kh.NoiDung;
        cur.MaDonViLap = kh.MaDonViLap;
        cur.BatDau = kh.BatDau;
        cur.KetThuc = kh.KetThuc;
        AppendLog("SUA_KE_HOACH", "KE_HOACH", cur.MaKeHoach.ToString(), cur.SoKeHoach);
        DataChanged?.Invoke();
        return OpResult.Success("Đã cập nhật kế hoạch.");
    }

    public OpResult XoaKeHoach(int maKeHoach)
    {
        if (IsSqlConnected) return SqlXoaKeHoach(maKeHoach);
        if (IsKeHoachFrozen(maKeHoach))
            return OpResult.Fail("Kế hoạch đã trình hồ sơ, không được phép sửa hoặc xóa.");
        if (CongViecsCuaKeHoach(maKeHoach).Count > 0)
            return OpResult.Fail("Kế hoạch đang chứa công việc con. Vui lòng xóa công việc trước.");

        var cur = FindKeHoach(maKeHoach);
        if (cur == null) return OpResult.Fail("Không tìm thấy kế hoạch.");
        KeHoachs.Remove(cur);
        TrienKhais.RemoveAll(t => t.MaKeHoach == maKeHoach);
        AppendLog("XOA_KE_HOACH", "KE_HOACH", maKeHoach.ToString(), cur.SoKeHoach);
        DataChanged?.Invoke();
        return OpResult.Success("Đã xóa kế hoạch.");
    }

    public OpResult ThemCongViec(CongViec cv)
    {
        if (IsSqlConnected) return SqlThemCongViec(cv);
        if (string.IsNullOrWhiteSpace(cv.SoCongViec) || string.IsNullOrWhiteSpace(cv.TenCongViec))
            return OpResult.Fail("Số công việc và tên công việc không được để trống.");
        if (cv.BatDau >= cv.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        if (cv.CheDoDanhGia is not ("XACNHAN" or "CHATLUONG"))
            return OpResult.Fail("Chế độ đánh giá không hợp lệ.");
        if (CongViecs.Any(c => c.SoCongViec.Equals(cv.SoCongViec.Trim(), StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Số công việc đã tồn tại.");

        var item = new CongViec
        {
            SoCongViec = cv.SoCongViec.Trim(),
            TenCongViec = cv.TenCongViec.Trim(),
            NoiDung = cv.NoiDung,
            MaDonViQuanLy = cv.MaDonViQuanLy,
            Loai = cv.Loai,
            CheDoDanhGia = cv.CheDoDanhGia,
            BatDau = cv.BatDau,
            KetThuc = cv.KetThuc
        };

        if (item.Loai == "KEHOACH")
        {
            if (cv.MaKeHoach is not int khId || FindKeHoach(khId) == null)
                return OpResult.Fail("Công việc theo kế hoạch phải chọn kế hoạch hợp lệ.");
            if (IsKeHoachFrozen(khId) && !IsTopCommander)
                return OpResult.Fail("Không được thêm công việc vào kế hoạch đã trình hồ sơ.");
            item.MaKeHoach = khId;
        }
        else if (item.Loai == "DOTXUAT")
        {
            item.PhatSinhLuc = cv.PhatSinhLuc ?? (SystemDate.Date + DateTime.Now.TimeOfDay);
        }
        else if (item.Loai == "THUONGXUYEN")
        {
            if (!cv.MaLich.HasValue || !cv.NgayLich.HasValue)
                return OpResult.Fail("Công việc thường xuyên phải gắn với lịch định kỳ và ngày lịch.");
            item.MaLich = cv.MaLich;
            item.NgayLich = cv.NgayLich;
        }
        else
        {
            return OpResult.Fail("Loại công việc không hợp lệ.");
        }

        item.MaCongViec = _nextCongViecId++;
        item.MaNguoiNhap = CurrentTaiKhoanId;
        item.NhapLuc = SystemDate.Date + DateTime.Now.TimeOfDay;
        CongViecs.Add(item);
        if (item.Loai == "DOTXUAT" && IsTopCommander)
        {
            var now = item.NhapLuc;
            long hsId = _nextHoSoId++;
            int dvDuyet = CurrentDonViId > 0 ? CurrentDonViId : item.MaDonViQuanLy;
            HoSoDeXuats.Add(new HoSoDeXuat
            {
                MaHoSo = hsId,
                MaCongViec = item.MaCongViec,
                MaNguoiTrinh = CurrentTaiKhoanId,
                MaDonViNhanDau = dvDuyet,
                TrinhLuc = now
            });
            LichSuDuyets.Add(new LichSuDuyet
            {
                MaHoSo = hsId,
                SoBuoc = 1,
                MaNguoiXuLy = CurrentTaiKhoanId,
                MaDonViXuLy = dvDuyet,
                HanhDong = "DUYET",
                ThoiDiem = now,
                YKien = "Tiểu đoàn trưởng ban hành trực tiếp."
            });
        }
        AppendLog("THEM_CONG_VIEC", "CONG_VIEC", item.MaCongViec.ToString(), item.SoCongViec);
        DataChanged?.Invoke();
        return OpResult.Success("Đã thêm công việc mới.", item.MaCongViec);
    }

    public OpResult SuaCongViec(CongViec cv)
    {
        if (IsSqlConnected) return SqlSuaCongViec(cv);
        if (IsCongViecFrozen(cv.MaCongViec))
            return OpResult.Fail("Công việc thuộc nội dung đã trình hồ sơ, không được sửa/xóa.");
        if (string.IsNullOrWhiteSpace(cv.SoCongViec) || string.IsNullOrWhiteSpace(cv.TenCongViec))
            return OpResult.Fail("Số công việc và tên công việc không được để trống.");
        if (cv.BatDau >= cv.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        if (cv.Loai == "KEHOACH" && (cv.MaKeHoach is not int khId || IsKeHoachFrozen(khId)))
            return OpResult.Fail("Kế hoạch được chọn không hợp lệ hoặc đã trình hồ sơ.");
        if (CongViecs.Any(c => c.MaCongViec != cv.MaCongViec && c.SoCongViec.Equals(cv.SoCongViec.Trim(), StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Số công việc đã tồn tại.");

        var cur = FindCongViec(cv.MaCongViec);
        if (cur == null) return OpResult.Fail("Không tìm thấy công việc.");
        cur.SoCongViec = cv.SoCongViec.Trim();
        cur.TenCongViec = cv.TenCongViec.Trim();
        cur.NoiDung = cv.NoiDung;
        cur.MaDonViQuanLy = cv.MaDonViQuanLy;
        cur.CheDoDanhGia = cv.CheDoDanhGia;
        cur.BatDau = cv.BatDau;
        cur.KetThuc = cv.KetThuc;
        if (cur.Loai == "KEHOACH") cur.MaKeHoach = cv.MaKeHoach;
        AppendLog("SUA_CONG_VIEC", "CONG_VIEC", cur.MaCongViec.ToString(), cur.SoCongViec);
        DataChanged?.Invoke();
        return OpResult.Success("Đã cập nhật công việc.");
    }

    public OpResult XoaCongViec(int maCongViec)
    {
        if (IsSqlConnected) return SqlXoaCongViec(maCongViec);
        if (IsCongViecFrozen(maCongViec))
            return OpResult.Fail("Công việc thuộc nội dung đã trình hồ sơ, không được sửa/xóa.");
        if (PhanCongCuaCongViec(maCongViec).Count > 0)
            return OpResult.Fail("Công việc đã có phân công đơn vị, không thể xóa.");
        var cur = FindCongViec(maCongViec);
        if (cur == null) return OpResult.Fail("Không tìm thấy công việc.");
        CongViecs.Remove(cur);
        AppendLog("XOA_CONG_VIEC", "CONG_VIEC", maCongViec.ToString(), cur.SoCongViec);
        DataChanged?.Invoke();
        return OpResult.Success("Đã xóa công việc.");
    }

    public OpResult ThemMauCongViec(MauCongViec mau)
    {
        if (IsSqlConnected) return SqlThemMauCongViec(mau);
        if (string.IsNullOrWhiteSpace(mau.TenMau) || string.IsNullOrWhiteSpace(mau.NoiDungMau))
            return OpResult.Fail("Tên mẫu và nội dung mẫu không được để trống.");
        if (mau.CheDoDanhGia is not ("XACNHAN" or "CHATLUONG"))
            return OpResult.Fail("Mỗi mẫu công việc chỉ thuộc một chế độ đánh giá (Xác nhận hoặc Chất lượng).");
        var item = new MauCongViec
        {
            MaMau = _nextMauId++,
            TenMau = mau.TenMau.Trim(),
            NoiDungMau = mau.NoiDungMau.Trim(),
            CheDoDanhGia = mau.CheDoDanhGia
        };
        MauCongViecs.Add(item);
        AppendLog("THEM_MAU", "MAU_CONG_VIEC", item.MaMau.ToString(), item.TenMau);
        DataChanged?.Invoke();
        return OpResult.Success("Đã thêm mẫu công việc mới.", item.MaMau);
    }

    public OpResult SuaMauCongViec(MauCongViec mau)
    {
        if (IsSqlConnected) return SqlSuaMauCongViec(mau);
        if (string.IsNullOrWhiteSpace(mau.TenMau) || string.IsNullOrWhiteSpace(mau.NoiDungMau))
            return OpResult.Fail("Tên mẫu và nội dung mẫu không được để trống.");
        if (mau.CheDoDanhGia is not ("XACNHAN" or "CHATLUONG"))
            return OpResult.Fail("Chế độ đánh giá phải là Xác nhận hoặc Chất lượng.");
        var cur = FindMauCongViec(mau.MaMau);
        if (cur == null) return OpResult.Fail("Không tìm thấy mẫu công việc.");
        cur.TenMau = mau.TenMau.Trim();
        cur.NoiDungMau = mau.NoiDungMau.Trim();
        cur.CheDoDanhGia = mau.CheDoDanhGia;
        AppendLog("SUA_MAU", "MAU_CONG_VIEC", cur.MaMau.ToString(), cur.TenMau);
        DataChanged?.Invoke();
        return OpResult.Success("Đã cập nhật mẫu công việc.");
    }

    public OpResult XoaMauCongViec(int maMau)
    {
        if (IsSqlConnected) return SqlXoaMauCongViec(maMau);
        if (LichDinhKys.Any(l => l.MaMau == maMau))
            return OpResult.Fail("Mẫu công việc đang được sử dụng trong Lịch định kỳ, không thể xóa.");
        var cur = FindMauCongViec(maMau);
        if (cur == null) return OpResult.Fail("Không tìm thấy mẫu công việc.");
        MauCongViecs.Remove(cur);
        AppendLog("XOA_MAU", "MAU_CONG_VIEC", maMau.ToString(), cur.TenMau);
        DataChanged?.Invoke();
        return OpResult.Success("Đã xóa mẫu công việc.");
    }

    public OpResult ThemLichDinhKy(LichDinhKy lich)
    {
        if (IsSqlConnected) return SqlThemLichDinhKy(lich);
        if (FindMauCongViec(lich.MaMau) == null || FindDonVi(lich.MaDonVi) == null)
            return OpResult.Fail("Mẫu công việc hoặc đơn vị không hợp lệ.");
        if (lich.ThuTrongTuan < 1 || lich.ThuTrongTuan > 7)
            return OpResult.Fail("Thứ trong tuần phải từ Thứ Hai (1) đến Chủ Nhật (7).");
        if (lich.GioBatDau >= lich.GioKetThuc)
            return OpResult.Fail("Giờ bắt đầu phải nhỏ hơn giờ kết thúc.");
        if (lich.DenNgay.HasValue && lich.TuNgay.Date > lich.DenNgay.Value.Date)
            return OpResult.Fail("Từ ngày không được lớn hơn Đến ngày.");
        if (LichDinhKys.Any(ex => ex.MaMau == lich.MaMau && ex.MaDonVi == lich.MaDonVi && ex.ThuTrongTuan == lich.ThuTrongTuan && ex.GioBatDau == lich.GioBatDau && ex.TuNgay.Date == lich.TuNgay.Date))
            return OpResult.Fail("Đã tồn tại lịch định kỳ trùng mẫu, đơn vị, thứ, giờ và ngày bắt đầu.");

        var item = new LichDinhKy
        {
            MaLich = _nextLichId++,
            MaMau = lich.MaMau,
            MaDonVi = lich.MaDonVi,
            ThuTrongTuan = lich.ThuTrongTuan,
            GioBatDau = lich.GioBatDau,
            GioKetThuc = lich.GioKetThuc,
            TuNgay = lich.TuNgay.Date,
            DenNgay = lich.DenNgay?.Date,
            HoatDong = lich.HoatDong
        };
        LichDinhKys.Add(item);
        AppendLog("THEM_LICH", "LICH_DINH_KY", item.MaLich.ToString(), $"DV={item.MaDonVi} | Thu={item.ThuTrongTuan}");
        DataChanged?.Invoke();
        return OpResult.Success("Đã thêm lịch định kỳ.", item.MaLich);
    }

    public OpResult SuaLichDinhKy(LichDinhKy lich)
    {
        if (IsSqlConnected) return SqlSuaLichDinhKy(lich);
        if (lich.GioBatDau >= lich.GioKetThuc)
            return OpResult.Fail("Giờ bắt đầu phải nhỏ hơn giờ kết thúc.");
        if (lich.DenNgay.HasValue && lich.TuNgay.Date > lich.DenNgay.Value.Date)
            return OpResult.Fail("Từ ngày không được lớn hơn Đến ngày.");
        if (LichDinhKys.Any(ex => ex.MaLich != lich.MaLich && ex.MaMau == lich.MaMau && ex.MaDonVi == lich.MaDonVi && ex.ThuTrongTuan == lich.ThuTrongTuan && ex.GioBatDau == lich.GioBatDau && ex.TuNgay.Date == lich.TuNgay.Date))
            return OpResult.Fail("Trùng thông số lịch định kỳ hiện có.");

        var cur = FindLichDinhKy(lich.MaLich);
        if (cur == null) return OpResult.Fail("Không tìm thấy lịch định kỳ.");
        cur.MaMau = lich.MaMau;
        cur.MaDonVi = lich.MaDonVi;
        cur.ThuTrongTuan = lich.ThuTrongTuan;
        cur.GioBatDau = lich.GioBatDau;
        cur.GioKetThuc = lich.GioKetThuc;
        cur.TuNgay = lich.TuNgay.Date;
        cur.DenNgay = lich.DenNgay?.Date;
        cur.HoatDong = lich.HoatDong;
        AppendLog("SUA_LICH", "LICH_DINH_KY", cur.MaLich.ToString(), "Cập nhật lịch");
        DataChanged?.Invoke();
        return OpResult.Success("Đã cập nhật lịch định kỳ.");
    }

    public OpResult DaoTrangThaiLichDinhKy(int maLich)
    {
        if (IsSqlConnected) return SqlDaoTrangThaiLichDinhKy(maLich);
        var cur = FindLichDinhKy(maLich);
        if (cur == null) return OpResult.Fail("Không tìm thấy lịch định kỳ.");
        cur.HoatDong = !cur.HoatDong;
        AppendLog("TRANG_THAI_LICH", "LICH_DINH_KY", maLich.ToString(), cur.HoatDong ? "Đang hoạt động" : "Ngừng hoạt động");
        DataChanged?.Invoke();
        return OpResult.Success();
    }

    public OpResult SinhCongViecDinhKy(DateTime tuNgay, DateTime denNgay, int? maDonVi, bool tuDongGiaoDonVi, out int soViecTaoRaOut)
    {
        if (IsSqlConnected) return SqlSinhCongViecDinhKy(tuNgay, denNgay, maDonVi, tuDongGiaoDonVi, out soViecTaoRaOut);
        soViecTaoRaOut = 0;
        var tu = tuNgay.Date;
        var den = denNgay.Date;
        if (tu > den) return OpResult.Fail("Khoảng ngày sinh lịch định kỳ không hợp lệ (Từ ngày phải <= Đến ngày).");
        if ((den - tu).TotalDays > 366) return OpResult.Fail("Chỉ cho phép sinh lịch tối đa 366 ngày mỗi lần.");
        if (maDonVi is int dvReq && !CoQuyen(CurrentTaiKhoanId, "SINH_LICH_DINH_KY", dvReq))
            return OpResult.Fail("Tài khoản hiện tại không có quyền sinh lịch định kỳ cho đơn vị này.");

        int count = 0;
        for (var d = tu; d <= den; d = d.AddDays(1))
        {
            int thuIso = DomainFormatters.ToIsoDayOfWeek(d.DayOfWeek);
            foreach (var l in LichDinhKys)
            {
                if (!l.HoatDong) continue;
                if (maDonVi.HasValue && l.MaDonVi != maDonVi.Value) continue;
                if (!CoQuyen(CurrentTaiKhoanId, "SINH_LICH_DINH_KY", l.MaDonVi)) continue;

                var dv = FindDonVi(l.MaDonVi);
                var mau = FindMauCongViec(l.MaMau);
                if (dv == null || !dv.HoatDong || mau == null) continue;
                if (l.ThuTrongTuan != thuIso) continue;
                if (d < l.TuNgay.Date || (l.DenNgay.HasValue && d > l.DenNgay.Value.Date)) continue;
                if (CongViecs.Any(c => c.MaLich == l.MaLich && c.NgayLich?.Date == d)) continue;

                string baseSo = $"TX-{l.MaLich}-{d:yyyyMMdd}";
                string finalSo = baseSo;
                int suffix = 1;
                while (CongViecs.Any(e => e.SoCongViec == finalSo)) finalSo = $"{baseSo}-{++suffix}";

                var cv = new CongViec
                {
                    MaCongViec = _nextCongViecId++,
                    SoCongViec = finalSo,
                    MaKeHoach = null,
                    MaDonViQuanLy = l.MaDonVi,
                    TenCongViec = $"{mau.TenMau} ({d:dd/MM/yyyy})",
                    NoiDung = mau.NoiDungMau,
                    Loai = "THUONGXUYEN",
                    MaLich = l.MaLich,
                    NgayLich = d,
                    CheDoDanhGia = mau.CheDoDanhGia,
                    BatDau = d + l.GioBatDau,
                    KetThuc = d + l.GioKetThuc,
                    PhatSinhLuc = null,
                    MaNguoiNhap = CurrentTaiKhoanId,
                    NhapLuc = SystemDate.Date + DateTime.Now.TimeOfDay
                };
                CongViecs.Add(cv);

                if (tuDongGiaoDonVi)
                {
                    PhanCongDonVis.Add(new PhanCongDonVi
                    {
                        MaCongViec = cv.MaCongViec,
                        MaDonVi = l.MaDonVi,
                        VaiTro = "CHUTRI",
                        MaDonViGiao = l.MaDonVi,
                        NoiDungPhanViec = cv.NoiDung,
                        MaNguoiPhuTrach = null,
                        GiaoLuc = cv.NhapLuc
                    });
                }
                count++;
            }
        }

        soViecTaoRaOut = count;
        AppendLog("SINH_LICH", "LICH_DINH_KY", maDonVi?.ToString() ?? "TAT_CA", $"{tu:dd/MM/yyyy}..{den:dd/MM/yyyy} | Số việc tạo ra: {count}");
        if (count > 0) DataChanged?.Invoke();
        return OpResult.Success($"Đã sinh {count} công việc thường xuyên.");
    }

    // =========================================================================
    // Group 2 & 3 Mutations
    // =========================================================================
    public OpResult PhanCongDonVi(int maCongViec, int maDonVi, string vaiTro, string noiDungPhanViec, int? maNguoiPhuTrach, int? maDonViGiao = null)
    {
        if (IsSqlConnected) return SqlPhanCongDonVi(maCongViec, maDonVi, vaiTro, noiDungPhanViec, maNguoiPhuTrach, maDonViGiao);
        var cv = FindCongViec(maCongViec);
        if (cv == null) return OpResult.Fail("Công việc không tồn tại.");
        if (vaiTro is not ("CHUTRI" or "PHOIHOP")) return OpResult.Fail("Vai trò phân công đơn vị không hợp lệ.");
        if (string.IsNullOrWhiteSpace(noiDungPhanViec)) return OpResult.Fail("Bắt buộc phải nhập nội dung phân việc cho đơn vị nhận.");
        if (!IsCongViecDuocPhanCong(maCongViec)) return OpResult.Fail("Chỉ được phân công công việc đã được phê duyệt hoặc lịch thường xuyên đang hoạt động.");
        var dv = FindDonVi(maDonVi);
        if (dv == null || !dv.HoatDong) return OpResult.Fail("Đơn vị nhận phân công không tồn tại hoặc đã ngừng hoạt động.");
        if (PhanCongDonVis.Any(p => p.MaCongViec == maCongViec && p.MaDonVi == maDonVi))
            return OpResult.Fail("Đơn vị này đã được phân công trong công việc.");

        int maDvChuTri = PhanCongDonVis.FirstOrDefault(p => p.MaCongViec == maCongViec && p.VaiTro == "CHUTRI")?.MaDonVi ?? 0;
        if (vaiTro == "CHUTRI" && maDvChuTri > 0) return OpResult.Fail("Mỗi công việc chỉ được có đúng 1 đơn vị CHỦ TRÌ.");
        if (vaiTro == "PHOIHOP" && maDvChuTri == 0) return OpResult.Fail("Phải giao đúng 1 đơn vị CHỦ TRÌ trước khi giao các đơn vị PHỐI HỢP.");

        if (vaiTro == "CHUTRI")
        {
            if (!CoQuyen(CurrentTaiKhoanId, "PHAN_CONG", cv.MaDonViQuanLy))
                return OpResult.Fail("Không có quyền giao đơn vị CHỦ TRÌ cho công việc này.");
        }
        else
        {
            bool okQl = CoQuyen(CurrentTaiKhoanId, "PHAN_CONG", cv.MaDonViQuanLy);
            bool okCt = CoQuyen(CurrentTaiKhoanId, "PHAN_CONG", maDvChuTri);
            if (!okQl && !okCt)
                return OpResult.Fail("Chỉ đơn vị CHỦ TRÌ hoặc cấp quản lý mới được giao đơn vị PHỐI HỢP.");
        }

        int dvGiao = maDonViGiao ?? (vaiTro == "CHUTRI" ? cv.MaDonViQuanLy : maDvChuTri);
        PhanCongDonVis.Add(new PhanCongDonVi
        {
            MaCongViec = maCongViec,
            MaDonVi = maDonVi,
            VaiTro = vaiTro,
            MaDonViGiao = dvGiao,
            NoiDungPhanViec = noiDungPhanViec.Trim(),
            MaNguoiPhuTrach = maNguoiPhuTrach,
            GiaoLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        });
        AppendLog("PHAN_CONG_DV", "PHAN_CONG_DON_VI", $"{maCongViec}:{maDonVi}", $"{vaiTro} | Giao bởi {TenDonViDayDu(dvGiao)}");
        DataChanged?.Invoke();
        return OpResult.Success("Đã phân công đơn vị thành công.");
    }

    public OpResult SuaPhanCongDonVi(int maCongViec, int maDonVi, string noiDungPhanViec, int? maNguoiPhuTrach)
    {
        if (IsSqlConnected) return SqlSuaPhanCongDonVi(maCongViec, maDonVi, noiDungPhanViec, maNguoiPhuTrach);
        if (string.IsNullOrWhiteSpace(noiDungPhanViec)) return OpResult.Fail("Nội dung phân việc không được để trống.");
        var p = PhanCongDonVis.FirstOrDefault(x => x.MaCongViec == maCongViec && x.MaDonVi == maDonVi);
        if (p == null) return OpResult.Fail("Không tìm thấy bản ghi phân công đơn vị.");
        p.NoiDungPhanViec = noiDungPhanViec.Trim();
        p.MaNguoiPhuTrach = maNguoiPhuTrach;
        AppendLog("SUA_PHAN_CONG_DV", "PHAN_CONG_DON_VI", $"{maCongViec}:{maDonVi}", p.NoiDungPhanViec);
        DataChanged?.Invoke();
        return OpResult.Success("Đã cập nhật nội dung phân công.");
    }

    public OpResult XoaPhanCongDonVi(int maCongViec, int maDonVi)
    {
        if (IsSqlConnected) return SqlXoaPhanCongDonVi(maCongViec, maDonVi);
        if (ViecNhos.Any(v => v.MaCongViec == maCongViec && v.MaDonVi == maDonVi))
            return OpResult.Fail("Đơn vị đã chia việc nhỏ trong phân công này, không thể xóa.");
        if (BaoCaoTapThes.Any(b => b.MaCongViec == maCongViec && b.MaDonVi == maDonVi))
            return OpResult.Fail("Đơn vị đã nộp báo cáo tập thể cho công việc này, không thể xóa.");
        var p = PhanCongDonVis.FirstOrDefault(x => x.MaCongViec == maCongViec && x.MaDonVi == maDonVi);
        if (p == null) return OpResult.Fail("Không tìm thấy phân công đơn vị.");
        if (p.VaiTro == "CHUTRI" && PhanCongDonVis.Any(o => o.MaCongViec == maCongViec && o.MaDonVi != maDonVi))
            return OpResult.Fail("Không thể xóa đơn vị CHỦ TRÌ khi vẫn còn đơn vị PHỐI HỢP.");

        PhanCongDonVis.Remove(p);
        AppendLog("XOA_PHAN_CONG_DV", "PHAN_CONG_DON_VI", $"{maCongViec}:{maDonVi}", "Xóa phân công");
        DataChanged?.Invoke();
        return OpResult.Success("Đã xóa phân công đơn vị.");
    }

    public OpResult ChiaViecNho(ViecNho vn)
    {
        if (IsSqlConnected) return SqlChiaViecNho(vn);
        if (string.IsNullOrWhiteSpace(vn.TenViecNho) || string.IsNullOrWhiteSpace(vn.NoiDung))
            return OpResult.Fail("Tên việc nhỏ và nội dung không được để trống.");
        if (vn.BatDau >= vn.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        if (!PhanCongDonVis.Any(p => p.MaCongViec == vn.MaCongViec && p.MaDonVi == vn.MaDonVi))
            return OpResult.Fail("Đơn vị chưa được phân công công việc này để chia việc nhỏ.");
        if (!IsCongViecDuocPhanCong(vn.MaCongViec))
            return OpResult.Fail("Công việc gốc chưa được phê duyệt hoặc lịch không còn hiệu lực.");
        var cvGoc = FindCongViec(vn.MaCongViec);
        if (cvGoc != null && (vn.BatDau < cvGoc.BatDau || vn.KetThuc > cvGoc.KetThuc))
            return OpResult.Fail("Thời gian việc nhỏ phải nằm trong khung thời gian của công việc gốc.");
        if (vn.MaViecNhoCha is int chaId)
        {
            var cha = FindViecNho(chaId);
            if (cha == null || cha.MaCongViec != vn.MaCongViec || cha.MaDonVi != vn.MaDonVi)
                return OpResult.Fail("Việc nhỏ cha phải thuộc cùng phân công đơn vị.");
            if (vn.BatDau < cha.BatDau || vn.KetThuc > cha.KetThuc)
                return OpResult.Fail("Thời gian việc nhỏ con phải nằm trong khung thời gian của việc nhỏ cha.");
        }

        var item = new ViecNho
        {
            MaViecNho = _nextViecNhoId++,
            MaCongViec = vn.MaCongViec,
            MaDonVi = vn.MaDonVi,
            MaViecNhoCha = vn.MaViecNhoCha,
            TenViecNho = vn.TenViecNho.Trim(),
            NoiDung = vn.NoiDung.Trim(),
            BatDau = vn.BatDau,
            KetThuc = vn.KetThuc,
            MaNguoiTao = CurrentTaiKhoanId,
            TaoLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        };
        ViecNhos.Add(item);
        AppendLog("CHIA_VIEC_NHO", "VIEC_NHO", item.MaViecNho.ToString(), item.TenViecNho);
        DataChanged?.Invoke();
        return OpResult.Success("Đã chia việc nhỏ thành công.", item.MaViecNho);
    }

    public OpResult PhanCongCaNhan(int maViecNho, int maQuanNhan, bool choPhepXungDotMem = false)
    {
        if (IsSqlConnected) return SqlPhanCongCaNhan(maViecNho, maQuanNhan, choPhepXungDotMem);
        var vn = FindViecNho(maViecNho);
        if (vn == null) return OpResult.Fail("Việc nhỏ không tồn tại.");
        if (!IsCongViecDuocPhanCong(vn.MaCongViec))
            return OpResult.Fail("Chỉ được phân công việc nhỏ thuộc công việc đã duyệt hoặc lịch còn hiệu lực.");
        var qn = FindQuanNhan(maQuanNhan);
        if (qn == null || !qn.HoatDong)
            return OpResult.Fail("Quân nhân không tồn tại hoặc đã ngừng hoạt động.");
        if (PhanCongCaNhans.Any(p => p.MaViecNho == maViecNho && p.MaQuanNhan == maQuanNhan))
            return OpResult.Fail("Quân nhân đã được phân công việc nhỏ này.");

        var xd = KiemTraXungDot(maQuanNhan, vn.BatDau, vn.KetThuc, maViecNho);
        if (xd.MucDo == "CUNG")
            return OpResult.Fail($"KHÔNG THỂ PHÂN CÔNG: Quân nhân {qn.HoTen} ({qn.SoHieu}) đang có lịch bận CỨNG trùng khung giờ.\nChi tiết: {xd.ChiTiet}", false);
        if (xd.MucDo == "MEM" && !choPhepXungDotMem)
            return OpResult.Fail($"CẢNH BÁO XUNG ĐỘT MỀM: Quân nhân {qn.HoTen} ({qn.SoHieu}) đang bận trong khung giờ này.\nChi tiết: {xd.ChiTiet}\n\nBạn có muốn cho phép xung đột mềm và tiếp tục phân công?", true);

        PhanCongCaNhans.Add(new PhanCongCaNhan
        {
            MaViecNho = maViecNho,
            MaQuanNhan = maQuanNhan,
            GiaoLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        });
        AppendLog("PHAN_CONG_CN", "PHAN_CONG_CA_NHAN", $"{maViecNho}:{maQuanNhan}", xd.MucDo);
        DataChanged?.Invoke();
        return OpResult.Success("Đã phân công cá nhân thành công.");
    }

    public OpResult XoaPhanCongCaNhan(int maViecNho, int maQuanNhan)
    {
        if (IsSqlConnected) return SqlXoaPhanCongCaNhan(maViecNho, maQuanNhan);
        if (BaoCaoCaNhans.Any(b => b.MaViecNho == maViecNho && b.MaQuanNhan == maQuanNhan))
            return OpResult.Fail("Quân nhân đã nộp báo cáo cá nhân cho việc nhỏ này, không thể gỡ.");
        var p = PhanCongCaNhans.FirstOrDefault(x => x.MaViecNho == maViecNho && x.MaQuanNhan == maQuanNhan);
        if (p == null) return OpResult.Fail("Không tìm thấy phân công cá nhân.");
        PhanCongCaNhans.Remove(p);
        AppendLog("GO_PHAN_CONG_CN", "PHAN_CONG_CA_NHAN", $"{maViecNho}:{maQuanNhan}", "Gỡ phân công");
        DataChanged?.Invoke();
        return OpResult.Success("Đã gỡ phân công cá nhân.");
    }

    public OpResult ThemLichBan(LichBan lb)
    {
        if (IsSqlConnected) return SqlThemLichBan(lb);
        if (FindQuanNhan(lb.MaQuanNhan) == null) return OpResult.Fail("Quân nhân không tồn tại.");
        if (lb.BatDau >= lb.KetThuc) return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        if (lb.LoaiBan is not ("CUNG" or "MEM")) return OpResult.Fail("Loại bận chỉ được là CỨNG hoặc MỀM.");
        if (string.IsNullOrWhiteSpace(lb.LyDo)) return OpResult.Fail("Bắt buộc phải nhập lý do lịch bận.");

        var item = new LichBan
        {
            MaLichBan = _nextLichBanId++,
            MaQuanNhan = lb.MaQuanNhan,
            BatDau = lb.BatDau,
            KetThuc = lb.KetThuc,
            LoaiBan = lb.LoaiBan,
            LyDo = lb.LyDo.Trim(),
            MaNguoiNhap = CurrentTaiKhoanId,
            NhapLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        };
        LichBans.Add(item);
        AppendLog("THEM_LICH_BAN", "LICH_BAN", item.MaLichBan.ToString(), item.LoaiBan);
        DataChanged?.Invoke();
        return OpResult.Success("Đã ghi nhận lịch bận quân nhân.", item.MaLichBan);
    }

    public OpResult XoaLichBan(long maLichBan)
    {
        if (IsSqlConnected) return SqlXoaLichBan(maLichBan);
        var lb = LichBans.FirstOrDefault(x => x.MaLichBan == maLichBan);
        if (lb == null) return OpResult.Fail("Không tìm thấy lịch bận.");
        LichBans.Remove(lb);
        AppendLog("XOA_LICH_BAN", "LICH_BAN", maLichBan.ToString(), "Xóa lịch bận");
        DataChanged?.Invoke();
        return OpResult.Success("Đã xóa lịch bận.");
    }

    public OpResult TrinhHoSo(int? maKeHoach, int? maCongViec, int maDonViNhanDau)
    {
        if (IsSqlConnected) return SqlTrinhHoSo(maKeHoach, maCongViec, maDonViNhanDau);
        if (maKeHoach.HasValue == maCongViec.HasValue)
            return OpResult.Fail("Hồ sơ phải gắn đúng một kế hoạch hoặc một công việc đột xuất.");
        var dvNhan = FindDonVi(maDonViNhanDau);
        if (dvNhan == null || !dvNhan.HoatDong)
            return OpResult.Fail("Đơn vị nhận đầu không tồn tại hoặc đã ngừng hoạt động.");

        int dvNguon;
        if (maKeHoach is int khId)
        {
            var kh = FindKeHoach(khId);
            if (kh == null) return OpResult.Fail("Kế hoạch không tồn tại.");
            if (CongViecsCuaKeHoach(khId).Count == 0)
                return OpResult.Fail("Kế hoạch chưa có công việc nào để trình duyệt.");
            if (FindHoSoForKeHoach(khId) != null)
                return OpResult.Fail("Kế hoạch này đã được trình hồ sơ trước đó.");
            dvNguon = kh.MaDonViLap;
        }
        else
        {
            var cv = FindCongViec(maCongViec!.Value);
            if (cv == null) return OpResult.Fail("Công việc không tồn tại.");
            if (cv.Loai != "DOTXUAT")
                return OpResult.Fail("Chỉ công việc loại Đột xuất mới được trình hồ sơ độc lập.");
            if (FindHoSoForCongViec(cv.MaCongViec) != null)
                return OpResult.Fail("Công việc này đã được trình hồ sơ trước đó.");
            dvNguon = cv.MaDonViQuanLy;
        }

        if (!CoQuyen(CurrentTaiKhoanId, "TRINH_HO_SO", dvNguon))
            return OpResult.Fail("Tài khoản hiện tại không có quyền trình hồ sơ trong phạm vi đơn vị.");
        if (!LayToTienDonVi(dvNguon).Contains(maDonViNhanDau))
            return OpResult.Fail("Đơn vị nhận đầu phải là đơn vị lập hoặc cấp trên trực tiếp/gián tiếp.");

        var hs = new HoSoDeXuat
        {
            MaHoSo = _nextHoSoId++,
            MaKeHoach = maKeHoach,
            MaCongViec = maCongViec,
            MaNguoiTrinh = CurrentTaiKhoanId,
            MaDonViNhanDau = maDonViNhanDau,
            TrinhLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        };
        HoSoDeXuats.Add(hs);
        LichSuDuyets.Add(new LichSuDuyet
        {
            MaHoSo = hs.MaHoSo,
            SoBuoc = 1,
            MaNguoiXuLy = CurrentTaiKhoanId,
            MaDonViXuLy = dvNguon,
            HanhDong = "TRINH",
            MaDonViNhan = null,
            ThoiDiem = hs.TrinhLuc,
            YKien = "Đã trình hồ sơ phê duyệt."
        });
        AppendLog("TRINH_HO_SO", "HO_SO", hs.MaHoSo.ToString(), $"Đơn vị nhận đầu: {TenDonViDayDu(maDonViNhanDau)}");
        DataChanged?.Invoke();
        return OpResult.Success("Đã trình hồ sơ đề xuất phê duyệt.", hs.MaHoSo);
    }

    public OpResult XuLyHoSo(long maHoSo, int maDonViXuLy, string hanhDong, int? maDonViNhan, string yKien)
    {
        if (IsSqlConnected) return SqlXuLyHoSo(maHoSo, maDonViXuLy, hanhDong, maDonViNhan, yKien);
        var hs = FindHoSoById(maHoSo);
        if (hs == null) return OpResult.Fail("Hồ sơ không tồn tại.");
        if (hanhDong is not ("TIEPNHAN" or "CHUYEN" or "DUYET" or "TUCHOI"))
            return OpResult.Fail("Hành động xử lý hồ sơ không hợp lệ.");
        var dvXuLy = FindDonVi(maDonViXuLy);
        if (dvXuLy == null || !dvXuLy.HoatDong)
            return OpResult.Fail("Đơn vị xử lý không tồn tại hoặc đã ngừng hoạt động.");
        if (!CoQuyen(CurrentTaiKhoanId, "XU_LY_HO_SO", maDonViXuLy))
            return OpResult.Fail("Tài khoản không có quyền xử lý hồ sơ tại đơn vị này.");

        var st = TrangThaiHoSoCuaHoSo(maHoSo);
        int donViCho = st.MaDonViDangCho;
        if (st.HanhDongCuoi is "DUYET" or "TUCHOI")
        {
            if (hanhDong is not ("DUYET" or "TUCHOI"))
                return OpResult.Fail("Hồ sơ đã kết thúc; chỉ có thể sửa lại quyết định (Phê duyệt / Từ chối) tại đơn vị đã xử lý.");
            donViCho = st.MaDonViXuLy ?? maDonViXuLy;
        }
        if (hanhDong == "TIEPNHAN" && st.HanhDongCuoi == "TIEPNHAN")
            return OpResult.Fail("Hồ sơ đã được tiếp nhận ở bước hiện tại.");
        if (donViCho != maDonViXuLy)
            return OpResult.Fail($"Hồ sơ đang chờ đơn vị khác xử lý ({TenDonViDayDu(donViCho)}).");

        if (hanhDong == "CHUYEN")
        {
            if (!maDonViNhan.HasValue || maDonViNhan.Value == maDonViXuLy)
                return OpResult.Fail("Chuyển hồ sơ cần chọn đơn vị cấp trên nhận.");
            if (dvXuLy.MaDonViCha != maDonViNhan.Value)
                return OpResult.Fail("Hồ sơ chỉ được chuyển lên đơn vị cha trực tiếp đang hoạt động.");
            var dvCha = FindDonVi(maDonViNhan.Value);
            if (dvCha == null || !dvCha.HoatDong)
                return OpResult.Fail("Đơn vị cha trực tiếp đã ngừng hoạt động.");
        }
        else if (maDonViNhan.HasValue)
        {
            return OpResult.Fail("Chỉ hành động CHUYỂN mới có đơn vị nhận.");
        }

        int nextBuoc = LichSuCuaHoSo(maHoSo).Count + 1;
        LichSuDuyets.Add(new LichSuDuyet
        {
            MaHoSo = maHoSo,
            SoBuoc = nextBuoc,
            MaNguoiXuLy = CurrentTaiKhoanId,
            MaDonViXuLy = maDonViXuLy,
            HanhDong = hanhDong,
            MaDonViNhan = maDonViNhan,
            ThoiDiem = SystemDate.Date + DateTime.Now.TimeOfDay,
            YKien = yKien.Trim()
        });
        AppendLog(hanhDong, "HO_SO", maHoSo.ToString(), yKien.Trim());
        DataChanged?.Invoke();
        return OpResult.Success("Đã ghi nhận xử lý hồ sơ.");
    }

    // =========================================================================
    // Group 4 & 5 Mutations: Bao cao & Danh gia
    // =========================================================================
    public OpResult NopBaoCaoTapThe(int maCongViec, int maDonVi, DateTime thucTeLuc, string ketQua, string lyDo, string noiDung)
    {
        if (IsSqlConnected) return SqlNopBaoCaoTapThe(maCongViec, maDonVi, thucTeLuc, ketQua, lyDo, noiDung);
        if (ketQua is not ("DANG_LAM" or "HOAN_THANH" or "KHONG_HOAN_THANH"))
            return OpResult.Fail("Kết quả báo cáo không hợp lệ.");
        if (ketQua == "KHONG_HOAN_THANH" && string.IsNullOrWhiteSpace(lyDo))
            return OpResult.Fail("Báo cáo KHÔNG HOÀN THÀNH bắt buộc phải nhập lý do.");
        if (!IsCongViecDuocPhanCong(maCongViec))
            return OpResult.Fail("Công việc chưa được phê duyệt hoặc lịch không còn hiệu lực.");
        if (!PhanCongDonVis.Any(p => p.MaCongViec == maCongViec && p.MaDonVi == maDonVi))
            return OpResult.Fail("Đơn vị chưa được giao công việc này.");
        if (!CoQuyen(CurrentTaiKhoanId, "NOP_BAO_CAO", maDonVi))
            return OpResult.Fail("Không có quyền nộp báo cáo trong phạm vi đơn vị này.");

        int maxLan = BaoCaoTapThes.Where(b => b.MaCongViec == maCongViec && b.MaDonVi == maDonVi).Select(b => b.LanBaoCao).DefaultIfEmpty(0).Max();
        var bc = new BaoCaoTapThe
        {
            MaBaoCao = _nextBaoCaoTTId++,
            MaCongViec = maCongViec,
            MaDonVi = maDonVi,
            LanBaoCao = maxLan + 1,
            ThucTeLuc = thucTeLuc,
            KetQua = ketQua,
            LyDo = lyDo.Trim(),
            NoiDung = noiDung.Trim(),
            MaNguoiNhap = CurrentTaiKhoanId,
            NhapLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        };
        BaoCaoTapThes.Add(bc);
        AppendLog("NOP_BAO_CAO", "PHAN_CONG_DON_VI", $"{maCongViec}:{maDonVi}", $"Lần {bc.LanBaoCao} - {ketQua}");
        DataChanged?.Invoke();
        return OpResult.Success($"Đã nộp báo cáo tập thể lần {bc.LanBaoCao}.", bc.MaBaoCao);
    }

    public OpResult GhiNhanThamGiaThucTe(long maBaoCao, int maQuanNhan, string trangThai, string lyDo)
    {
        if (IsSqlConnected) return SqlGhiNhanThamGiaThucTe(maBaoCao, maQuanNhan, trangThai, lyDo);
        if (trangThai is not ("COMAT" or "VANG" or "MIEN"))
            return OpResult.Fail("Trạng thái tham gia thực tế không hợp lệ.");
        if (trangThai != "COMAT" && string.IsNullOrWhiteSpace(lyDo))
            return OpResult.Fail("Trạng thái VẮNG hoặc MIỄN bắt buộc phải nhập lý do.");
        if (FindBaoCaoTapThe(maBaoCao) == null) return OpResult.Fail("Báo cáo tập thể không tồn tại.");
        if (FindQuanNhan(maQuanNhan) == null) return OpResult.Fail("Quân nhân không tồn tại.");

        var tg = ThamGiaThucTes.FirstOrDefault(x => x.MaBaoCao == maBaoCao && x.MaQuanNhan == maQuanNhan);
        if (tg != null)
        {
            tg.TrangThai = trangThai;
            tg.LyDo = trangThai == "COMAT" ? string.Empty : lyDo.Trim();
        }
        else
        {
            ThamGiaThucTes.Add(new ThamGiaThucTe
            {
                MaBaoCao = maBaoCao,
                MaQuanNhan = maQuanNhan,
                TrangThai = trangThai,
                LyDo = trangThai == "COMAT" ? string.Empty : lyDo.Trim()
            });
        }
        AppendLog("GHI_THAM_GIA", "THAM_GIA_THUC_TE", $"{maBaoCao}:{maQuanNhan}", trangThai);
        DataChanged?.Invoke();
        return OpResult.Success("Đã ghi nhận tham gia thực tế.");
    }

    public OpResult ThemNhanXetCaNhan(long maBaoCao, int maQuanNhan, string loai, string noiDung)
    {
        if (IsSqlConnected) return SqlThemNhanXetCaNhan(maBaoCao, maQuanNhan, loai, noiDung);
        if (loai is not ("TICHCUC" or "CANRUTKINHNGHIEM")) return OpResult.Fail("Loại nhận xét không hợp lệ.");
        if (string.IsNullOrWhiteSpace(noiDung)) return OpResult.Fail("Nội dung nhận xét không được để trống.");
        if (!ThamGiaThucTes.Any(tg => tg.MaBaoCao == maBaoCao && tg.MaQuanNhan == maQuanNhan))
            return OpResult.Fail("Quân nhân chưa có trong danh sách tham gia thực tế của báo cáo này.");

        NhanXetCaNhans.Add(new NhanXetCaNhan
        {
            MaNhanXet = _nextNhanXetCNId++,
            MaBaoCao = maBaoCao,
            MaQuanNhan = maQuanNhan,
            Loai = loai,
            NoiDung = noiDung.Trim(),
            MaNguoiNhanXet = CurrentTaiKhoanId,
            NhanXetLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        });
        AppendLog("NHAN_XET_CN", "NHAN_XET_CA_NHAN", $"{maBaoCao}:{maQuanNhan}", loai);
        DataChanged?.Invoke();
        return OpResult.Success("Đã thêm nhận xét cá nhân.");
    }

    public OpResult DanhGiaTapThe(long maBaoCao, int maDonViDanhGia, bool hoanThanh, int? maMuc, string lyDo, string nhanXet)
    {
        if (IsSqlConnected) return SqlDanhGiaTapThe(maBaoCao, maDonViDanhGia, hoanThanh, maMuc, lyDo, nhanXet);
        var bc = FindBaoCaoTapThe(maBaoCao);
        if (bc == null) return OpResult.Fail("Báo cáo tập thể không tồn tại.");
        var cv = FindCongViec(bc.MaCongViec);
        if (cv == null) return OpResult.Fail("Công việc không tồn tại.");
        if (!CoQuyen(CurrentTaiKhoanId, "DANH_GIA", maDonViDanhGia))
            return OpResult.Fail("Không có quyền đánh giá trong phạm vi đơn vị này.");

        var validEvaluators = LayToTienDonVi(bc.MaDonVi).Concat(LayToTienDonVi(cv.MaDonViQuanLy)).ToHashSet();
        if (!validEvaluators.Contains(maDonViDanhGia))
            return OpResult.Fail("Đơn vị đánh giá không có thẩm quyền trên báo cáo này.");

        if (hoanThanh)
        {
            if (!string.IsNullOrWhiteSpace(lyDo))
                return OpResult.Fail("Đánh giá Hoàn thành không được kèm lý do không hoàn thành.");
            if (cv.CheDoDanhGia == "CHATLUONG" && !maMuc.HasValue)
                return OpResult.Fail("Công việc chế độ Chất lượng bắt buộc phải chọn Mức đánh giá.");
        }
        else if (maMuc.HasValue || string.IsNullOrWhiteSpace(lyDo))
        {
            return OpResult.Fail("Đánh giá Không hoàn thành không chọn mức đánh giá và bắt buộc phải nhập lý do.");
        }

        int maxLan = DanhGiaTapThes.Where(d => d.MaBaoCao == maBaoCao && d.MaDonViDanhGia == maDonViDanhGia).Select(d => d.LanDanhGia).DefaultIfEmpty(0).Max();
        var dg = new DanhGiaTapThe
        {
            MaDanhGia = _nextDanhGiaTTId++,
            MaBaoCao = maBaoCao,
            MaDonViDanhGia = maDonViDanhGia,
            LanDanhGia = maxLan + 1,
            HoanThanh = hoanThanh,
            MaMuc = hoanThanh ? maMuc : null,
            LyDo = hoanThanh ? string.Empty : lyDo.Trim(),
            NhanXet = nhanXet.Trim(),
            MaNguoiDanhGia = CurrentTaiKhoanId,
            DanhGiaLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        };
        DanhGiaTapThes.Add(dg);
        AppendLog("DANH_GIA_TT", "BAO_CAO_TAP_THE", maBaoCao.ToString(), $"Lần {dg.LanDanhGia} | {(hoanThanh ? "Hoàn thành" : "Không hoàn thành")}");
        DataChanged?.Invoke();
        return OpResult.Success($"Đã ghi nhận đánh giá tập thể lần {dg.LanDanhGia}.", dg.MaDanhGia);
    }

    public OpResult NopBaoCaoCaNhan(int maViecNho, int maQuanNhan, DateTime thucTeLuc, string ketQua, string lyDo, string noiDung)
    {
        if (IsSqlConnected) return SqlNopBaoCaoCaNhan(maViecNho, maQuanNhan, thucTeLuc, ketQua, lyDo, noiDung);
        if (ketQua == "KHONG_HOAN_THANH" && string.IsNullOrWhiteSpace(lyDo))
            return OpResult.Fail("Báo cáo KHÔNG HOÀN THÀNH bắt buộc phải nhập lý do.");
        if (FindViecNho(maViecNho) == null) return OpResult.Fail("Việc nhỏ không tồn tại.");
        if (!PhanCongCaNhans.Any(p => p.MaViecNho == maViecNho && p.MaQuanNhan == maQuanNhan))
            return OpResult.Fail("Quân nhân chưa được giao việc nhỏ này.");

        int maxLan = BaoCaoCaNhans.Where(b => b.MaViecNho == maViecNho && b.MaQuanNhan == maQuanNhan).Select(b => b.LanBaoCao).DefaultIfEmpty(0).Max();
        var bc = new BaoCaoCaNhan
        {
            MaBaoCaoCaNhan = _nextBaoCaoCNId++,
            MaViecNho = maViecNho,
            MaQuanNhan = maQuanNhan,
            LanBaoCao = maxLan + 1,
            KetQua = ketQua,
            LyDo = ketQua == "KHONG_HOAN_THANH" ? lyDo.Trim() : string.Empty,
            NoiDung = noiDung.Trim(),
            ThucTeLuc = thucTeLuc,
            MaNguoiNhap = CurrentTaiKhoanId,
            NhapLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        };
        BaoCaoCaNhans.Add(bc);
        AppendLog("NOP_BAO_CAO_CN", "PHAN_CONG_CA_NHAN", $"{maViecNho}:{maQuanNhan}", $"Lần {bc.LanBaoCao} - {ketQua}");
        DataChanged?.Invoke();
        return OpResult.Success($"Đã nộp báo cáo cá nhân lần {bc.LanBaoCao}.", bc.MaBaoCaoCaNhan);
    }

    public OpResult DanhGiaCaNhan(long maBaoCaoCaNhan, int maDonViDanhGia, bool hoanThanh, int? maMuc, string lyDo, string nhanXet)
    {
        if (IsSqlConnected) return SqlDanhGiaCaNhan(maBaoCaoCaNhan, maDonViDanhGia, hoanThanh, maMuc, lyDo, nhanXet);
        var bc = FindBaoCaoCaNhan(maBaoCaoCaNhan);
        var vn = bc != null ? FindViecNho(bc.MaViecNho) : null;
        var cv = vn != null ? FindCongViec(vn.MaCongViec) : null;
        if (bc == null || vn == null || cv == null) return OpResult.Fail("Dữ liệu báo cáo/công việc không tồn tại.");
        if (!CoQuyen(CurrentTaiKhoanId, "DANH_GIA", maDonViDanhGia))
            return OpResult.Fail("Không có quyền đánh giá trong phạm vi đơn vị này.");

        if (hoanThanh)
        {
            if (!string.IsNullOrWhiteSpace(lyDo))
                return OpResult.Fail("Đánh giá Hoàn thành không được kèm lý do không hoàn thành.");
            if (cv.CheDoDanhGia == "CHATLUONG" && !maMuc.HasValue)
                return OpResult.Fail("Công việc chế độ Chất lượng bắt buộc phải chọn Mức đánh giá.");
        }
        else if (maMuc.HasValue || string.IsNullOrWhiteSpace(lyDo))
        {
            return OpResult.Fail("Đánh giá Không hoàn thành không chọn mức và bắt buộc phải nhập lý do.");
        }

        int maxLan = DanhGiaCaNhans.Where(d => d.MaBaoCaoCaNhan == maBaoCaoCaNhan && d.MaDonViDanhGia == maDonViDanhGia).Select(d => d.LanDanhGia).DefaultIfEmpty(0).Max();
        var dg = new DanhGiaCaNhan
        {
            MaDanhGiaCaNhan = _nextDanhGiaCNId++,
            MaBaoCaoCaNhan = maBaoCaoCaNhan,
            MaDonViDanhGia = maDonViDanhGia,
            LanDanhGia = maxLan + 1,
            HoanThanh = hoanThanh,
            MaMuc = hoanThanh ? maMuc : null,
            LyDo = hoanThanh ? string.Empty : lyDo.Trim(),
            NhanXet = nhanXet.Trim(),
            MaNguoiDanhGia = CurrentTaiKhoanId,
            DanhGiaLuc = SystemDate.Date + DateTime.Now.TimeOfDay
        };
        DanhGiaCaNhans.Add(dg);
        AppendLog("DANH_GIA_CN", "BAO_CAO_CA_NHAN", maBaoCaoCaNhan.ToString(), $"Lần {dg.LanDanhGia}");
        DataChanged?.Invoke();
        return OpResult.Success($"Đã ghi nhận đánh giá cá nhân lần {dg.LanDanhGia}.", dg.MaDanhGiaCaNhan);
    }

    // =========================================================================
    // Group 6 & 7 Mutations: To chuc & Quan tri
    // =========================================================================
    public OpResult ThemDonVi(DonVi dv)
    {
        if (IsSqlConnected) return SqlThemDonVi(dv);
        if (string.IsNullOrWhiteSpace(dv.KyHieu) || string.IsNullOrWhiteSpace(dv.TenDonVi))
            return OpResult.Fail("Ký hiệu và tên đơn vị không được để trống.");
        if (FindDonViByKyHieu(dv.KyHieu.Trim()) != null)
            return OpResult.Fail("Ký hiệu đơn vị đã tồn tại.");
        var item = new DonVi
        {
            MaDonVi = _nextDonViId++,
            KyHieu = dv.KyHieu.Trim(),
            TenDonVi = dv.TenDonVi.Trim(),
            CapDonVi = dv.CapDonVi,
            MaDonViCha = dv.MaDonViCha,
            HoatDong = dv.HoatDong
        };
        DonVis.Add(item);
        AppendLog("THEM_DON_VI", "DON_VI", item.MaDonVi.ToString(), item.KyHieu);
        DataChanged?.Invoke();
        return OpResult.Success("Đã thêm đơn vị mới.", item.MaDonVi);
    }

    public OpResult SuaDonVi(DonVi dv)
    {
        if (IsSqlConnected) return SqlSuaDonVi(dv);
        if (string.IsNullOrWhiteSpace(dv.KyHieu) || string.IsNullOrWhiteSpace(dv.TenDonVi))
            return OpResult.Fail("Ký hiệu và tên đơn vị không được để trống.");
        if (dv.MaDonViCha is int chaId)
        {
            if (chaId == dv.MaDonVi) return OpResult.Fail("Đơn vị không thể tự làm đơn vị cha của chính mình.");
            if (LayConChauDonVi(dv.MaDonVi, true).Contains(chaId)) return OpResult.Fail("Cây đơn vị không được tạo chu trình.");
        }
        if (DonVis.Any(d => d.MaDonVi != dv.MaDonVi && d.KyHieu.Equals(dv.KyHieu.Trim(), StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Ký hiệu đơn vị đã tồn tại.");

        var cur = FindDonVi(dv.MaDonVi);
        if (cur == null) return OpResult.Fail("Không tìm thấy đơn vị.");
        cur.KyHieu = dv.KyHieu.Trim();
        cur.TenDonVi = dv.TenDonVi.Trim();
        cur.CapDonVi = dv.CapDonVi;
        cur.MaDonViCha = dv.MaDonViCha;
        cur.HoatDong = dv.HoatDong;
        AppendLog("SUA_DON_VI", "DON_VI", cur.MaDonVi.ToString(), cur.KyHieu);
        DataChanged?.Invoke();
        return OpResult.Success("Đã cập nhật thông tin đơn vị.");
    }

    public OpResult DaoTrangThaiDonVi(int maDonVi)
    {
        if (IsSqlConnected) return SqlDaoTrangThaiDonVi(maDonVi);
        var dv = FindDonVi(maDonVi);
        if (dv == null) return OpResult.Fail("Không tìm thấy đơn vị.");
        if (dv.HoatDong)
        {
            if (DonVis.Any(c => c.MaDonViCha == maDonVi && c.HoatDong))
                return OpResult.Fail("Không thể ngừng hoạt động đơn vị khi vẫn còn đơn vị con đang hoạt động.");
            if (QuaTrinhDonVis.Any(q => q.MaDonVi == maDonVi && q.DenLuc == null && (FindQuanNhan(q.MaQuanNhan)?.HoatDong ?? false)))
                return OpResult.Fail("Không thể ngừng hoạt động đơn vị khi vẫn còn quân nhân đang công tác tại đơn vị.");
        }
        dv.HoatDong = !dv.HoatDong;
        AppendLog("TRANG_THAI_DV", "DON_VI", maDonVi.ToString(), dv.HoatDong ? "Hoạt động" : "Ngừng hoạt động");
        DataChanged?.Invoke();
        return OpResult.Success();
    }

    public OpResult ThemQuanNhan(QuanNhan qn, int maDonViBanDau, DateTime tuLuc)
    {
        if (IsSqlConnected) return SqlThemQuanNhan(qn, maDonViBanDau, tuLuc);
        if (string.IsNullOrWhiteSpace(qn.SoHieu) || string.IsNullOrWhiteSpace(qn.HoTen))
            return OpResult.Fail("Số hiệu và họ tên quân nhân không được để trống.");
        if (FindDonVi(maDonViBanDau) == null) return OpResult.Fail("Đơn vị công tác ban đầu không hợp lệ.");
        if (QuanNhans.Any(q => q.SoHieu.Equals(qn.SoHieu.Trim(), StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Số hiệu quân nhân đã tồn tại.");

        var item = new QuanNhan
        {
            MaQuanNhan = _nextQuanNhanId++,
            SoHieu = qn.SoHieu.Trim(),
            HoTen = qn.HoTen.Trim(),
            MaCapBac = qn.MaCapBac,
            MaChucVu = qn.MaChucVu,
            HoatDong = true
        };
        QuanNhans.Add(item);
        QuaTrinhDonVis.Add(new QuaTrinhDonVi { MaQuanNhan = item.MaQuanNhan, TuLuc = tuLuc, MaDonVi = maDonViBanDau, DenLuc = null });
        AppendLog("THEM_QUAN_NHAN", "QUAN_NHAN", item.MaQuanNhan.ToString(), item.SoHieu);
        DataChanged?.Invoke();
        return OpResult.Success("Đã thêm quân nhân mới.", item.MaQuanNhan);
    }

    public OpResult DieuChuyenQuanNhan(int maQuanNhan, int maDonViMoi, DateTime thoiDiem)
    {
        if (IsSqlConnected) return SqlDieuChuyenQuanNhan(maQuanNhan, maDonViMoi, thoiDiem);
        if (FindQuanNhan(maQuanNhan) == null || FindDonVi(maDonViMoi) == null)
            return OpResult.Fail("Quân nhân hoặc đơn vị mới không hợp lệ.");
        var cur = QuaTrinhDonVis.FirstOrDefault(q => q.MaQuanNhan == maQuanNhan && q.DenLuc == null);
        if (cur != null)
        {
            if (cur.TuLuc >= thoiDiem)
                return OpResult.Fail($"Thời điểm điều chuyển phải lớn hơn thời điểm bắt đầu ở đơn vị cũ ({cur.TuLuc:dd/MM/yyyy HH:mm}).");
            if (cur.MaDonVi == maDonViMoi)
                return OpResult.Fail("Quân nhân hiện đang thuộc đơn vị này.");
            cur.DenLuc = thoiDiem;
        }
        QuaTrinhDonVis.Add(new QuaTrinhDonVi { MaQuanNhan = maQuanNhan, TuLuc = thoiDiem, MaDonVi = maDonViMoi, DenLuc = null });
        AppendLog("DIEU_CHUYEN_DV", "QUAN_NHAN", maQuanNhan.ToString(), TenDonViDayDu(maDonViMoi));
        DataChanged?.Invoke();
        return OpResult.Success("Đã cập nhật quá trình công tác đơn vị.");
    }

    public OpResult ThemCapBac(string ten)
    {
        if (IsSqlConnected) return SqlInsertSimpleCatalog("CapBac", "TenCapBac", "THEM_CAP_BAC", "CAP_BAC", "Tên cấp bậc không được để trống.", ten);
        string t = ten.Trim();
        if (t.Length == 0) return OpResult.Fail("Tên cấp bậc không được để trống.");
        if (CapBacs.Any(c => c.TenCapBac.Equals(t, StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Cấp bậc này đã tồn tại.");
        CapBacs.Add(new CapBac { MaCapBac = _nextCapBacId++, TenCapBac = t });
        AppendLog("THEM_CAP_BAC", "CAP_BAC", (_nextCapBacId - 1).ToString(), t);
        DataChanged?.Invoke();
        return OpResult.Success();
    }

    public OpResult ThemChucVu(string ten)
    {
        if (IsSqlConnected) return SqlInsertSimpleCatalog("ChucVu", "TenChucVu", "THEM_CHUC_VU", "CHUC_VU", "Tên chức vụ không được để trống.", ten);
        string t = ten.Trim();
        if (t.Length == 0) return OpResult.Fail("Tên chức vụ không được để trống.");
        if (ChucVus.Any(c => c.TenChucVu.Equals(t, StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Chức vụ này đã tồn tại.");
        ChucVus.Add(new ChucVu { MaChucVu = _nextChucVuId++, TenChucVu = t });
        AppendLog("THEM_CHUC_VU", "CHUC_VU", (_nextChucVuId - 1).ToString(), t);
        DataChanged?.Invoke();
        return OpResult.Success();
    }

    public OpResult ThemMucDanhGia(string ten)
    {
        if (IsSqlConnected) return SqlInsertSimpleCatalog("MucDanhGia", "TenMuc", "THEM_MUC_DG", "MUC_DANH_GIA", "Tên mức đánh giá không được để trống.", ten);
        string t = ten.Trim();
        if (t.Length == 0) return OpResult.Fail("Tên mức đánh giá không được để trống.");
        if (MucDanhGias.Any(m => m.TenMuc.Equals(t, StringComparison.OrdinalIgnoreCase)))
            return OpResult.Fail("Mức đánh giá này đã tồn tại.");
        MucDanhGias.Add(new MucDanhGia { MaMuc = _nextMucDanhGiaId++, TenMuc = t });
        AppendLog("THEM_MUC_DG", "MUC_DANH_GIA", (_nextMucDanhGiaId - 1).ToString(), t);
        DataChanged?.Invoke();
        return OpResult.Success();
    }

    public OpResult ThemTaiKhoan(int maQuanNhan, string tenDangNhap, string matKhau)
    {
        if (IsSqlConnected) return SqlThemTaiKhoan(maQuanNhan, tenDangNhap, matKhau);
        string u = tenDangNhap.Trim();
        if (u.Length == 0 || matKhau.Length == 0) return OpResult.Fail("Tên đăng nhập và mật khẩu không được để trống.");
        if (FindQuanNhan(maQuanNhan) == null) return OpResult.Fail("Quân nhân không tồn tại.");
        if (TaiKhoans.Any(t => t.MaQuanNhan == maQuanNhan)) return OpResult.Fail("Quân nhân này đã có tài khoản.");
        if (TaiKhoans.Any(t => t.TenDangNhap.Equals(u, StringComparison.OrdinalIgnoreCase))) return OpResult.Fail("Tên đăng nhập đã tồn tại.");

        var tk = new TaiKhoan { MaTaiKhoan = _nextTaiKhoanId++, MaQuanNhan = maQuanNhan, TenDangNhap = u, MatKhauBam = matKhau, Khoa = false };
        TaiKhoans.Add(tk);
        AppendLog("THEM_TAI_KHOAN", "TAI_KHOAN", tk.MaTaiKhoan.ToString(), u);
        DataChanged?.Invoke();
        return OpResult.Success("Đã tạo tài khoản mới.", tk.MaTaiKhoan);
    }

    public OpResult DaoKhoaTaiKhoan(int maTaiKhoan)
    {
        if (IsSqlConnected) return SqlDaoKhoaTaiKhoan(maTaiKhoan);
        if (maTaiKhoan == CurrentTaiKhoanId) return OpResult.Fail("Không thể tự khóa tài khoản đang đăng nhập.");
        var tk = FindTaiKhoan(maTaiKhoan);
        if (tk == null) return OpResult.Fail("Không tìm thấy tài khoản.");
        tk.Khoa = !tk.Khoa;
        AppendLog("KHOA_TAI_KHOAN", "TAI_KHOAN", maTaiKhoan.ToString(), tk.Khoa ? "Khóa" : "Mở khóa");
        DataChanged?.Invoke();
        return OpResult.Success();
    }

    public OpResult DatLaiMatKhau(int maTaiKhoanDich, string matKhauMoi)
    {
        if (IsSqlConnected) return SqlDatLaiMatKhau(maTaiKhoanDich, matKhauMoi);
        if (string.IsNullOrWhiteSpace(matKhauMoi) || matKhauMoi.Trim().Length < 4)
            return OpResult.Fail("Mật khẩu mới phải có ít nhất 4 ký tự.");
        var tk = FindTaiKhoan(maTaiKhoanDich);
        if (tk == null) return OpResult.Fail("Không tìm thấy tài khoản.");
        if (maTaiKhoanDich != CurrentTaiKhoanId)
        {
            int dvDich = DonViHienTaiCuaQuanNhan(tk.MaQuanNhan);
            if (!CoQuyen(CurrentTaiKhoanId, "QUAN_TRI_TAI_KHOAN", dvDich > 0 ? dvDich : CurrentDonViId))
                return OpResult.Fail("Tài khoản hiện tại không có quyền đặt lại mật khẩu trong phạm vi đơn vị này.");
        }
        tk.MatKhauBam = matKhauMoi.Trim();
        AppendLog(maTaiKhoanDich == CurrentTaiKhoanId ? "DOI_MAT_KHAU" : "DAT_LAI_MAT_KHAU", "TAI_KHOAN", maTaiKhoanDich.ToString(), tk.TenDangNhap);
        DataChanged?.Invoke();
        return OpResult.Success($"Đã đặt lại mật khẩu cho tài khoản {tk.TenDangNhap}.");
    }

    public OpResult DiemDanhNhanhTheoDonVi(long maBaoCao)
    {
        if (IsSqlConnected) return SqlDiemDanhNhanhTheoDonVi(maBaoCao);
        var bc = BaoCaoTapThes.FirstOrDefault(b => b.MaBaoCao == maBaoCao);
        if (bc == null) return OpResult.Fail("Báo cáo tập thể không tồn tại.");
        if (!CoQuyen(CurrentTaiKhoanId, "NOP_BAO_CAO", bc.MaDonVi))
            return OpResult.Fail("Không có quyền điểm danh trong phạm vi đơn vị này.");

        var dvSet = LayConChauDonVi(bc.MaDonVi, true);
        int count = 0;
        foreach (var qt in QuaTrinhDonVis.Where(q => q.DenLuc == null && dvSet.Contains(q.MaDonVi)))
        {
            var qn = FindQuanNhan(qt.MaQuanNhan);
            if (qn == null || !qn.HoatDong) continue;
            if (ThamGiaThucTes.Any(t => t.MaBaoCao == maBaoCao && t.MaQuanNhan == qn.MaQuanNhan)) continue;
            ThamGiaThucTes.Add(new ThamGiaThucTe { MaBaoCao = maBaoCao, MaQuanNhan = qn.MaQuanNhan, TrangThai = "COMAT", LyDo = string.Empty });
            count++;
        }
        AppendLog("DIEM_DANH_NHANH", "THAM_GIA_THUC_TE", maBaoCao.ToString(), $"Điểm danh Có mặt cho {count} quân nhân");
        DataChanged?.Invoke();
        return OpResult.Success(count > 0 ? $"Đã điểm danh Có mặt cho {count} quân nhân thuộc đơn vị." : "Tất cả quân nhân thuộc đơn vị đã được điểm danh.");
    }

    public OpResult CapQuyen(CapQuyen cq)
    {
        if (IsSqlConnected) return SqlCapQuyen(cq);
        if (CapQuyens.Any(e => e.MaTaiKhoan == cq.MaTaiKhoan && e.MaChucNang == cq.MaChucNang && e.MaDonViPhamVi == cq.MaDonViPhamVi))
            return OpResult.Fail("Quyền này trong phạm vi đơn vị đã được cấp cho tài khoản.");
        CapQuyens.Add(cq);
        AppendLog("CAP_QUYEN", "CAP_QUYEN", $"{cq.MaTaiKhoan}:{cq.MaChucNang}:{cq.MaDonViPhamVi}", cq.BaoGomCapDuoi ? "Bao gồm cấp dưới" : "Chỉ đơn vị này");
        DataChanged?.Invoke();
        return OpResult.Success("Đã cấp quyền thành công.");
    }

    public OpResult ThuHoiQuyen(int maTaiKhoan, string maChucNang, int maDonViPhamVi)
    {
        if (IsSqlConnected) return SqlThuHoiQuyen(maTaiKhoan, maChucNang, maDonViPhamVi);
        var cq = CapQuyens.FirstOrDefault(e => e.MaTaiKhoan == maTaiKhoan && e.MaChucNang == maChucNang && e.MaDonViPhamVi == maDonViPhamVi);
        if (cq == null) return OpResult.Fail("Không tìm thấy phân quyền cần thu hồi.");
        CapQuyens.Remove(cq);
        AppendLog("THU_HOI_QUYEN", "CAP_QUYEN", $"{maTaiKhoan}:{maChucNang}:{maDonViPhamVi}", "Thu hồi quyền");
        DataChanged?.Invoke();
        return OpResult.Success();
    }

    public OpResult GhiNhanSaoLuu(string loai, DateTime batDau, DateTime ketThuc, bool thanhCong, string viTriTep, string maKiemTra)
    {
        if (IsSqlConnected) return SqlGhiNhanSaoLuu(loai, batDau, ketThuc, thanhCong, viTriTep, maKiemTra);
        if (!CoQuyen(CurrentTaiKhoanId, "QUAN_TRI_SAO_LUU", CurrentDonViId))
            return OpResult.Fail("Tài khoản không có quyền quản trị sao lưu.");
        if (string.IsNullOrWhiteSpace(viTriTep)) return OpResult.Fail("Phải chỉ rõ vị trí tệp sao lưu.");
        if (batDau > ketThuc) return OpResult.Fail("Thời gian bắt đầu không được lớn hơn thời gian kết thúc.");

        var sl = new LichSuSaoLuu
        {
            MaLan = _nextSaoLuuId++,
            MaTaiKhoan = CurrentTaiKhoanId,
            Loai = loai,
            BatDau = batDau,
            KetThuc = ketThuc,
            ThanhCong = thanhCong,
            ViTriTep = viTriTep.Trim(),
            MaKiemTra = maKiemTra.Trim()
        };
        LichSuSaoLuus.Add(sl);
        AppendLog(loai, "SAO_LUU", sl.MaLan.ToString(), sl.ViTriTep);
        DataChanged?.Invoke();
        return OpResult.Success("Đã ghi nhận lịch sử sao lưu.", sl.MaLan);
    }

    public bool CoQuyenXuLyDeXuat(DeXuatKienNghi? dx)
    {
        if (dx == null) return false;
        var dvXem = FindDonVi(CurrentDonViId);
        var dvNguon = FindDonVi(dx.MaDonViDeXuat);
        if (dvXem == null || dvNguon == null) return false;
        if (dvXem.CapDonVi == "TIEUDOAN") return true;
        return dvXem.CapDonVi == "DAIDOI" && dvNguon.CapDonVi == "LOPCN" && dvNguon.MaDonViCha == dvXem.MaDonVi;
    }

    public OpResult GuiDeXuatKienNghi(string noiDungDeXuat)
    {
        if (IsSqlConnected) return SqlGuiDeXuatKienNghi(noiDungDeXuat);
        var dv = FindDonVi(CurrentDonViId);
        if (dv == null || dv.CapDonVi == "TIEUDOAN" || dv.MaDonViCha == null)
            return OpResult.Fail("Tài khoản cấp Tiểu đoàn không sử dụng chức năng Đề xuất kiến nghị.");
        string clean = (noiDungDeXuat ?? string.Empty).Trim();
        if (string.IsNullOrWhiteSpace(clean))
            return OpResult.Fail("Vui lòng nhập nội dung ý kiến đề xuất.");
        var dx = new DeXuatKienNghi
        {
            MaDeXuat = _nextDeXuatId++,
            MaDonViDeXuat = dv.MaDonVi,
            MaNguoiDeXuat = CurrentTaiKhoanId,
            MaDonViNhan = dv.MaDonViCha.Value,
            NoiDungDeXuat = clean,
            ThoiDiemDeXuat = SystemDate.Date + DateTime.Now.TimeOfDay,
            TrangThai = "MOI"
        };
        DeXuatKienNghis.Add(dx);
        AppendLog("DE_XUAT", "DE_XUAT_KIEN_NGHI", dx.MaDeXuat.ToString(), clean.Length > 200 ? clean[..200] : clean);
        DataChanged?.Invoke();
        return OpResult.Success("Đã gửi đề xuất kiến nghị thành công.", dx.MaDeXuat);
    }

    public OpResult XuLyDeXuatKienNghi(long maDeXuat, string hanhDong, string yKien)
    {
        if (IsSqlConnected) return SqlXuLyDeXuatKienNghi(maDeXuat, hanhDong, yKien);
        if (hanhDong != "DUYET" && hanhDong != "TUCHOI")
            return OpResult.Fail("Hành động xử lý chỉ được là DUYET hoặc TUCHOI.");
        var dx = DeXuatKienNghis.FirstOrDefault(d => d.MaDeXuat == maDeXuat);
        if (dx == null) return OpResult.Fail("Đề xuất kiến nghị không tồn tại.");
        if (!CoQuyenXuLyDeXuat(dx))
            return OpResult.Fail("Tài khoản hiện tại không có thẩm quyền phê duyệt/từ chối đề xuất này.");
        string cleanYK = (yKien ?? string.Empty).Trim();
        var now = SystemDate.Date + DateTime.Now.TimeOfDay;
        dx.TrangThai = hanhDong;
        dx.MaNguoiXuLy = CurrentTaiKhoanId;
        dx.ThoiDiemXuLy = now;
        dx.YKienXuLy = cleanYK;
        int nextStep = LichSuXuLyDeXuats.Where(l => l.MaDeXuat == maDeXuat).Select(l => l.SoBuoc).DefaultIfEmpty(0).Max() + 1;
        LichSuXuLyDeXuats.Add(new LichSuXuLyDeXuat
        {
            MaLichSu = _nextLichSuDeXuatId++,
            MaDeXuat = maDeXuat,
            SoBuoc = nextStep,
            MaDonViXuLy = CurrentDonViId,
            MaNguoiXuLy = CurrentTaiKhoanId,
            HanhDong = hanhDong,
            ThoiDiem = now,
            YKien = cleanYK
        });
        AppendLog(hanhDong, "DE_XUAT_KIEN_NGHI", maDeXuat.ToString(), cleanYK.Length > 200 ? cleanYK[..200] : cleanYK);
        DataChanged?.Invoke();
        return OpResult.Success(hanhDong == "DUYET" ? "Đã phê duyệt đề xuất kiến nghị." : "Đã từ chối đề xuất kiến nghị.");
    }

    private void AppendLog(string loaiThaoTac, string doiTuong, string maDoiTuong, string chiTiet)
    {
        NhatKys.Add(new NhatKyThaoTac
        {
            MaNhatKy = _nextNhatKyId++,
            MaTaiKhoan = CurrentTaiKhoanId,
            ThoiDiem = SystemDate.Date + DateTime.Now.TimeOfDay,
            LoaiThaoTac = loaiThaoTac,
            DoiTuong = doiTuong,
            MaDoiTuong = maDoiTuong,
            ChiTiet = chiTiet
        });
    }
}
