using System.Data;
using Microsoft.Data.SqlClient;
using QuanLyCongTac.Models;

namespace QuanLyCongTac.Data;

public sealed partial class MockRepository
{
    public SqlConfig CurrentSqlConfig { get; private set; } = SqlConfig.Load();
    public bool IsSqlConnected { get; private set; }
    public string SqlStatusMessage { get; private set; } = "Chưa kết nối SQL Server (chế độ dữ liệu cục bộ).";
    public event Action? SqlStatusChanged;

    public HashSet<int> VisibleDonViIds()
    {
        int dvId = CurrentDonViId;
        if (dvId <= 0) return DonVis.Select(d => d.MaDonVi).ToHashSet();
        return LayConChauDonVi(dvId, baoGomChinhNo: true).ToHashSet();
    }

    public bool IsDonViVisible(int maDonVi) => maDonVi > 0 && VisibleDonViIds().Contains(maDonVi);

    public bool IsKeHoachVisible(KeHoach? kh) => kh != null && IsDonViVisible(kh.MaDonViLap);

    public bool IsCongViecVisible(CongViec? cv)
    {
        if (cv == null) return false;
        var scope = VisibleDonViIds();
        if (scope.Contains(cv.MaDonViQuanLy)) return true;
        return PhanCongDonVis.Any(p => p.MaCongViec == cv.MaCongViec && scope.Contains(p.MaDonVi));
    }

    public bool IsHoSoVisible(HoSoDeXuat? hs)
    {
        if (hs == null) return false;
        var scope = VisibleDonViIds();
        if (scope.Contains(hs.MaDonViNhanDau)) return true;
        var st = TrangThaiHoSoCuaHoSo(hs.MaHoSo);
        if (st.MaDonViDangCho > 0 && scope.Contains(st.MaDonViDangCho)) return true;
        if (hs.MaKeHoach is int khId && FindKeHoach(khId) is { } kh && scope.Contains(kh.MaDonViLap)) return true;
        if (hs.MaCongViec is int cvId && FindCongViec(cvId) is { } cv && scope.Contains(cv.MaDonViQuanLy)) return true;
        return false;
    }

    public bool IsQuanNhanVisible(int maQuanNhan) => IsDonViVisible(DonViHienTaiCuaQuanNhan(maQuanNhan));

    public bool IsTaiKhoanVisible(TaiKhoan? tk) => tk != null && IsQuanNhanVisible(tk.MaQuanNhan);

    private DateTime CurrentSqlTimestamp() => SystemDate.Date + DateTime.Now.TimeOfDay;

    public OpResult TryConnectSql(SqlConfig? overrideConfig = null, bool autoInitIfMissing = false)
    {
        var cfg = (overrideConfig ?? CurrentSqlConfig).Clone();
        var check = SqlDatabaseService.TestConnection(cfg);
        if (!check.ServerReachable)
        {
            IsSqlConnected = false;
            SqlStatusMessage = check.Message;
            SqlStatusChanged?.Invoke();
            return OpResult.Fail(check.Message);
        }

        if (!check.HasDatabase || !check.HasSchema || check.AccountCount == 0)
        {
            if (!autoInitIfMissing)
            {
                IsSqlConnected = false;
                SqlStatusMessage = check.Message;
                SqlStatusChanged?.Invoke();
                return OpResult.Fail(check.Message);
            }

            var initRes = SqlDatabaseService.InitializeDatabase(cfg);
            if (!initRes.Ok)
            {
                IsSqlConnected = false;
                SqlStatusMessage = initRes.Message;
                SqlStatusChanged?.Invoke();
                return initRes;
            }
        }

        CurrentSqlConfig = cfg;
        IsSqlConnected = true;
        if (!ReloadFromSql(preserveSession: true, out string reloadErr))
        {
            IsSqlConnected = false;
            SqlStatusMessage = reloadErr;
            SqlStatusChanged?.Invoke();
            return OpResult.Fail(reloadErr);
        }

        SqlStatusMessage = $"SQL Server: {cfg.DisplayEndpoint}";
        SqlStatusChanged?.Invoke();
        SessionChanged?.Invoke();
        DataChanged?.Invoke();
        return OpResult.Success($"Đã kết nối SQL Server ({cfg.DisplayEndpoint}).");
    }

    public void DisconnectSql(bool resetToLocalSeed = false)
    {
        IsSqlConnected = false;
        SqlStatusMessage = "Chế độ cục bộ (ngắt kết nối SQL Server).";
        if (resetToLocalSeed)
            ResetDataLocal();
        SqlStatusChanged?.Invoke();
        SessionChanged?.Invoke();
        DataChanged?.Invoke();
    }

    public bool ReloadFromSql(bool preserveSession = true) => ReloadFromSql(preserveSession, out _);

    public bool ReloadFromSql(bool preserveSession, out string error)
    {
        error = string.Empty;
        if (!IsSqlConnected) return false;
        try
        {
            var snap = SqlDatabaseService.LoadSnapshot(CurrentSqlConfig);
            ApplySnapshot(snap, preserveSession);
            DataChanged?.Invoke();
            return true;
        }
        catch (SqlException ex)
        {
            error = SqlDatabaseService.FormatSqlException(ex);
            return false;
        }
        catch (Exception ex)
        {
            error = ex.Message;
            return false;
        }
    }

    private void ApplySnapshot(SqlDatabaseService.Snapshot snap, bool preserveSession)
    {
        int prevTkId = CurrentTaiKhoanId;

        ReplaceAll(CapBacs, snap.CapBacs);
        ReplaceAll(ChucVus, snap.ChucVus);
        ReplaceAll(DonVis, snap.DonVis);
        ReplaceAll(QuanNhans, snap.QuanNhans);
        ReplaceAll(QuaTrinhDonVis, snap.QuaTrinhDonVis);
        ReplaceAll(TaiKhoans, snap.TaiKhoans);
        ReplaceAll(ChucNangs, snap.ChucNangs);
        ReplaceAll(CapQuyens, snap.CapQuyens);
        ReplaceAll(KeHoachs, snap.KeHoachs);
        ReplaceAll(MauCongViecs, snap.MauCongViecs);
        ReplaceAll(LichDinhKys, snap.LichDinhKys);
        ReplaceAll(CongViecs, snap.CongViecs);
        ReplaceAll(PhanCongDonVis, snap.PhanCongDonVis);
        ReplaceAll(TrienKhais, snap.TrienKhais);
        ReplaceAll(ViecNhos, snap.ViecNhos);
        ReplaceAll(PhanCongCaNhans, snap.PhanCongCaNhans);
        ReplaceAll(LichBans, snap.LichBans);
        ReplaceAll(HoSoDeXuats, snap.HoSoDeXuats);
        ReplaceAll(LichSuDuyets, snap.LichSuDuyets);
        ReplaceAll(BaoCaoTapThes, snap.BaoCaoTapThes);
        ReplaceAll(ThamGiaThucTes, snap.ThamGiaThucTes);
        ReplaceAll(MucDanhGias, snap.MucDanhGias);
        ReplaceAll(DanhGiaTapThes, snap.DanhGiaTapThes);
        ReplaceAll(NhanXetCaNhans, snap.NhanXetCaNhans);
        ReplaceAll(BaoCaoCaNhans, snap.BaoCaoCaNhans);
        ReplaceAll(DanhGiaCaNhans, snap.DanhGiaCaNhans);
        ReplaceAll(NhatKys, snap.NhatKys);
        ReplaceAll(LichSuSaoLuus, snap.LichSuSaoLuus);

        _nextCapBacId = CapBacs.Count > 0 ? CapBacs.Max(x => x.MaCapBac) + 1 : 1;
        _nextChucVuId = ChucVus.Count > 0 ? ChucVus.Max(x => x.MaChucVu) + 1 : 1;
        _nextDonViId = DonVis.Count > 0 ? DonVis.Max(x => x.MaDonVi) + 1 : 1;
        _nextQuanNhanId = QuanNhans.Count > 0 ? QuanNhans.Max(x => x.MaQuanNhan) + 1 : 1;
        _nextTaiKhoanId = TaiKhoans.Count > 0 ? TaiKhoans.Max(x => x.MaTaiKhoan) + 1 : 1;
        _nextKeHoachId = KeHoachs.Count > 0 ? KeHoachs.Max(x => x.MaKeHoach) + 1 : 1;
        _nextMauId = MauCongViecs.Count > 0 ? MauCongViecs.Max(x => x.MaMau) + 1 : 1;
        _nextLichId = LichDinhKys.Count > 0 ? LichDinhKys.Max(x => x.MaLich) + 1 : 1;
        _nextCongViecId = CongViecs.Count > 0 ? CongViecs.Max(x => x.MaCongViec) + 1 : 1;
        _nextViecNhoId = ViecNhos.Count > 0 ? ViecNhos.Max(x => x.MaViecNho) + 1 : 1;
        _nextLichBanId = LichBans.Count > 0 ? LichBans.Max(x => x.MaLichBan) + 1 : 1;
        _nextHoSoId = HoSoDeXuats.Count > 0 ? HoSoDeXuats.Max(x => x.MaHoSo) + 1 : 1;
        _nextBaoCaoTTId = BaoCaoTapThes.Count > 0 ? BaoCaoTapThes.Max(x => x.MaBaoCao) + 1 : 1;
        _nextMucDanhGiaId = MucDanhGias.Count > 0 ? MucDanhGias.Max(x => x.MaMuc) + 1 : 1;
        _nextDanhGiaTTId = DanhGiaTapThes.Count > 0 ? DanhGiaTapThes.Max(x => x.MaDanhGia) + 1 : 1;
        _nextNhanXetCNId = NhanXetCaNhans.Count > 0 ? NhanXetCaNhans.Max(x => x.MaNhanXet) + 1 : 1;
        _nextBaoCaoCNId = BaoCaoCaNhans.Count > 0 ? BaoCaoCaNhans.Max(x => x.MaBaoCaoCaNhan) + 1 : 1;
        _nextDanhGiaCNId = DanhGiaCaNhans.Count > 0 ? DanhGiaCaNhans.Max(x => x.MaDanhGiaCaNhan) + 1 : 1;
        _nextNhatKyId = NhatKys.Count > 0 ? NhatKys.Max(x => x.MaNhatKy) + 1 : 1;
        _nextSaoLuuId = LichSuSaoLuus.Count > 0 ? LichSuSaoLuus.Max(x => x.MaLan) + 1 : 1;

        if (!preserveSession || FindTaiKhoan(prevTkId) == null)
        {
            var firstActive = TaiKhoans.FirstOrDefault(t => !t.Khoa) ?? TaiKhoans.FirstOrDefault();
            if (firstActive != null)
                CurrentTaiKhoanId = firstActive.MaTaiKhoan;
        }
        else
        {
            CurrentTaiKhoanId = prevTkId;
        }
    }

    private static void ReplaceAll<T>(List<T> target, List<T> source)
    {
        target.Clear();
        target.AddRange(source);
    }

    private OpResult RunSqlProc(string procName, Action<SqlCommand> bind, string successMsg, string? outputParamName = null)
    {
        var (ok, errNum, msg, outputs) = SqlDatabaseService.ExecuteStoredProc(CurrentSqlConfig, procName, bind);
        if (!ok)
            return OpResult.Fail(msg, softConflict: errNum == 51145);

        long createdId = 0;
        if (!string.IsNullOrEmpty(outputParamName) && outputs.TryGetValue(outputParamName, out object? rawVal) && rawVal != null)
            createdId = Convert.ToInt64(rawVal);

        if (!ReloadFromSql(preserveSession: true, out string reloadErr))
            return OpResult.Fail($"Thao tác thành công trên SQL Server nhưng đồng bộ lại dữ liệu thất bại: {reloadErr}");

        return OpResult.Success(successMsg, createdId);
    }

    private OpResult RunSqlTx(Func<SqlConnection, SqlTransaction, long> work, string successMsg, bool sessionChanged = false)
    {
        var (ok, _, msg, id) = SqlDatabaseService.ExecuteInTransaction(CurrentSqlConfig, work);
        if (!ok)
            return OpResult.Fail(msg);

        if (!ReloadFromSql(preserveSession: true, out string reloadErr))
            return OpResult.Fail($"Đã lưu SQL Server nhưng đồng bộ lại thất bại: {reloadErr}");

        if (sessionChanged)
            SessionChanged?.Invoke();

        return OpResult.Success(successMsg, id);
    }

    private OpResult SqlResetData()
    {
        var res = SqlDatabaseService.InitializeDatabase(CurrentSqlConfig);
        if (!res.Ok) return res;

        ReloadFromSql(preserveSession: false);
        SessionChanged?.Invoke();
        DataChanged?.Invoke();
        return OpResult.Success("Đã khôi phục toàn bộ dữ liệu gốc trên SQL Server.");
    }

    private OpResult SqlDangNhap(string tenDangNhap, string matKhau)
    {
        string user = tenDangNhap.Trim();
        int matchedId = 0;
        string matchedUser = string.Empty;

        var res = RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"SELECT t.MaTaiKhoan, t.TenDangNhap, t.MatKhauBam, t.Khoa, q.HoatDong
                  FROM dbo.TaiKhoan t
                  JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
                  WHERE LOWER(t.TenDangNhap) = LOWER(@u);",
                conn, tx);
            cmd.Parameters.AddWithValue("@u", user);

            using var reader = cmd.ExecuteReader();
            if (!reader.Read())
                throw new InvalidOperationException("Không tìm thấy tài khoản.");

            int tkId = reader.GetInt32(0);
            matchedUser = reader.GetString(1);
            string hash = reader.GetString(2);
            bool khoa = reader.GetBoolean(3);
            bool hoatDong = reader.GetBoolean(4);
            reader.Close();

            if (khoa) throw new InvalidOperationException("Tài khoản đã bị khóa.");
            if (hash != matKhau) throw new InvalidOperationException("Mật khẩu không chính xác.");
            if (!hoatDong) throw new InvalidOperationException("Quân nhân gắn với tài khoản đã ngừng hoạt động.");

            matchedId = tkId;
            SqlDatabaseService.InsertAuditLog(conn, tx, tkId, CurrentSqlTimestamp(), "DANG_NHAP", "TAI_KHOAN", tkId.ToString(), matchedUser);
            return tkId;
        }, "Đăng nhập thành công.");

        if (!res.Ok) return res;
        CurrentTaiKhoanId = matchedId;
        SessionChanged?.Invoke();
        DataChanged?.Invoke();
        return res;
    }

    private OpResult SqlDoiMatKhau(string matKhauCu, string matKhauMoi)
    {
        if (matKhauMoi.Trim().Length < 4)
            return OpResult.Fail("Mật khẩu mới phải có ít nhất 4 ký tự.");

        return RunSqlTx((conn, tx) =>
        {
            using var chk = new SqlCommand("SELECT MatKhauBam, TenDangNhap FROM dbo.TaiKhoan WHERE MaTaiKhoan = @id;", conn, tx);
            chk.Parameters.AddWithValue("@id", CurrentTaiKhoanId);
            using var rd = chk.ExecuteReader();
            if (!rd.Read()) throw new InvalidOperationException("Tài khoản không hợp lệ.");
            string current = rd.GetString(0);
            string username = rd.GetString(1);
            rd.Close();

            if (current != matKhauCu)
                throw new InvalidOperationException("Mật khẩu hiện tại không đúng.");

            using var upd = new SqlCommand("UPDATE dbo.TaiKhoan SET MatKhauBam = @m WHERE MaTaiKhoan = @id;", conn, tx);
            upd.Parameters.AddWithValue("@m", matKhauMoi);
            upd.Parameters.AddWithValue("@id", CurrentTaiKhoanId);
            upd.ExecuteNonQuery();

            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "DOI_MAT_KHAU", "TAI_KHOAN", CurrentTaiKhoanId.ToString(), username);
            return CurrentTaiKhoanId;
        }, "Đã cập nhật mật khẩu thành công trên SQL Server.");
    }

    private OpResult SqlThemKeHoach(KeHoach kh, (int MaCongViecGoc, int MaDonViNhan)? trienKhaiTu)
    {
        if (string.IsNullOrWhiteSpace(kh.SoKeHoach) || string.IsNullOrWhiteSpace(kh.TenKeHoach))
            return OpResult.Fail("Số kế hoạch và tên kế hoạch không được để trống.");
        if (kh.BatDau >= kh.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");
        if (trienKhaiTu.HasValue && trienKhaiTu.Value.MaDonViNhan != kh.MaDonViLap)
            return OpResult.Fail("Đơn vị lập kế hoạch triển khai phải trùng với đơn vị nhận phân công.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"INSERT INTO dbo.KeHoach (SoKeHoach, TenKeHoach, NoiDung, MaDonViLap, MaNguoiLap, BatDau, KetThuc, NhapLuc)
                  VALUES (@so, @ten, @nd, @dv, @nl, @bd, @kt, @nhap);
                  SELECT CONVERT(int, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@so", kh.SoKeHoach.Trim());
            cmd.Parameters.AddWithValue("@ten", kh.TenKeHoach.Trim());
            cmd.Parameters.AddWithValue("@nd", kh.NoiDung ?? string.Empty);
            cmd.Parameters.AddWithValue("@dv", kh.MaDonViLap);
            cmd.Parameters.AddWithValue("@nl", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@bd", kh.BatDau);
            cmd.Parameters.AddWithValue("@kt", kh.KetThuc);
            cmd.Parameters.AddWithValue("@nhap", CurrentSqlTimestamp());

            int newId = Convert.ToInt32(cmd.ExecuteScalar());

            if (trienKhaiTu.HasValue)
            {
                using var tkCmd = new SqlCommand(
                    "INSERT INTO dbo.TrienKhai (MaKeHoach, MaCongViecGoc, MaDonViNhan) VALUES (@kh, @cv, @dv);",
                    conn, tx);
                tkCmd.Parameters.AddWithValue("@kh", newId);
                tkCmd.Parameters.AddWithValue("@cv", trienKhaiTu.Value.MaCongViecGoc);
                tkCmd.Parameters.AddWithValue("@dv", trienKhaiTu.Value.MaDonViNhan);
                tkCmd.ExecuteNonQuery();
            }

            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "THEM_KE_HOACH", "KE_HOACH", newId.ToString(), kh.SoKeHoach.Trim());
            return newId;
        }, "Đã lập kế hoạch thành công.");
    }

    private OpResult SqlSuaKeHoach(KeHoach kh)
    {
        if (string.IsNullOrWhiteSpace(kh.SoKeHoach) || string.IsNullOrWhiteSpace(kh.TenKeHoach))
            return OpResult.Fail("Số kế hoạch và tên kế hoạch không được để trống.");
        if (kh.BatDau >= kh.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"UPDATE dbo.KeHoach
                  SET SoKeHoach = @so, TenKeHoach = @ten, NoiDung = @nd, MaDonViLap = @dv, BatDau = @bd, KetThuc = @kt
                  WHERE MaKeHoach = @id;",
                conn, tx);
            cmd.Parameters.AddWithValue("@id", kh.MaKeHoach);
            cmd.Parameters.AddWithValue("@so", kh.SoKeHoach.Trim());
            cmd.Parameters.AddWithValue("@ten", kh.TenKeHoach.Trim());
            cmd.Parameters.AddWithValue("@nd", kh.NoiDung ?? string.Empty);
            cmd.Parameters.AddWithValue("@dv", kh.MaDonViLap);
            cmd.Parameters.AddWithValue("@bd", kh.BatDau);
            cmd.Parameters.AddWithValue("@kt", kh.KetThuc);
            int affected = cmd.ExecuteNonQuery();
            if (affected == 0) throw new InvalidOperationException("Không tìm thấy kế hoạch.");

            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "SUA_KE_HOACH", "KE_HOACH", kh.MaKeHoach.ToString(), kh.SoKeHoach.Trim());
            return kh.MaKeHoach;
        }, "Đã cập nhật kế hoạch.");
    }

    private OpResult SqlXoaKeHoach(int maKeHoach)
    {
        if (IsKeHoachFrozen(maKeHoach))
            return OpResult.Fail("Kế hoạch đã trình hồ sơ, không được phép sửa hoặc xóa.");
        if (CongViecsCuaKeHoach(maKeHoach).Count > 0)
            return OpResult.Fail("Kế hoạch đang chứa công việc con. Vui lòng xóa công việc trước.");

        string soKh = FindKeHoach(maKeHoach)?.SoKeHoach ?? maKeHoach.ToString();
        return RunSqlTx((conn, tx) =>
        {
            using var delTk = new SqlCommand("DELETE FROM dbo.TrienKhai WHERE MaKeHoach = @id;", conn, tx);
            delTk.Parameters.AddWithValue("@id", maKeHoach);
            delTk.ExecuteNonQuery();

            using var delKh = new SqlCommand("DELETE FROM dbo.KeHoach WHERE MaKeHoach = @id;", conn, tx);
            delKh.Parameters.AddWithValue("@id", maKeHoach);
            int affected = delKh.ExecuteNonQuery();
            if (affected == 0) throw new InvalidOperationException("Không tìm thấy kế hoạch.");

            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "XOA_KE_HOACH", "KE_HOACH", maKeHoach.ToString(), soKh);
            return maKeHoach;
        }, "Đã xóa kế hoạch.");
    }

    private OpResult SqlThemCongViec(CongViec cv)
    {
        if (string.IsNullOrWhiteSpace(cv.SoCongViec) || string.IsNullOrWhiteSpace(cv.TenCongViec))
            return OpResult.Fail("Số công việc và tên công việc không được để trống.");
        if (cv.BatDau >= cv.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");

        DateTime? phatSinh = cv.Loai == "DOTXUAT" ? (cv.PhatSinhLuc ?? CurrentSqlTimestamp()) : null;
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"INSERT INTO dbo.CongViec
                  (SoCongViec, MaKeHoach, MaDonViQuanLy, TenCongViec, NoiDung, Loai, MaLich, NgayLich, CheDoDanhGia, BatDau, KetThuc, PhatSinhLuc, MaNguoiNhap, NhapLuc)
                  VALUES
                  (@so, @kh, @dv, @ten, @nd, @loai, @lich, @ngay, @cd, @bd, @kt, @ps, @nn, @nl);
                  SELECT CONVERT(int, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@so", cv.SoCongViec.Trim());
            cmd.Parameters.AddWithValue("@kh", cv.Loai == "KEHOACH" && cv.MaKeHoach.HasValue ? cv.MaKeHoach.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@dv", cv.MaDonViQuanLy);
            cmd.Parameters.AddWithValue("@ten", cv.TenCongViec.Trim());
            cmd.Parameters.AddWithValue("@nd", cv.NoiDung ?? string.Empty);
            cmd.Parameters.AddWithValue("@loai", cv.Loai);
            cmd.Parameters.AddWithValue("@lich", cv.Loai == "THUONGXUYEN" && cv.MaLich.HasValue ? cv.MaLich.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@ngay", cv.Loai == "THUONGXUYEN" && cv.NgayLich.HasValue ? cv.NgayLich.Value.Date : DBNull.Value);
            cmd.Parameters.AddWithValue("@cd", cv.CheDoDanhGia);
            cmd.Parameters.AddWithValue("@bd", cv.BatDau);
            cmd.Parameters.AddWithValue("@kt", cv.KetThuc);
            cmd.Parameters.AddWithValue("@ps", phatSinh.HasValue ? phatSinh.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@nn", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@nl", CurrentSqlTimestamp());

            int newId = Convert.ToInt32(cmd.ExecuteScalar());
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "THEM_CONG_VIEC", "CONG_VIEC", newId.ToString(), cv.SoCongViec.Trim());
            return newId;
        }, "Đã thêm công việc mới.");
    }

    private OpResult SqlSuaCongViec(CongViec cv)
    {
        if (string.IsNullOrWhiteSpace(cv.SoCongViec) || string.IsNullOrWhiteSpace(cv.TenCongViec))
            return OpResult.Fail("Số công việc và tên công việc không được để trống.");
        if (cv.BatDau >= cv.KetThuc)
            return OpResult.Fail("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"UPDATE dbo.CongViec
                  SET SoCongViec = @so,
                      TenCongViec = @ten,
                      NoiDung = @nd,
                      MaDonViQuanLy = @dv,
                      CheDoDanhGia = @cd,
                      BatDau = @bd,
                      KetThuc = @kt,
                      MaKeHoach = CASE WHEN Loai = 'KEHOACH' THEN @kh ELSE MaKeHoach END
                  WHERE MaCongViec = @id;",
                conn, tx);
            cmd.Parameters.AddWithValue("@id", cv.MaCongViec);
            cmd.Parameters.AddWithValue("@so", cv.SoCongViec.Trim());
            cmd.Parameters.AddWithValue("@ten", cv.TenCongViec.Trim());
            cmd.Parameters.AddWithValue("@nd", cv.NoiDung ?? string.Empty);
            cmd.Parameters.AddWithValue("@dv", cv.MaDonViQuanLy);
            cmd.Parameters.AddWithValue("@cd", cv.CheDoDanhGia);
            cmd.Parameters.AddWithValue("@bd", cv.BatDau);
            cmd.Parameters.AddWithValue("@kt", cv.KetThuc);
            cmd.Parameters.AddWithValue("@kh", cv.MaKeHoach.HasValue ? cv.MaKeHoach.Value : DBNull.Value);
            int affected = cmd.ExecuteNonQuery();
            if (affected == 0) throw new InvalidOperationException("Không tìm thấy công việc.");

            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "SUA_CONG_VIEC", "CONG_VIEC", cv.MaCongViec.ToString(), cv.SoCongViec.Trim());
            return cv.MaCongViec;
        }, "Đã cập nhật công việc.");
    }

    private OpResult SqlXoaCongViec(int maCongViec)
    {
        string soCv = FindCongViec(maCongViec)?.SoCongViec ?? maCongViec.ToString();
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand("DELETE FROM dbo.CongViec WHERE MaCongViec = @id;", conn, tx);
            cmd.Parameters.AddWithValue("@id", maCongViec);
            int affected = cmd.ExecuteNonQuery();
            if (affected == 0) throw new InvalidOperationException("Không tìm thấy công việc.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "XOA_CONG_VIEC", "CONG_VIEC", maCongViec.ToString(), soCv);
            return maCongViec;
        }, "Đã xóa công việc.");
    }

    private OpResult SqlThemMauCongViec(MauCongViec mau)
    {
        if (string.IsNullOrWhiteSpace(mau.TenMau) || string.IsNullOrWhiteSpace(mau.NoiDungMau))
            return OpResult.Fail("Tên mẫu và nội dung mẫu không được để trống.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"INSERT INTO dbo.MauCongViec (TenMau, NoiDungMau, CheDoDanhGia) VALUES (@ten, @nd, @cd);
                  SELECT CONVERT(int, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@ten", mau.TenMau.Trim());
            cmd.Parameters.AddWithValue("@nd", mau.NoiDungMau.Trim());
            cmd.Parameters.AddWithValue("@cd", mau.CheDoDanhGia);
            int newId = Convert.ToInt32(cmd.ExecuteScalar());
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "THEM_MAU", "MAU_CONG_VIEC", newId.ToString(), mau.TenMau.Trim());
            return newId;
        }, "Đã thêm mẫu công việc mới.");
    }

    private OpResult SqlSuaMauCongViec(MauCongViec mau)
    {
        if (string.IsNullOrWhiteSpace(mau.TenMau) || string.IsNullOrWhiteSpace(mau.NoiDungMau))
            return OpResult.Fail("Tên mẫu và nội dung mẫu không được để trống.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                "UPDATE dbo.MauCongViec SET TenMau = @ten, NoiDungMau = @nd, CheDoDanhGia = @cd WHERE MaMau = @id;",
                conn, tx);
            cmd.Parameters.AddWithValue("@id", mau.MaMau);
            cmd.Parameters.AddWithValue("@ten", mau.TenMau.Trim());
            cmd.Parameters.AddWithValue("@nd", mau.NoiDungMau.Trim());
            cmd.Parameters.AddWithValue("@cd", mau.CheDoDanhGia);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy mẫu công việc.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "SUA_MAU", "MAU_CONG_VIEC", mau.MaMau.ToString(), mau.TenMau.Trim());
            return mau.MaMau;
        }, "Đã cập nhật mẫu công việc.");
    }

    private OpResult SqlXoaMauCongViec(int maMau)
    {
        string ten = FindMauCongViec(maMau)?.TenMau ?? maMau.ToString();
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand("DELETE FROM dbo.MauCongViec WHERE MaMau = @id;", conn, tx);
            cmd.Parameters.AddWithValue("@id", maMau);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy mẫu công việc.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "XOA_MAU", "MAU_CONG_VIEC", maMau.ToString(), ten);
            return maMau;
        }, "Đã xóa mẫu công việc.");
    }

    private OpResult SqlThemLichDinhKy(LichDinhKy lich)
    {
        if (lich.GioBatDau >= lich.GioKetThuc)
            return OpResult.Fail("Giờ bắt đầu phải nhỏ hơn giờ kết thúc.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"INSERT INTO dbo.LichDinhKy (MaMau, MaDonVi, ThuTrongTuan, GioBatDau, GioKetThuc, TuNgay, DenNgay, HoatDong)
                  VALUES (@mau, @dv, @thu, @gbd, @gkt, @tn, @dn, @hd);
                  SELECT CONVERT(int, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@mau", lich.MaMau);
            cmd.Parameters.AddWithValue("@dv", lich.MaDonVi);
            cmd.Parameters.AddWithValue("@thu", (byte)lich.ThuTrongTuan);
            cmd.Parameters.Add("@gbd", SqlDbType.Time).Value = lich.GioBatDau;
            cmd.Parameters.Add("@gkt", SqlDbType.Time).Value = lich.GioKetThuc;
            cmd.Parameters.Add("@tn", SqlDbType.Date).Value = lich.TuNgay.Date;
            cmd.Parameters.Add("@dn", SqlDbType.Date).Value = lich.DenNgay.HasValue ? lich.DenNgay.Value.Date : DBNull.Value;
            cmd.Parameters.AddWithValue("@hd", lich.HoatDong);
            int newId = Convert.ToInt32(cmd.ExecuteScalar());
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "THEM_LICH", "LICH_DINH_KY", newId.ToString(), $"DV={lich.MaDonVi} | Thu={lich.ThuTrongTuan}");
            return newId;
        }, "Đã thêm lịch định kỳ.");
    }

    private OpResult SqlSuaLichDinhKy(LichDinhKy lich)
    {
        if (lich.GioBatDau >= lich.GioKetThuc)
            return OpResult.Fail("Giờ bắt đầu phải nhỏ hơn giờ kết thúc.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"UPDATE dbo.LichDinhKy
                  SET MaMau = @mau, MaDonVi = @dv, ThuTrongTuan = @thu, GioBatDau = @gbd, GioKetThuc = @gkt,
                      TuNgay = @tn, DenNgay = @dn, HoatDong = @hd
                  WHERE MaLich = @id;",
                conn, tx);
            cmd.Parameters.AddWithValue("@id", lich.MaLich);
            cmd.Parameters.AddWithValue("@mau", lich.MaMau);
            cmd.Parameters.AddWithValue("@dv", lich.MaDonVi);
            cmd.Parameters.AddWithValue("@thu", (byte)lich.ThuTrongTuan);
            cmd.Parameters.Add("@gbd", SqlDbType.Time).Value = lich.GioBatDau;
            cmd.Parameters.Add("@gkt", SqlDbType.Time).Value = lich.GioKetThuc;
            cmd.Parameters.Add("@tn", SqlDbType.Date).Value = lich.TuNgay.Date;
            cmd.Parameters.Add("@dn", SqlDbType.Date).Value = lich.DenNgay.HasValue ? lich.DenNgay.Value.Date : DBNull.Value;
            cmd.Parameters.AddWithValue("@hd", lich.HoatDong);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy lịch định kỳ.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "SUA_LICH", "LICH_DINH_KY", lich.MaLich.ToString(), "Cập nhật lịch");
            return lich.MaLich;
        }, "Đã cập nhật lịch định kỳ.");
    }

    private OpResult SqlDaoTrangThaiLichDinhKy(int maLich)
    {
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                "UPDATE dbo.LichDinhKy SET HoatDong = CASE WHEN HoatDong = 1 THEN 0 ELSE 1 END OUTPUT inserted.HoatDong WHERE MaLich = @id;",
                conn, tx);
            cmd.Parameters.AddWithValue("@id", maLich);
            object? res = cmd.ExecuteScalar();
            if (res == null || res == DBNull.Value) throw new InvalidOperationException("Không tìm thấy lịch định kỳ.");
            bool active = Convert.ToBoolean(res);
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "TRANG_THAI_LICH", "LICH_DINH_KY", maLich.ToString(), active ? "Đang hoạt động" : "Ngừng hoạt động");
            return maLich;
        }, "");
    }

    private OpResult SqlSinhCongViecDinhKy(DateTime tuNgay, DateTime denNgay, int? maDonVi, bool tuDongGiaoDonVi, out int soViecTaoRaOut)
    {
        soViecTaoRaOut = 0;
        var res = RunSqlProc("dbo.spSinhCongViecDinhKy", cmd =>
        {
            cmd.Parameters.Add("@TuNgay", SqlDbType.Date).Value = tuNgay.Date;
            cmd.Parameters.Add("@DenNgay", SqlDbType.Date).Value = denNgay.Date;
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@MaDonVi", maDonVi.HasValue ? maDonVi.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@TuDongGiaoDonVi", tuDongGiaoDonVi);
            cmd.Parameters.Add("@SoViecTaoRa", SqlDbType.Int).Direction = ParameterDirection.Output;
        }, "Đã sinh công việc thường xuyên từ SQL Server.", "@SoViecTaoRa");

        if (res.Ok)
        {
            soViecTaoRaOut = (int)res.CreatedId;
            res.Message = $"Đã sinh {soViecTaoRaOut} công việc thường xuyên.";
        }
        return res;
    }

    private OpResult SqlPhanCongDonVi(int maCongViec, int maDonVi, string vaiTro, string noiDungPhanViec, int? maNguoiPhuTrach, int? maDonViGiao)
    {
        return RunSqlProc("dbo.spPhanCongDonVi", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaCongViec", maCongViec);
            cmd.Parameters.AddWithValue("@MaDonVi", maDonVi);
            cmd.Parameters.AddWithValue("@VaiTro", vaiTro);
            cmd.Parameters.AddWithValue("@NoiDungPhanViec", noiDungPhanViec.Trim());
            cmd.Parameters.AddWithValue("@MaNguoiPhuTrach", maNguoiPhuTrach.HasValue ? maNguoiPhuTrach.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@MaDonViGiao", maDonViGiao.HasValue ? maDonViGiao.Value : DBNull.Value);
        }, "Đã phân công đơn vị thành công.");
    }

    private OpResult SqlSuaPhanCongDonVi(int maCongViec, int maDonVi, string noiDungPhanViec, int? maNguoiPhuTrach)
    {
        if (string.IsNullOrWhiteSpace(noiDungPhanViec))
            return OpResult.Fail("Nội dung phân việc không được để trống.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                "UPDATE dbo.PhanCongDonVi SET NoiDungPhanViec = @nd, MaNguoiPhuTrach = @pt WHERE MaCongViec = @cv AND MaDonVi = @dv;",
                conn, tx);
            cmd.Parameters.AddWithValue("@cv", maCongViec);
            cmd.Parameters.AddWithValue("@dv", maDonVi);
            cmd.Parameters.AddWithValue("@nd", noiDungPhanViec.Trim());
            cmd.Parameters.AddWithValue("@pt", maNguoiPhuTrach.HasValue ? maNguoiPhuTrach.Value : DBNull.Value);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy bản ghi phân công đơn vị.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "SUA_PHAN_CONG_DV", "PHAN_CONG_DON_VI", $"{maCongViec}:{maDonVi}", noiDungPhanViec.Trim());
            return 0;
        }, "Đã cập nhật nội dung phân công.");
    }

    private OpResult SqlXoaPhanCongDonVi(int maCongViec, int maDonVi)
    {
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand("DELETE FROM dbo.PhanCongDonVi WHERE MaCongViec = @cv AND MaDonVi = @dv;", conn, tx);
            cmd.Parameters.AddWithValue("@cv", maCongViec);
            cmd.Parameters.AddWithValue("@dv", maDonVi);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy phân công đơn vị.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "XOA_PHAN_CONG_DV", "PHAN_CONG_DON_VI", $"{maCongViec}:{maDonVi}", "Xóa phân công");
            return 0;
        }, "Đã xóa phân công đơn vị.");
    }

    private OpResult SqlChiaViecNho(ViecNho vn)
    {
        return RunSqlProc("dbo.spChiaViecNho", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaCongViec", vn.MaCongViec);
            cmd.Parameters.AddWithValue("@MaDonVi", vn.MaDonVi);
            cmd.Parameters.AddWithValue("@MaViecNhoCha", vn.MaViecNhoCha.HasValue ? vn.MaViecNhoCha.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@TenViecNho", vn.TenViecNho.Trim());
            cmd.Parameters.AddWithValue("@NoiDung", vn.NoiDung.Trim());
            cmd.Parameters.AddWithValue("@BatDau", vn.BatDau);
            cmd.Parameters.AddWithValue("@KetThuc", vn.KetThuc);
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.Add("@MaViecNhoOut", SqlDbType.Int).Direction = ParameterDirection.Output;
        }, "Đã chia việc nhỏ thành công.", "@MaViecNhoOut");
    }

    private OpResult SqlPhanCongCaNhan(int maViecNho, int maQuanNhan, bool choPhepXungDotMem)
    {
        return RunSqlProc("dbo.spPhanCongCaNhan", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaViecNho", maViecNho);
            cmd.Parameters.AddWithValue("@MaQuanNhan", maQuanNhan);
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@ChoPhepXungDotMem", choPhepXungDotMem);
        }, "Đã phân công cá nhân thành công.");
    }

    private OpResult SqlXoaPhanCongCaNhan(int maViecNho, int maQuanNhan)
    {
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand("DELETE FROM dbo.PhanCongCaNhan WHERE MaViecNho = @vn AND MaQuanNhan = @qn;", conn, tx);
            cmd.Parameters.AddWithValue("@vn", maViecNho);
            cmd.Parameters.AddWithValue("@qn", maQuanNhan);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy phân công cá nhân.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "GO_PHAN_CONG_CN", "PHAN_CONG_CA_NHAN", $"{maViecNho}:{maQuanNhan}", "Gỡ phân công");
            return 0;
        }, "Đã gỡ phân công cá nhân.");
    }

    private OpResult SqlThemLichBan(LichBan lb)
    {
        return RunSqlProc("dbo.spThemLichBan", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaQuanNhan", lb.MaQuanNhan);
            cmd.Parameters.AddWithValue("@BatDau", lb.BatDau);
            cmd.Parameters.AddWithValue("@KetThuc", lb.KetThuc);
            cmd.Parameters.AddWithValue("@LoaiBan", lb.LoaiBan);
            cmd.Parameters.AddWithValue("@LyDo", lb.LyDo.Trim());
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.Add("@MaLichBanOut", SqlDbType.BigInt).Direction = ParameterDirection.Output;
        }, "Đã ghi nhận lịch bận quân nhân.", "@MaLichBanOut");
    }

    private OpResult SqlXoaLichBan(long maLichBan)
    {
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand("DELETE FROM dbo.LichBan WHERE MaLichBan = @id;", conn, tx);
            cmd.Parameters.AddWithValue("@id", maLichBan);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy lịch bận.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "XOA_LICH_BAN", "LICH_BAN", maLichBan.ToString(), "Xóa lịch bận");
            return maLichBan;
        }, "Đã xóa lịch bận.");
    }

    private OpResult SqlTrinhHoSo(int? maKeHoach, int? maCongViec, int maDonViNhanDau)
    {
        return RunSqlProc("dbo.spTrinhHoSo", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaKeHoach", maKeHoach.HasValue ? maKeHoach.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@MaCongViec", maCongViec.HasValue ? maCongViec.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@MaNguoiTrinh", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@MaDonViNhanDau", maDonViNhanDau);
            cmd.Parameters.Add("@MaHoSoOut", SqlDbType.BigInt).Direction = ParameterDirection.Output;
        }, "Đã trình hồ sơ đề xuất phê duyệt.", "@MaHoSoOut");
    }

    private OpResult SqlXuLyHoSo(long maHoSo, int maDonViXuLy, string hanhDong, int? maDonViNhan, string yKien)
    {
        return RunSqlProc("dbo.spXuLyHoSo", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaHoSo", maHoSo);
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@MaDonViXuLy", maDonViXuLy);
            cmd.Parameters.AddWithValue("@HanhDong", hanhDong);
            cmd.Parameters.AddWithValue("@MaDonViNhan", maDonViNhan.HasValue ? maDonViNhan.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@YKien", SqlDatabaseService.ToDbNullable(yKien));
        }, "Đã ghi nhận xử lý hồ sơ.");
    }

    private OpResult SqlNopBaoCaoTapThe(int maCongViec, int maDonVi, DateTime thucTeLuc, string ketQua, string lyDo, string noiDung)
    {
        return RunSqlProc("dbo.spNopBaoCaoTapThe", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaCongViec", maCongViec);
            cmd.Parameters.AddWithValue("@MaDonVi", maDonVi);
            cmd.Parameters.AddWithValue("@ThucTeLuc", thucTeLuc);
            cmd.Parameters.AddWithValue("@KetQua", ketQua);
            cmd.Parameters.AddWithValue("@LyDo", SqlDatabaseService.ToDbNullable(lyDo));
            cmd.Parameters.AddWithValue("@NoiDung", SqlDatabaseService.ToDbNullable(noiDung));
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.Add("@MaBaoCaoOut", SqlDbType.BigInt).Direction = ParameterDirection.Output;
        }, "Đã nộp báo cáo tập thể.", "@MaBaoCaoOut");
    }

    private OpResult SqlGhiNhanThamGiaThucTe(long maBaoCao, int maQuanNhan, string trangThai, string lyDo)
    {
        return RunSqlProc("dbo.spGhiNhanThamGiaThucTe", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaBaoCao", maBaoCao);
            cmd.Parameters.AddWithValue("@MaQuanNhan", maQuanNhan);
            cmd.Parameters.AddWithValue("@TrangThai", trangThai);
            cmd.Parameters.AddWithValue("@LyDo", trangThai == "COMAT" ? DBNull.Value : SqlDatabaseService.ToDbNullable(lyDo));
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
        }, "Đã ghi nhận tham gia thực tế.");
    }

    private OpResult SqlThemNhanXetCaNhan(long maBaoCao, int maQuanNhan, string loai, string noiDung)
    {
        if (string.IsNullOrWhiteSpace(noiDung))
            return OpResult.Fail("Nội dung nhận xét không được để trống.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"INSERT INTO dbo.NhanXetCaNhan (MaBaoCao, MaQuanNhan, Loai, NoiDung, MaNguoiNhanXet, NhanXetLuc)
                  VALUES (@bc, @qn, @loai, @nd, @nx, @luc);
                  SELECT CONVERT(bigint, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@bc", maBaoCao);
            cmd.Parameters.AddWithValue("@qn", maQuanNhan);
            cmd.Parameters.AddWithValue("@loai", loai);
            cmd.Parameters.AddWithValue("@nd", noiDung.Trim());
            cmd.Parameters.AddWithValue("@nx", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@luc", CurrentSqlTimestamp());
            long id = Convert.ToInt64(cmd.ExecuteScalar());
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "NHAN_XET_CN", "NHAN_XET_CA_NHAN", $"{maBaoCao}:{maQuanNhan}", loai);
            return id;
        }, "Đã thêm nhận xét cá nhân.");
    }

    private OpResult SqlDanhGiaTapThe(long maBaoCao, int maDonViDanhGia, bool hoanThanh, int? maMuc, string lyDo, string nhanXet)
    {
        if (hoanThanh && !string.IsNullOrWhiteSpace(lyDo))
            return OpResult.Fail("Đánh giá Hoàn thành không được kèm lý do không hoàn thành.");
        if (!hoanThanh && (maMuc.HasValue || string.IsNullOrWhiteSpace(lyDo)))
            return OpResult.Fail("Đánh giá Không hoàn thành không chọn mức đánh giá và bắt buộc phải nhập lý do.");

        return RunSqlProc("dbo.spDanhGiaTapThe", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaBaoCao", maBaoCao);
            cmd.Parameters.AddWithValue("@MaDonViDanhGia", maDonViDanhGia);
            cmd.Parameters.AddWithValue("@HoanThanh", hoanThanh);
            cmd.Parameters.AddWithValue("@MaMuc", hoanThanh && maMuc.HasValue ? maMuc.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@LyDo", hoanThanh ? DBNull.Value : SqlDatabaseService.ToDbNullable(lyDo));
            cmd.Parameters.AddWithValue("@NhanXet", SqlDatabaseService.ToDbNullable(nhanXet));
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.Add("@MaDanhGiaOut", SqlDbType.BigInt).Direction = ParameterDirection.Output;
        }, "Đã ghi nhận đánh giá tập thể.", "@MaDanhGiaOut");
    }

    private OpResult SqlNopBaoCaoCaNhan(int maViecNho, int maQuanNhan, DateTime thucTeLuc, string ketQua, string lyDo, string noiDung)
    {
        return RunSqlProc("dbo.spNopBaoCaoCaNhan", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaViecNho", maViecNho);
            cmd.Parameters.AddWithValue("@MaQuanNhan", maQuanNhan);
            cmd.Parameters.AddWithValue("@ThucTeLuc", thucTeLuc);
            cmd.Parameters.AddWithValue("@KetQua", ketQua);
            cmd.Parameters.AddWithValue("@LyDo", ketQua == "KHONG_HOAN_THANH" ? SqlDatabaseService.ToDbNullable(lyDo) : DBNull.Value);
            cmd.Parameters.AddWithValue("@NoiDung", SqlDatabaseService.ToDbNullable(noiDung));
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.Add("@MaBaoCaoCaNhanOut", SqlDbType.BigInt).Direction = ParameterDirection.Output;
        }, "Đã nộp báo cáo cá nhân.", "@MaBaoCaoCaNhanOut");
    }

    private OpResult SqlDanhGiaCaNhan(long maBaoCaoCaNhan, int maDonViDanhGia, bool hoanThanh, int? maMuc, string lyDo, string nhanXet)
    {
        if (hoanThanh && !string.IsNullOrWhiteSpace(lyDo))
            return OpResult.Fail("Đánh giá Hoàn thành không được kèm lý do không hoàn thành.");
        if (!hoanThanh && (maMuc.HasValue || string.IsNullOrWhiteSpace(lyDo)))
            return OpResult.Fail("Đánh giá Không hoàn thành không chọn mức và bắt buộc phải nhập lý do.");

        return RunSqlProc("dbo.spDanhGiaCaNhan", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaBaoCaoCaNhan", maBaoCaoCaNhan);
            cmd.Parameters.AddWithValue("@MaDonViDanhGia", maDonViDanhGia);
            cmd.Parameters.AddWithValue("@HoanThanh", hoanThanh);
            cmd.Parameters.AddWithValue("@MaMuc", hoanThanh && maMuc.HasValue ? maMuc.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@LyDo", hoanThanh ? DBNull.Value : SqlDatabaseService.ToDbNullable(lyDo));
            cmd.Parameters.AddWithValue("@NhanXet", SqlDatabaseService.ToDbNullable(nhanXet));
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.Add("@MaDanhGiaCaNhanOut", SqlDbType.BigInt).Direction = ParameterDirection.Output;
        }, "Đã ghi nhận đánh giá cá nhân.", "@MaDanhGiaCaNhanOut");
    }

    private OpResult SqlThemDonVi(DonVi dv)
    {
        if (string.IsNullOrWhiteSpace(dv.KyHieu) || string.IsNullOrWhiteSpace(dv.TenDonVi))
            return OpResult.Fail("Ký hiệu và tên đơn vị không được để trống.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"INSERT INTO dbo.DonVi (KyHieu, TenDonVi, CapDonVi, MaDonViCha, HoatDong)
                  VALUES (@kh, @ten, @cap, @cha, @hd);
                  SELECT CONVERT(int, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@kh", dv.KyHieu.Trim());
            cmd.Parameters.AddWithValue("@ten", dv.TenDonVi.Trim());
            cmd.Parameters.AddWithValue("@cap", dv.CapDonVi);
            cmd.Parameters.AddWithValue("@cha", dv.MaDonViCha.HasValue ? dv.MaDonViCha.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@hd", dv.HoatDong);
            int id = Convert.ToInt32(cmd.ExecuteScalar());
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "THEM_DON_VI", "DON_VI", id.ToString(), dv.KyHieu.Trim());
            return id;
        }, "Đã thêm đơn vị mới.");
    }

    private OpResult SqlSuaDonVi(DonVi dv)
    {
        if (string.IsNullOrWhiteSpace(dv.KyHieu) || string.IsNullOrWhiteSpace(dv.TenDonVi))
            return OpResult.Fail("Ký hiệu và tên đơn vị không được để trống.");
        if (dv.MaDonViCha is int chaId)
        {
            if (chaId == dv.MaDonVi) return OpResult.Fail("Đơn vị không thể tự làm đơn vị cha của chính mình.");
            if (LayConChauDonVi(dv.MaDonVi, true).Contains(chaId)) return OpResult.Fail("Cây đơn vị không được tạo chu trình.");
        }

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                "UPDATE dbo.DonVi SET KyHieu = @kh, TenDonVi = @ten, CapDonVi = @cap, MaDonViCha = @cha, HoatDong = @hd WHERE MaDonVi = @id;",
                conn, tx);
            cmd.Parameters.AddWithValue("@id", dv.MaDonVi);
            cmd.Parameters.AddWithValue("@kh", dv.KyHieu.Trim());
            cmd.Parameters.AddWithValue("@ten", dv.TenDonVi.Trim());
            cmd.Parameters.AddWithValue("@cap", dv.CapDonVi);
            cmd.Parameters.AddWithValue("@cha", dv.MaDonViCha.HasValue ? dv.MaDonViCha.Value : DBNull.Value);
            cmd.Parameters.AddWithValue("@hd", dv.HoatDong);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy đơn vị.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "SUA_DON_VI", "DON_VI", dv.MaDonVi.ToString(), dv.KyHieu.Trim());
            return dv.MaDonVi;
        }, "Đã cập nhật thông tin đơn vị.");
    }

    private OpResult SqlDaoTrangThaiDonVi(int maDonVi)
    {
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                "UPDATE dbo.DonVi SET HoatDong = CASE WHEN HoatDong = 1 THEN 0 ELSE 1 END OUTPUT inserted.HoatDong WHERE MaDonVi = @id;",
                conn, tx);
            cmd.Parameters.AddWithValue("@id", maDonVi);
            object? res = cmd.ExecuteScalar();
            if (res == null || res == DBNull.Value) throw new InvalidOperationException("Không tìm thấy đơn vị.");
            bool active = Convert.ToBoolean(res);
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "TRANG_THAI_DV", "DON_VI", maDonVi.ToString(), active ? "Hoạt động" : "Ngừng hoạt động");
            return maDonVi;
        }, "");
    }

    private OpResult SqlThemQuanNhan(QuanNhan qn, int maDonViBanDau, DateTime tuLuc)
    {
        if (string.IsNullOrWhiteSpace(qn.SoHieu) || string.IsNullOrWhiteSpace(qn.HoTen))
            return OpResult.Fail("Số hiệu và họ tên quân nhân không được để trống.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"INSERT INTO dbo.QuanNhan (SoHieu, HoTen, MaCapBac, MaChucVu, HoatDong)
                  VALUES (@sh, @ht, @cb, @cv, 1);
                  SELECT CONVERT(int, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@sh", qn.SoHieu.Trim());
            cmd.Parameters.AddWithValue("@ht", qn.HoTen.Trim());
            cmd.Parameters.AddWithValue("@cb", qn.MaCapBac);
            cmd.Parameters.AddWithValue("@cv", qn.MaChucVu);
            int qnId = Convert.ToInt32(cmd.ExecuteScalar());

            using var qtCmd = new SqlCommand(
                "INSERT INTO dbo.QuaTrinhDonVi (MaQuanNhan, TuLuc, MaDonVi, DenLuc) VALUES (@qn, @tu, @dv, NULL);",
                conn, tx);
            qtCmd.Parameters.AddWithValue("@qn", qnId);
            qtCmd.Parameters.AddWithValue("@tu", tuLuc);
            qtCmd.Parameters.AddWithValue("@dv", maDonViBanDau);
            qtCmd.ExecuteNonQuery();

            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "THEM_QUAN_NHAN", "QUAN_NHAN", qnId.ToString(), qn.SoHieu.Trim());
            return qnId;
        }, "Đã thêm quân nhân mới.");
    }

    private OpResult SqlDieuChuyenQuanNhan(int maQuanNhan, int maDonViMoi, DateTime thoiDiem)
    {
        return RunSqlTx((conn, tx) =>
        {
            using var curCmd = new SqlCommand(
                "SELECT MaDonVi, TuLuc FROM dbo.QuaTrinhDonVi WHERE MaQuanNhan = @qn AND DenLuc IS NULL;",
                conn, tx);
            curCmd.Parameters.AddWithValue("@qn", maQuanNhan);
            using var rd = curCmd.ExecuteReader();
            if (rd.Read())
            {
                int curDv = rd.GetInt32(0);
                DateTime tuLuc = rd.GetDateTime(1);
                rd.Close();

                if (tuLuc >= thoiDiem)
                    throw new InvalidOperationException($"Thời điểm điều chuyển phải lớn hơn thời điểm bắt đầu ở đơn vị cũ ({tuLuc:dd/MM/yyyy HH:mm}).");
                if (curDv == maDonViMoi)
                    throw new InvalidOperationException("Quân nhân hiện đang thuộc đơn vị này.");

                using var closeCmd = new SqlCommand(
                    "UPDATE dbo.QuaTrinhDonVi SET DenLuc = @den WHERE MaQuanNhan = @qn AND DenLuc IS NULL;",
                    conn, tx);
                closeCmd.Parameters.AddWithValue("@den", thoiDiem);
                closeCmd.Parameters.AddWithValue("@qn", maQuanNhan);
                closeCmd.ExecuteNonQuery();
            }
            else
            {
                rd.Close();
            }

            using var insCmd = new SqlCommand(
                "INSERT INTO dbo.QuaTrinhDonVi (MaQuanNhan, TuLuc, MaDonVi, DenLuc) VALUES (@qn, @tu, @dv, NULL);",
                conn, tx);
            insCmd.Parameters.AddWithValue("@qn", maQuanNhan);
            insCmd.Parameters.AddWithValue("@tu", thoiDiem);
            insCmd.Parameters.AddWithValue("@dv", maDonViMoi);
            insCmd.ExecuteNonQuery();

            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "DIEU_CHUYEN_DV", "QUAN_NHAN", maQuanNhan.ToString(), TenDonViDayDu(maDonViMoi));
            return maQuanNhan;
        }, "Đã cập nhật quá trình công tác đơn vị.");
    }

    private OpResult SqlInsertSimpleCatalog(string table, string col, string auditAction, string auditObj, string emptyMsg, string value)
    {
        string t = value.Trim();
        if (t.Length == 0) return OpResult.Fail(emptyMsg);

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                $"INSERT INTO dbo.{table} ({col}) VALUES (@v); SELECT CONVERT(int, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@v", t);
            int id = Convert.ToInt32(cmd.ExecuteScalar());
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), auditAction, auditObj, id.ToString(), t);
            return id;
        }, "");
    }

    private OpResult SqlThemTaiKhoan(int maQuanNhan, string tenDangNhap, string matKhau)
    {
        string u = tenDangNhap.Trim();
        if (u.Length == 0 || matKhau.Length == 0)
            return OpResult.Fail("Tên đăng nhập và mật khẩu không được để trống.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                @"INSERT INTO dbo.TaiKhoan (MaQuanNhan, TenDangNhap, MatKhauBam, Khoa) VALUES (@qn, @u, @p, 0);
                  SELECT CONVERT(int, SCOPE_IDENTITY());",
                conn, tx);
            cmd.Parameters.AddWithValue("@qn", maQuanNhan);
            cmd.Parameters.AddWithValue("@u", u);
            cmd.Parameters.AddWithValue("@p", matKhau);
            int id = Convert.ToInt32(cmd.ExecuteScalar());
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "THEM_TAI_KHOAN", "TAI_KHOAN", id.ToString(), u);
            return id;
        }, "Đã tạo tài khoản mới.");
    }

    private OpResult SqlDaoKhoaTaiKhoan(int maTaiKhoan)
    {
        if (maTaiKhoan == CurrentTaiKhoanId)
            return OpResult.Fail("Không thể tự khóa tài khoản đang đăng nhập.");

        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                "UPDATE dbo.TaiKhoan SET Khoa = CASE WHEN Khoa = 1 THEN 0 ELSE 1 END OUTPUT inserted.Khoa WHERE MaTaiKhoan = @id;",
                conn, tx);
            cmd.Parameters.AddWithValue("@id", maTaiKhoan);
            object? res = cmd.ExecuteScalar();
            if (res == null || res == DBNull.Value) throw new InvalidOperationException("Không tìm thấy tài khoản.");
            bool locked = Convert.ToBoolean(res);
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "KHOA_TAI_KHOAN", "TAI_KHOAN", maTaiKhoan.ToString(), locked ? "Khóa" : "Mở khóa");
            return maTaiKhoan;
        }, "");
    }

    private OpResult SqlCapQuyen(CapQuyen cq)
    {
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                "INSERT INTO dbo.CapQuyen (MaTaiKhoan, MaChucNang, MaDonViPhamVi, BaoGomCapDuoi) VALUES (@tk, @cn, @dv, @bd);",
                conn, tx);
            cmd.Parameters.AddWithValue("@tk", cq.MaTaiKhoan);
            cmd.Parameters.AddWithValue("@cn", cq.MaChucNang);
            cmd.Parameters.AddWithValue("@dv", cq.MaDonViPhamVi);
            cmd.Parameters.AddWithValue("@bd", cq.BaoGomCapDuoi);
            cmd.ExecuteNonQuery();
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "CAP_QUYEN", "CAP_QUYEN", $"{cq.MaTaiKhoan}:{cq.MaChucNang}:{cq.MaDonViPhamVi}", cq.BaoGomCapDuoi ? "Bao gồm cấp dưới" : "Chỉ đơn vị này");
            return 0;
        }, "Đã cấp quyền thành công.");
    }

    private OpResult SqlThuHoiQuyen(int maTaiKhoan, string maChucNang, int maDonViPhamVi)
    {
        return RunSqlTx((conn, tx) =>
        {
            using var cmd = new SqlCommand(
                "DELETE FROM dbo.CapQuyen WHERE MaTaiKhoan = @tk AND MaChucNang = @cn AND MaDonViPhamVi = @dv;",
                conn, tx);
            cmd.Parameters.AddWithValue("@tk", maTaiKhoan);
            cmd.Parameters.AddWithValue("@cn", maChucNang);
            cmd.Parameters.AddWithValue("@dv", maDonViPhamVi);
            if (cmd.ExecuteNonQuery() == 0) throw new InvalidOperationException("Không tìm thấy phân quyền cần thu hồi.");
            SqlDatabaseService.InsertAuditLog(conn, tx, CurrentTaiKhoanId, CurrentSqlTimestamp(), "THU_HOI_QUYEN", "CAP_QUYEN", $"{maTaiKhoan}:{maChucNang}:{maDonViPhamVi}", "Thu hồi quyền");
            return 0;
        }, "");
    }

    private OpResult SqlGhiNhanSaoLuu(string loai, DateTime batDau, DateTime ketThuc, bool thanhCong, string viTriTep, string maKiemTra)
    {
        return RunSqlProc("dbo.spGhiNhanSaoLuu", cmd =>
        {
            cmd.Parameters.AddWithValue("@MaTaiKhoan", CurrentTaiKhoanId);
            cmd.Parameters.AddWithValue("@Loai", loai);
            cmd.Parameters.AddWithValue("@BatDau", batDau);
            cmd.Parameters.AddWithValue("@KetThuc", ketThuc);
            cmd.Parameters.AddWithValue("@ThanhCong", thanhCong);
            cmd.Parameters.AddWithValue("@ViTriTep", viTriTep.Trim());
            cmd.Parameters.AddWithValue("@MaKiemTra", SqlDatabaseService.ToDbNullable(maKiemTra));
            cmd.Parameters.Add("@MaLanOut", SqlDbType.BigInt).Direction = ParameterDirection.Output;
        }, "Đã ghi nhận lịch sử sao lưu.", "@MaLanOut");
    }
}
