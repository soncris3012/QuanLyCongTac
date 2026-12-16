using System.Data;
using System.Reflection;
using System.Text.RegularExpressions;
using Microsoft.Data.SqlClient;
using QuanLyCongTac.Models;

namespace QuanLyCongTac.Data;

public static class SqlDatabaseService
{
    public sealed record ConnectionCheckResult(
        bool ServerReachable,
        bool HasDatabase,
        bool HasSchema,
        int AccountCount,
        string Message);

    public sealed record Snapshot(
        List<CapBac> CapBacs,
        List<ChucVu> ChucVus,
        List<DonVi> DonVis,
        List<QuanNhan> QuanNhans,
        List<QuaTrinhDonVi> QuaTrinhDonVis,
        List<TaiKhoan> TaiKhoans,
        List<ChucNang> ChucNangs,
        List<CapQuyen> CapQuyens,
        List<KeHoach> KeHoachs,
        List<MauCongViec> MauCongViecs,
        List<LichDinhKy> LichDinhKys,
        List<CongViec> CongViecs,
        List<PhanCongDonVi> PhanCongDonVis,
        List<TrienKhai> TrienKhais,
        List<ViecNho> ViecNhos,
        List<PhanCongCaNhan> PhanCongCaNhans,
        List<LichBan> LichBans,
        List<HoSoDeXuat> HoSoDeXuats,
        List<LichSuDuyet> LichSuDuyets,
        List<BaoCaoTapThe> BaoCaoTapThes,
        List<ThamGiaThucTe> ThamGiaThucTes,
        List<MucDanhGia> MucDanhGias,
        List<DanhGiaTapThe> DanhGiaTapThes,
        List<NhanXetCaNhan> NhanXetCaNhans,
        List<BaoCaoCaNhan> BaoCaoCaNhans,
        List<DanhGiaCaNhan> DanhGiaCaNhans,
        List<NhatKyThaoTac> NhatKys,
        List<LichSuSaoLuu> LichSuSaoLuus,
        List<DeXuatKienNghi> DeXuatKienNghis,
        List<LichSuXuLyDeXuat> LichSuXuLyDeXuats);

    private static readonly Regex GoBatchSplitter = new(
        @"^\s*GO(?:\s+\d+)?\s*(?:--.*)?$",
        RegexOptions.Multiline | RegexOptions.IgnoreCase | RegexOptions.Compiled);

    public static ConnectionCheckResult TestConnection(SqlConfig cfg)
    {
        if (string.IsNullOrWhiteSpace(cfg.Server) || string.IsNullOrWhiteSpace(cfg.Database))
            return new ConnectionCheckResult(false, false, false, 0, "Chưa nhập địa chỉ máy chủ hoặc tên CSDL.");

        try
        {
            using var masterConn = new SqlConnection(cfg.BuildConnectionString(master: true, pooling: false, connectTimeoutSeconds: 4));
            masterConn.Open();

            using var checkDbCmd = new SqlCommand("SELECT DB_ID(@db)", masterConn);
            checkDbCmd.Parameters.AddWithValue("@db", cfg.Database.Trim());
            object? dbId = checkDbCmd.ExecuteScalar();
            if (dbId == null || dbId == DBNull.Value)
            {
                return new ConnectionCheckResult(true, false, false, 0,
                    $"Đã kết nối tới SQL Server {cfg.Server}:{cfg.Port}, nhưng CSDL '{cfg.Database}' chưa được khởi tạo.");
            }

            using var dbConn = new SqlConnection(cfg.BuildConnectionString(master: false, pooling: false, connectTimeoutSeconds: 4));
            dbConn.Open();

            using var schemaCmd = new SqlCommand(
                "SELECT CASE WHEN OBJECT_ID('dbo.DonVi', 'U') IS NOT NULL AND OBJECT_ID('dbo.spTrinhHoSo', 'P') IS NOT NULL THEN 1 ELSE 0 END",
                dbConn);
            bool hasSchema = Convert.ToInt32(schemaCmd.ExecuteScalar()) == 1;
            if (!hasSchema)
            {
                return new ConnectionCheckResult(true, true, false, 0,
                    $"CSDL '{cfg.Database}' đã tồn tại nhưng chưa có đầy đủ bảng/thủ tục nghiệp vụ.");
            }

            using var countCmd = new SqlCommand("SELECT COUNT(*) FROM dbo.TaiKhoan", dbConn);
            int tkCount = Convert.ToInt32(countCmd.ExecuteScalar());

            return new ConnectionCheckResult(true, true, true, tkCount,
                tkCount > 0
                    ? $"Kết nối SQL Server thành công ({cfg.DisplayEndpoint}, {tkCount} tài khoản)."
                    : $"Đã có lược đồ '{cfg.Database}', cần nạp dữ liệu tài khoản mẫu (SeedWorkflow).");
        }
        catch (SqlException ex)
        {
            return new ConnectionCheckResult(false, false, false, 0, FormatSqlException(ex));
        }
        catch (Exception ex)
        {
            return new ConnectionCheckResult(false, false, false, 0, ex.Message);
        }
    }

    public static OpResult InitializeDatabase(SqlConfig cfg)
    {
        try
        {
            SqlConnection.ClearAllPools();

            string schemaSql = ReadSqlScript("DB_QLYCONGTAC.sql");
            string seedSql = ReadSqlScript("SeedWorkflow.sql");
            string dbName = string.IsNullOrWhiteSpace(cfg.Database) ? "QLKeHoachCongTac" : cfg.Database.Trim();

            schemaSql = RewriteDatabaseName(schemaSql, dbName);
            seedSql = RewriteDatabaseName(seedSql, dbName);

            using (var masterConn = new SqlConnection(cfg.BuildConnectionString(master: true, pooling: false, connectTimeoutSeconds: 10)))
            {
                masterConn.Open();
                ExecuteBatches(masterConn, schemaSql);
            }

            using (var dbConn = new SqlConnection(cfg.BuildConnectionString(master: false, pooling: false, connectTimeoutSeconds: 10)))
            {
                dbConn.Open();
                ExecuteBatches(dbConn, seedSql);
            }

            SqlConnection.ClearAllPools();
            return OpResult.Success($"Đã khởi tạo CSDL '{dbName}' và nạp dữ liệu mẫu thành công.");
        }
        catch (SqlException ex)
        {
            return OpResult.Fail($"Lỗi SQL Server khi khởi tạo CSDL: {FormatSqlException(ex)}");
        }
        catch (Exception ex)
        {
            return OpResult.Fail($"Không thể khởi tạo CSDL: {ex.Message}");
        }
    }

    private static string RewriteDatabaseName(string sql, string targetDb)
    {
        if (targetDb.Equals("QLKeHoachCongTac", StringComparison.Ordinal))
            return sql;

        string safeBracket = targetDb.Replace("]", "]]");
        string safeString = targetDb.Replace("'", "''");
        return sql
            .Replace("[QLKeHoachCongTac]", $"[{safeBracket}]")
            .Replace("N'QLKeHoachCongTac'", $"N'{safeString}'");
    }

    private static string ReadSqlScript(string fileName)
    {
        var asm = Assembly.GetExecutingAssembly();
        string? resourceName = asm.GetManifestResourceNames()
            .FirstOrDefault(n => n.EndsWith(fileName, StringComparison.OrdinalIgnoreCase));

        if (resourceName != null)
        {
            using var stream = asm.GetManifestResourceStream(resourceName)!;
            using var reader = new StreamReader(stream);
            return reader.ReadToEnd();
        }

        string[] diskPaths =
        [
            Path.Combine(AppContext.BaseDirectory, "Database", fileName),
            Path.Combine(Directory.GetCurrentDirectory(), "Database", fileName)
        ];
        foreach (string path in diskPaths)
        {
            if (File.Exists(path))
                return File.ReadAllText(path);
        }

        throw new FileNotFoundException($"Không tìm thấy tệp kịch bản SQL '{fileName}'.");
    }

    private static void ExecuteBatches(SqlConnection conn, string script)
    {
        string[] batches = GoBatchSplitter.Split(script);
        foreach (string rawBatch in batches)
        {
            string batch = rawBatch.Trim();
            if (batch.Length == 0) continue;

            using var cmd = new SqlCommand(batch, conn) { CommandTimeout = 180 };
            cmd.ExecuteNonQuery();
        }
    }

    public static Snapshot LoadSnapshot(SqlConfig cfg)
    {
        using var conn = new SqlConnection(cfg.BuildConnectionString(master: false, pooling: true, connectTimeoutSeconds: 8));
        conn.Open();

        return new Snapshot(
            ReadList(conn, "SELECT MaCapBac, TenCapBac FROM dbo.CapBac ORDER BY MaCapBac", r => new CapBac
            {
                MaCapBac = r.GetInt32(0),
                TenCapBac = r.GetString(1)
            }),
            ReadList(conn, "SELECT MaChucVu, TenChucVu FROM dbo.ChucVu ORDER BY MaChucVu", r => new ChucVu
            {
                MaChucVu = r.GetInt32(0),
                TenChucVu = r.GetString(1)
            }),
            ReadList(conn, "SELECT MaDonVi, KyHieu, TenDonVi, CapDonVi, MaDonViCha, HoatDong FROM dbo.DonVi ORDER BY MaDonVi", r => new DonVi
            {
                MaDonVi = r.GetInt32(0),
                KyHieu = r.GetString(1),
                TenDonVi = r.GetString(2),
                CapDonVi = r.GetString(3),
                MaDonViCha = r.IsDBNull(4) ? null : r.GetInt32(4),
                HoatDong = r.GetBoolean(5)
            }),
            ReadList(conn, "SELECT MaQuanNhan, SoHieu, HoTen, MaCapBac, MaChucVu, HoatDong FROM dbo.QuanNhan ORDER BY MaQuanNhan", r => new QuanNhan
            {
                MaQuanNhan = r.GetInt32(0),
                SoHieu = r.GetString(1),
                HoTen = r.GetString(2),
                MaCapBac = r.GetInt32(3),
                MaChucVu = r.GetInt32(4),
                HoatDong = r.GetBoolean(5)
            }),
            ReadList(conn, "SELECT MaQuanNhan, TuLuc, MaDonVi, DenLuc FROM dbo.QuaTrinhDonVi ORDER BY MaQuanNhan, TuLuc", r => new QuaTrinhDonVi
            {
                MaQuanNhan = r.GetInt32(0),
                TuLuc = r.GetDateTime(1),
                MaDonVi = r.GetInt32(2),
                DenLuc = r.IsDBNull(3) ? null : r.GetDateTime(3)
            }),
            ReadList(conn, "SELECT MaTaiKhoan, MaQuanNhan, TenDangNhap, MatKhauBam, Khoa FROM dbo.TaiKhoan ORDER BY MaTaiKhoan", r => new TaiKhoan
            {
                MaTaiKhoan = r.GetInt32(0),
                MaQuanNhan = r.GetInt32(1),
                TenDangNhap = r.GetString(2),
                MatKhauBam = r.GetString(3),
                Khoa = r.GetBoolean(4)
            }),
            ReadList(conn, "SELECT MaChucNang, TenChucNang FROM dbo.ChucNang ORDER BY MaChucNang", r => new ChucNang
            {
                MaChucNang = r.GetString(0),
                TenChucNang = r.GetString(1)
            }),
            ReadList(conn, "SELECT MaTaiKhoan, MaChucNang, MaDonViPhamVi, BaoGomCapDuoi FROM dbo.CapQuyen ORDER BY MaTaiKhoan, MaChucNang, MaDonViPhamVi", r => new CapQuyen
            {
                MaTaiKhoan = r.GetInt32(0),
                MaChucNang = r.GetString(1),
                MaDonViPhamVi = r.GetInt32(2),
                BaoGomCapDuoi = r.GetBoolean(3)
            }),
            ReadList(conn, "SELECT MaKeHoach, SoKeHoach, TenKeHoach, NoiDung, MaDonViLap, MaNguoiLap, BatDau, KetThuc, NhapLuc FROM dbo.KeHoach ORDER BY MaKeHoach", r => new KeHoach
            {
                MaKeHoach = r.GetInt32(0),
                SoKeHoach = r.GetString(1),
                TenKeHoach = r.GetString(2),
                NoiDung = r.IsDBNull(3) ? string.Empty : r.GetString(3),
                MaDonViLap = r.GetInt32(4),
                MaNguoiLap = r.GetInt32(5),
                BatDau = r.GetDateTime(6),
                KetThuc = r.GetDateTime(7),
                NhapLuc = r.GetDateTime(8)
            }),
            ReadList(conn, "SELECT MaMau, TenMau, NoiDungMau, CheDoDanhGia FROM dbo.MauCongViec ORDER BY MaMau", r => new MauCongViec
            {
                MaMau = r.GetInt32(0),
                TenMau = r.GetString(1),
                NoiDungMau = r.GetString(2),
                CheDoDanhGia = r.GetString(3)
            }),
            ReadList(conn, "SELECT MaLich, MaMau, MaDonVi, ThuTrongTuan, GioBatDau, GioKetThuc, TuNgay, DenNgay, HoatDong FROM dbo.LichDinhKy ORDER BY MaLich", r => new LichDinhKy
            {
                MaLich = r.GetInt32(0),
                MaMau = r.GetInt32(1),
                MaDonVi = r.GetInt32(2),
                ThuTrongTuan = Convert.ToInt32(r.GetValue(3)),
                GioBatDau = r.GetTimeSpan(4),
                GioKetThuc = r.GetTimeSpan(5),
                TuNgay = r.GetDateTime(6),
                DenNgay = r.IsDBNull(7) ? null : r.GetDateTime(7),
                HoatDong = r.GetBoolean(8)
            }),
            ReadList(conn, "SELECT MaCongViec, SoCongViec, MaKeHoach, MaDonViQuanLy, TenCongViec, NoiDung, Loai, MaLich, NgayLich, CheDoDanhGia, BatDau, KetThuc, PhatSinhLuc, MaNguoiNhap, NhapLuc FROM dbo.CongViec ORDER BY MaCongViec", r => new CongViec
            {
                MaCongViec = r.GetInt32(0),
                SoCongViec = r.GetString(1),
                MaKeHoach = r.IsDBNull(2) ? null : r.GetInt32(2),
                MaDonViQuanLy = r.GetInt32(3),
                TenCongViec = r.GetString(4),
                NoiDung = r.IsDBNull(5) ? string.Empty : r.GetString(5),
                Loai = r.GetString(6),
                MaLich = r.IsDBNull(7) ? null : r.GetInt32(7),
                NgayLich = r.IsDBNull(8) ? null : r.GetDateTime(8),
                CheDoDanhGia = r.GetString(9),
                BatDau = r.GetDateTime(10),
                KetThuc = r.GetDateTime(11),
                PhatSinhLuc = r.IsDBNull(12) ? null : r.GetDateTime(12),
                MaNguoiNhap = r.GetInt32(13),
                NhapLuc = r.GetDateTime(14)
            }),
            ReadList(conn, "SELECT MaCongViec, MaDonVi, VaiTro, MaDonViGiao, NoiDungPhanViec, MaNguoiPhuTrach, GiaoLuc FROM dbo.PhanCongDonVi ORDER BY MaCongViec, MaDonVi", r => new PhanCongDonVi
            {
                MaCongViec = r.GetInt32(0),
                MaDonVi = r.GetInt32(1),
                VaiTro = r.GetString(2),
                MaDonViGiao = r.IsDBNull(3) ? null : r.GetInt32(3),
                NoiDungPhanViec = r.GetString(4),
                MaNguoiPhuTrach = r.IsDBNull(5) ? null : r.GetInt32(5),
                GiaoLuc = r.GetDateTime(6)
            }),
            ReadList(conn, "SELECT MaKeHoach, MaCongViecGoc, MaDonViNhan FROM dbo.TrienKhai ORDER BY MaKeHoach", r => new TrienKhai
            {
                MaKeHoach = r.GetInt32(0),
                MaCongViecGoc = r.GetInt32(1),
                MaDonViNhan = r.GetInt32(2)
            }),
            ReadList(conn, "SELECT MaViecNho, MaCongViec, MaDonVi, MaViecNhoCha, TenViecNho, NoiDung, BatDau, KetThuc, MaNguoiTao, TaoLuc FROM dbo.ViecNho ORDER BY MaViecNho", r => new ViecNho
            {
                MaViecNho = r.GetInt32(0),
                MaCongViec = r.GetInt32(1),
                MaDonVi = r.GetInt32(2),
                MaViecNhoCha = r.IsDBNull(3) ? null : r.GetInt32(3),
                TenViecNho = r.GetString(4),
                NoiDung = r.IsDBNull(5) ? string.Empty : r.GetString(5),
                BatDau = r.GetDateTime(6),
                KetThuc = r.GetDateTime(7),
                MaNguoiTao = r.GetInt32(8),
                TaoLuc = r.GetDateTime(9)
            }),
            ReadList(conn, "SELECT MaViecNho, MaQuanNhan, GiaoLuc FROM dbo.PhanCongCaNhan ORDER BY MaViecNho, MaQuanNhan", r => new PhanCongCaNhan
            {
                MaViecNho = r.GetInt32(0),
                MaQuanNhan = r.GetInt32(1),
                GiaoLuc = r.GetDateTime(2)
            }),
            ReadList(conn, "SELECT MaLichBan, MaQuanNhan, BatDau, KetThuc, LoaiBan, LyDo, MaNguoiNhap, NhapLuc FROM dbo.LichBan ORDER BY MaLichBan", r => new LichBan
            {
                MaLichBan = r.GetInt64(0),
                MaQuanNhan = r.GetInt32(1),
                BatDau = r.GetDateTime(2),
                KetThuc = r.GetDateTime(3),
                LoaiBan = r.GetString(4),
                LyDo = r.GetString(5),
                MaNguoiNhap = r.GetInt32(6),
                NhapLuc = r.GetDateTime(7)
            }),
            ReadList(conn, "SELECT MaHoSo, MaKeHoach, MaCongViec, MaNguoiTrinh, MaDonViNhanDau, TrinhLuc FROM dbo.HoSoDeXuat ORDER BY MaHoSo", r => new HoSoDeXuat
            {
                MaHoSo = r.GetInt64(0),
                MaKeHoach = r.IsDBNull(1) ? null : r.GetInt32(1),
                MaCongViec = r.IsDBNull(2) ? null : r.GetInt32(2),
                MaNguoiTrinh = r.GetInt32(3),
                MaDonViNhanDau = r.GetInt32(4),
                TrinhLuc = r.GetDateTime(5)
            }),
            ReadList(conn, "SELECT MaHoSo, SoBuoc, MaNguoiXuLy, MaDonViXuLy, HanhDong, MaDonViNhan, ThoiDiem, YKien FROM dbo.LichSuDuyet ORDER BY MaHoSo, SoBuoc", r => new LichSuDuyet
            {
                MaHoSo = r.GetInt64(0),
                SoBuoc = r.GetInt32(1),
                MaNguoiXuLy = r.GetInt32(2),
                MaDonViXuLy = r.GetInt32(3),
                HanhDong = r.GetString(4),
                MaDonViNhan = r.IsDBNull(5) ? null : r.GetInt32(5),
                ThoiDiem = r.GetDateTime(6),
                YKien = r.IsDBNull(7) ? string.Empty : r.GetString(7)
            }),
            ReadList(conn, "SELECT MaBaoCao, MaCongViec, MaDonVi, LanBaoCao, ThucTeLuc, KetQua, LyDo, NoiDung, MaNguoiNhap, NhapLuc FROM dbo.BaoCaoTapThe ORDER BY MaBaoCao", r => new BaoCaoTapThe
            {
                MaBaoCao = r.GetInt64(0),
                MaCongViec = r.GetInt32(1),
                MaDonVi = r.GetInt32(2),
                LanBaoCao = r.GetInt32(3),
                ThucTeLuc = r.GetDateTime(4),
                KetQua = r.GetString(5),
                LyDo = r.IsDBNull(6) ? string.Empty : r.GetString(6),
                NoiDung = r.IsDBNull(7) ? string.Empty : r.GetString(7),
                MaNguoiNhap = r.GetInt32(8),
                NhapLuc = r.GetDateTime(9)
            }),
            ReadList(conn, "SELECT MaBaoCao, MaQuanNhan, TrangThai, LyDo FROM dbo.ThamGiaThucTe ORDER BY MaBaoCao, MaQuanNhan", r => new ThamGiaThucTe
            {
                MaBaoCao = r.GetInt64(0),
                MaQuanNhan = r.GetInt32(1),
                TrangThai = r.GetString(2),
                LyDo = r.IsDBNull(3) ? string.Empty : r.GetString(3)
            }),
            ReadList(conn, "SELECT MaMuc, TenMuc FROM dbo.MucDanhGia ORDER BY MaMuc", r => new MucDanhGia
            {
                MaMuc = r.GetInt32(0),
                TenMuc = r.GetString(1)
            }),
            ReadList(conn, "SELECT MaDanhGia, MaBaoCao, MaDonViDanhGia, LanDanhGia, HoanThanh, MaMuc, LyDo, NhanXet, MaNguoiDanhGia, DanhGiaLuc FROM dbo.DanhGiaTapThe ORDER BY MaDanhGia", r => new DanhGiaTapThe
            {
                MaDanhGia = r.GetInt64(0),
                MaBaoCao = r.GetInt64(1),
                MaDonViDanhGia = r.GetInt32(2),
                LanDanhGia = r.GetInt32(3),
                HoanThanh = r.GetBoolean(4),
                MaMuc = r.IsDBNull(5) ? null : r.GetInt32(5),
                LyDo = r.IsDBNull(6) ? string.Empty : r.GetString(6),
                NhanXet = r.IsDBNull(7) ? string.Empty : r.GetString(7),
                MaNguoiDanhGia = r.GetInt32(8),
                DanhGiaLuc = r.GetDateTime(9)
            }),
            ReadList(conn, "SELECT MaNhanXet, MaBaoCao, MaQuanNhan, Loai, NoiDung, MaNguoiNhanXet, NhanXetLuc FROM dbo.NhanXetCaNhan ORDER BY MaNhanXet", r => new NhanXetCaNhan
            {
                MaNhanXet = r.GetInt64(0),
                MaBaoCao = r.GetInt64(1),
                MaQuanNhan = r.GetInt32(2),
                Loai = r.GetString(3),
                NoiDung = r.GetString(4),
                MaNguoiNhanXet = r.GetInt32(5),
                NhanXetLuc = r.GetDateTime(6)
            }),
            ReadList(conn, "SELECT MaBaoCaoCaNhan, MaViecNho, MaQuanNhan, LanBaoCao, KetQua, LyDo, NoiDung, ThucTeLuc, MaNguoiNhap, NhapLuc FROM dbo.BaoCaoCaNhan ORDER BY MaBaoCaoCaNhan", r => new BaoCaoCaNhan
            {
                MaBaoCaoCaNhan = r.GetInt64(0),
                MaViecNho = r.GetInt32(1),
                MaQuanNhan = r.GetInt32(2),
                LanBaoCao = r.GetInt32(3),
                KetQua = r.GetString(4),
                LyDo = r.IsDBNull(5) ? string.Empty : r.GetString(5),
                NoiDung = r.IsDBNull(6) ? string.Empty : r.GetString(6),
                ThucTeLuc = r.GetDateTime(7),
                MaNguoiNhap = r.GetInt32(8),
                NhapLuc = r.GetDateTime(9)
            }),
            ReadList(conn, "SELECT MaDanhGiaCaNhan, MaBaoCaoCaNhan, MaDonViDanhGia, LanDanhGia, HoanThanh, MaMuc, LyDo, NhanXet, MaNguoiDanhGia, DanhGiaLuc FROM dbo.DanhGiaCaNhan ORDER BY MaDanhGiaCaNhan", r => new DanhGiaCaNhan
            {
                MaDanhGiaCaNhan = r.GetInt64(0),
                MaBaoCaoCaNhan = r.GetInt64(1),
                MaDonViDanhGia = r.GetInt32(2),
                LanDanhGia = r.GetInt32(3),
                HoanThanh = r.GetBoolean(4),
                MaMuc = r.IsDBNull(5) ? null : r.GetInt32(5),
                LyDo = r.IsDBNull(6) ? string.Empty : r.GetString(6),
                NhanXet = r.IsDBNull(7) ? string.Empty : r.GetString(7),
                MaNguoiDanhGia = r.GetInt32(8),
                DanhGiaLuc = r.GetDateTime(9)
            }),
            ReadList(conn, "SELECT MaNhatKy, MaTaiKhoan, ThoiDiem, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet FROM dbo.NhatKyThaoTac ORDER BY MaNhatKy", r => new NhatKyThaoTac
            {
                MaNhatKy = r.GetInt64(0),
                MaTaiKhoan = r.IsDBNull(1) ? null : r.GetInt32(1),
                ThoiDiem = r.GetDateTime(2),
                LoaiThaoTac = r.GetString(3),
                DoiTuong = r.GetString(4),
                MaDoiTuong = r.GetString(5),
                ChiTiet = r.IsDBNull(6) ? string.Empty : r.GetString(6)
            }),
            ReadList(conn, "SELECT MaLan, MaTaiKhoan, Loai, BatDau, KetThuc, ThanhCong, ViTriTep, MaKiemTra FROM dbo.LichSuSaoLuu ORDER BY MaLan", r => new LichSuSaoLuu
            {
                MaLan = r.GetInt64(0),
                MaTaiKhoan = r.IsDBNull(1) ? null : r.GetInt32(1),
                Loai = r.GetString(2),
                BatDau = r.GetDateTime(3),
                KetThuc = r.IsDBNull(4) ? null : r.GetDateTime(4),
                ThanhCong = r.IsDBNull(5) ? null : r.GetBoolean(5),
                ViTriTep = r.GetString(6),
                MaKiemTra = r.IsDBNull(7) ? string.Empty : r.GetString(7)
            }),
            ReadListSafe(conn, "SELECT MaDeXuat, MaDonViDeXuat, MaNguoiDeXuat, MaDonViNhan, NoiDungDeXuat, ThoiDiemDeXuat, TrangThai, MaNguoiXuLy, ThoiDiemXuLy, YKienXuLy FROM dexuat.DeXuatKienNghi ORDER BY MaDeXuat", r => new DeXuatKienNghi
            {
                MaDeXuat = r.GetInt64(0),
                MaDonViDeXuat = r.GetInt32(1),
                MaNguoiDeXuat = r.GetInt32(2),
                MaDonViNhan = r.GetInt32(3),
                NoiDungDeXuat = r.GetString(4),
                ThoiDiemDeXuat = r.GetDateTime(5),
                TrangThai = r.GetString(6),
                MaNguoiXuLy = r.IsDBNull(7) ? null : r.GetInt32(7),
                ThoiDiemXuLy = r.IsDBNull(8) ? null : r.GetDateTime(8),
                YKienXuLy = r.IsDBNull(9) ? string.Empty : r.GetString(9)
            }),
            ReadListSafe(conn, "SELECT MaLichSu, MaDeXuat, SoBuoc, MaDonViXuLy, MaNguoiXuLy, HanhDong, ThoiDiem, YKien FROM dexuat.LichSuXuLyDeXuat ORDER BY MaLichSu", r => new LichSuXuLyDeXuat
            {
                MaLichSu = r.GetInt64(0),
                MaDeXuat = r.GetInt64(1),
                SoBuoc = r.GetInt32(2),
                MaDonViXuLy = r.GetInt32(3),
                MaNguoiXuLy = r.GetInt32(4),
                HanhDong = r.GetString(5),
                ThoiDiem = r.GetDateTime(6),
                YKien = r.IsDBNull(7) ? string.Empty : r.GetString(7)
            })
        );
    }

    private static List<T> ReadListSafe<T>(SqlConnection conn, string sql, Func<SqlDataReader, T> map)
    {
        try { return ReadList(conn, sql, map); }
        catch { return []; }
    }

    private static List<T> ReadList<T>(SqlConnection conn, string sql, Func<SqlDataReader, T> map)
    {
        using var cmd = new SqlCommand(sql, conn);
        using var reader = cmd.ExecuteReader();
        var list = new List<T>();
        while (reader.Read())
            list.Add(map(reader));
        return list;
    }

    public static (bool Ok, int ErrorNumber, string Message, Dictionary<string, object?> Outputs) ExecuteStoredProc(
        SqlConfig cfg,
        string procName,
        Action<SqlCommand> bindParams)
    {
        var outputs = new Dictionary<string, object?>(StringComparer.OrdinalIgnoreCase);
        try
        {
            using var conn = new SqlConnection(cfg.BuildConnectionString(master: false, pooling: true, connectTimeoutSeconds: 8));
            conn.Open();
            using var cmd = new SqlCommand(procName, conn)
            {
                CommandType = CommandType.StoredProcedure,
                CommandTimeout = 30
            };
            bindParams(cmd);
            cmd.ExecuteNonQuery();

            foreach (SqlParameter p in cmd.Parameters)
            {
                if (p.Direction is ParameterDirection.Output or ParameterDirection.InputOutput)
                    outputs[p.ParameterName] = p.Value == DBNull.Value ? null : p.Value;
            }
            return (true, 0, string.Empty, outputs);
        }
        catch (SqlException ex)
        {
            return (false, ex.Number, FormatSqlException(ex), outputs);
        }
        catch (Exception ex)
        {
            return (false, -1, ex.Message, outputs);
        }
    }

    public static (bool Ok, int ErrorNumber, string Message, long Id) ExecuteInTransaction(
        SqlConfig cfg,
        Func<SqlConnection, SqlTransaction, long> work)
    {
        try
        {
            using var conn = new SqlConnection(cfg.BuildConnectionString(master: false, pooling: true, connectTimeoutSeconds: 8));
            conn.Open();
            using var tx = conn.BeginTransaction();
            try
            {
                long id = work(conn, tx);
                tx.Commit();
                return (true, 0, string.Empty, id);
            }
            catch
            {
                try { tx.Rollback(); } catch { }
                throw;
            }
        }
        catch (SqlException ex)
        {
            return (false, ex.Number, FormatSqlException(ex), 0);
        }
        catch (Exception ex)
        {
            return (false, -1, ex.Message, 0);
        }
    }

    public static void InsertAuditLog(
        SqlConnection conn,
        SqlTransaction tx,
        int? maTaiKhoan,
        DateTime thoiDiem,
        string loaiThaoTac,
        string doiTuong,
        string maDoiTuong,
        string chiTiet)
    {
        using var cmd = new SqlCommand(
            @"INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, ThoiDiem, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
              VALUES (@tk, @td, @loai, @dt, @madt, @ct);",
            conn,
            tx);
        cmd.Parameters.AddWithValue("@tk", maTaiKhoan.HasValue ? maTaiKhoan.Value : DBNull.Value);
        cmd.Parameters.AddWithValue("@td", thoiDiem);
        cmd.Parameters.AddWithValue("@loai", loaiThaoTac);
        cmd.Parameters.AddWithValue("@dt", doiTuong);
        cmd.Parameters.AddWithValue("@madt", maDoiTuong);
        cmd.Parameters.AddWithValue("@ct", string.IsNullOrWhiteSpace(chiTiet) ? DBNull.Value : chiTiet.Trim());
        cmd.ExecuteNonQuery();
    }

    public static object ToDbNullable(string? text) =>
        string.IsNullOrWhiteSpace(text) ? DBNull.Value : text.Trim();

    public static string FormatSqlException(SqlException ex)
    {
        if (ex.Errors.Count > 0)
        {
            var err = ex.Errors[0];
            if (err.Number >= 50000)
                return err.Message;
            return err.Number switch
            {
                -2 => "Hết thời gian chờ kết nối SQL Server.",
                53 or 40 => "Không thể kết nối tới SQL Server. Kiểm tra máy chủ, cổng 1433 hoặc Docker container sql22.",
                2627 or 2601 => $"Dữ liệu bị trùng khóa duy nhất ({err.Message}).",
                547 => $"Vi phạm ràng buộc khóa ngoại hoặc giá trị hợp lệ ({err.Message}).",
                4060 => "Không mở được cơ sở dữ liệu đã cấu hình.",
                18456 => "Sai tài khoản hoặc mật khẩu đăng nhập SQL Server.",
                _ => $"SQL [{err.Number}]: {err.Message}"
            };
        }
        return ex.Message;
    }
}
