SET NOCOUNT ON;
SET XACT_ABORT ON;
GO

USE [QLKeHoachCongTac];
GO

IF NOT EXISTS (SELECT 1 FROM dbo.TaiKhoan WHERE TenDangNhap = N'tieudoan1')
BEGIN
BEGIN TRY
    BEGIN TRAN;

    DECLARE @dvD1   int = (SELECT MaDonVi FROM dbo.DonVi WHERE KyHieu = N'd1');
    DECLARE @dvC157 int = (SELECT MaDonVi FROM dbo.DonVi WHERE KyHieu = N'c157');
    DECLARE @dvC158 int = (SELECT MaDonVi FROM dbo.DonVi WHERE KyHieu = N'c158');
    DECLARE @dvC159 int = (SELECT MaDonVi FROM dbo.DonVi WHERE KyHieu = N'c159');
    DECLARE @dvC160 int = (SELECT MaDonVi FROM dbo.DonVi WHERE KyHieu = N'c160');
    DECLARE @dvCCLC int = (SELECT MaDonVi FROM dbo.DonVi WHERE KyHieu = N'cCLC');

    DECLARE @cbThuongTa int = (SELECT MaCapBac FROM dbo.CapBac WHERE TenCapBac = N'Thượng tá');
    DECLARE @cbTrungTa  int = (SELECT MaCapBac FROM dbo.CapBac WHERE TenCapBac = N'Trung tá');
    DECLARE @cbThieuTa  int = (SELECT MaCapBac FROM dbo.CapBac WHERE TenCapBac = N'Thiếu tá');
    DECLARE @cbDaiUy    int = (SELECT MaCapBac FROM dbo.CapBac WHERE TenCapBac = N'Đại úy');

    DECLARE @cvTDT      int = (SELECT MaChucVu FROM dbo.ChucVu WHERE TenChucVu = N'Tiểu đoàn trưởng');
    DECLARE @cvPTDT     int = (SELECT MaChucVu FROM dbo.ChucVu WHERE TenChucVu = N'Phó Tiểu đoàn trưởng');
    DECLARE @cvDDT      int = (SELECT MaChucVu FROM dbo.ChucVu WHERE TenChucVu = N'Đại đội trưởng');

    DECLARE @mucXS      int = (SELECT MaMuc FROM dbo.MucDanhGia WHERE TenMuc = N'Xuất sắc');

    /* 1. Can bo chi huy va qua trinh cong tac */
    INSERT INTO dbo.QuanNhan (SoHieu, HoTen, MaCapBac, MaChucVu, HoatDong) VALUES
        (N'CB-001', N'Nguyễn Văn Hùng', @cbTrungTa, @cvTDT,  1),
        (N'CB-002', N'Trần Quốc Bảo',   @cbThieuTa, @cvPTDT, 1),
        (N'CB-003', N'Lê Minh Tuấn',    @cbDaiUy,   @cvDDT,  1),
        (N'CB-004', N'Phạm Đức Long',   @cbDaiUy,   @cvDDT,  1),
        (N'CB-005', N'Hoàng Thanh Sơn', @cbDaiUy,   @cvDDT,  1),
        (N'CB-006', N'Vũ Văn Nam',      @cbDaiUy,   @cvDDT,  1),
        (N'CB-007', N'Đỗ Quang Minh',   @cbDaiUy,   @cvDDT,  1);

    DECLARE @qnCB1 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'CB-001');
    DECLARE @qnCB2 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'CB-002');
    DECLARE @qnCB3 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'CB-003');
    DECLARE @qnCB4 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'CB-004');
    DECLARE @qnCB5 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'CB-005');
    DECLARE @qnCB6 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'CB-006');
    DECLARE @qnCB7 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'CB-007');

    INSERT INTO dbo.QuaTrinhDonVi (MaQuanNhan, TuLuc, MaDonVi, DenLuc) VALUES
        (@qnCB1, '2024-01-01 00:00:00', @dvD1,   NULL),
        (@qnCB2, '2024-01-01 00:00:00', @dvD1,   NULL),
        (@qnCB3, '2024-01-01 00:00:00', @dvC157, NULL),
        (@qnCB4, '2024-01-01 00:00:00', @dvC158, NULL),
        (@qnCB5, '2024-01-01 00:00:00', @dvC159, NULL),
        (@qnCB6, '2024-01-01 00:00:00', @dvC160, NULL),
        (@qnCB7, '2024-01-01 00:00:00', @dvCCLC, NULL);

    /* 2. Tai khoan dang nhap */
    INSERT INTO dbo.TaiKhoan (MaQuanNhan, TenDangNhap, MatKhauBam, Khoa) VALUES
        (@qnCB1, N'tieudoan1', N'123456', 0),
        (@qnCB2, N'canbo.d1',  N'123456', 0),
        (@qnCB3, N'daidoi157', N'123456', 0),
        (@qnCB4, N'daidoi158', N'123456', 0),
        (@qnCB5, N'daidoi159', N'123456', 0),
        (@qnCB6, N'daidoi160', N'123456', 0),
        (@qnCB7, N'daidoiclc', N'123456', 0);

    DECLARE @tkD1   int = (SELECT MaTaiKhoan FROM dbo.TaiKhoan WHERE TenDangNhap = N'tieudoan1');
    DECLARE @tkKH   int = (SELECT MaTaiKhoan FROM dbo.TaiKhoan WHERE TenDangNhap = N'canbo.d1');
    DECLARE @tkC157 int = (SELECT MaTaiKhoan FROM dbo.TaiKhoan WHERE TenDangNhap = N'daidoi157');
    DECLARE @tkC158 int = (SELECT MaTaiKhoan FROM dbo.TaiKhoan WHERE TenDangNhap = N'daidoi158');
    DECLARE @tkC159 int = (SELECT MaTaiKhoan FROM dbo.TaiKhoan WHERE TenDangNhap = N'daidoi159');
    DECLARE @tkC160 int = (SELECT MaTaiKhoan FROM dbo.TaiKhoan WHERE TenDangNhap = N'daidoi160');
    DECLARE @tkCCLC int = (SELECT MaTaiKhoan FROM dbo.TaiKhoan WHERE TenDangNhap = N'daidoiclc');

    INSERT INTO dbo.CapQuyen (MaTaiKhoan, MaChucNang, MaDonViPhamVi, BaoGomCapDuoi)
    SELECT @tkD1, MaChucNang, @dvD1, 1 FROM dbo.ChucNang;

    INSERT INTO dbo.CapQuyen (MaTaiKhoan, MaChucNang, MaDonViPhamVi, BaoGomCapDuoi)
    SELECT @tkKH, MaChucNang, @dvD1, 1 FROM dbo.ChucNang
    WHERE MaChucNang NOT IN ('QUAN_TRI_SAO_LUU', 'QUAN_TRI_TAI_KHOAN', 'QUAN_TRI_PHAN_QUYEN');

    INSERT INTO dbo.CapQuyen (MaTaiKhoan, MaChucNang, MaDonViPhamVi, BaoGomCapDuoi)
    SELECT x.tk, c.fn, x.dv, CASE WHEN c.fn = 'XU_LY_HO_SO' THEN 0 ELSE 1 END
    FROM (VALUES
        (@tkC157, @dvC157),
        (@tkC158, @dvC158),
        (@tkC159, @dvC159),
        (@tkC160, @dvC160),
        (@tkCCLC, @dvCCLC)
    ) x(tk, dv)
    CROSS JOIN (VALUES
        ('TRINH_HO_SO'), ('XU_LY_HO_SO'), ('SINH_LICH_DINH_KY'), ('PHAN_CONG'),
        ('NOP_BAO_CAO'), ('DANH_GIA'), ('QUAN_LY_DON_VI'), ('QUAN_LY_QUAN_SO')
    ) c(fn);

    /* 3. Mau cong viec va Lich dinh ky */
    INSERT INTO dbo.MauCongViec (TenMau, NoiDungMau, CheDoDanhGia) VALUES
        (N'Sinh hoạt tuần', N'Tổ chức sinh hoạt, đánh giá kết quả tuần, triển khai nhiệm vụ tuần tới.', 'CHATLUONG'),
        (N'Vệ sinh doanh trại', N'Tổng dọn vệ sinh khu vực ở, khuôn viên, hành lang, nhà ăn.', 'XACNHAN'),
        (N'Kiểm tra nội vụ', N'Kiểm tra trật tự nội vụ, vệ sinh, sắp xếp quân tư trang.', 'CHATLUONG'),
        (N'Trực ban, trực nhật', N'Tổ chức lực lượng trực ban, trực nhật theo phân công.', 'XACNHAN'),
        (N'Kiểm tra quản trị trang bị', N'Kiểm tra, thống kê, bảo quản quân trang, quân dụng.', 'CHATLUONG'),
        (N'Sinh hoạt chính trị', N'Tổ chức sinh hoạt chính trị, quán triệt chỉ thị, nghị quyết.', 'CHATLUONG'),
        (N'Vệ sinh khu vực', N'Vệ sinh khu vực giảng đường, sân bãi và khu sinh hoạt chung.', 'XACNHAN');

    DECLARE @m1 int = (SELECT MaMau FROM dbo.MauCongViec WHERE TenMau = N'Sinh hoạt tuần');
    DECLARE @m2 int = (SELECT MaMau FROM dbo.MauCongViec WHERE TenMau = N'Vệ sinh doanh trại');
    DECLARE @m3 int = (SELECT MaMau FROM dbo.MauCongViec WHERE TenMau = N'Kiểm tra nội vụ');
    DECLARE @m4 int = (SELECT MaMau FROM dbo.MauCongViec WHERE TenMau = N'Trực ban, trực nhật');
    DECLARE @m5 int = (SELECT MaMau FROM dbo.MauCongViec WHERE TenMau = N'Kiểm tra quản trị trang bị');
    DECLARE @m7 int = (SELECT MaMau FROM dbo.MauCongViec WHERE TenMau = N'Vệ sinh khu vực');

    INSERT INTO dbo.LichDinhKy (MaMau, MaDonVi, ThuTrongTuan, GioBatDau, GioKetThuc, TuNgay, DenNgay, HoatDong) VALUES
        (@m1, @dvD1,   1, '19:00:00', '20:30:00', '2026-12-01', '2026-12-31', 1),
        (@m2, @dvC157, 2, '16:30:00', '17:30:00', '2026-12-01', '2026-12-31', 1),
        (@m3, @dvC158, 4, '20:00:00', '21:00:00', '2026-12-03', '2026-12-31', 1),
        (@m7, @dvC159, 5, '16:30:00', '17:30:00', '2026-12-04', '2026-12-25', 1),
        (@m4, @dvC160, 6, '08:00:00', '10:00:00', '2026-12-06', '2026-12-27', 1),
        (@m5, @dvCCLC, 3, '20:00:00', '21:00:00', '2026-12-02', '2026-12-30', 1);

    DECLARE @l2 int = (SELECT MaLich FROM dbo.LichDinhKy WHERE MaMau = @m2 AND MaDonVi = @dvC157);
    DECLARE @l4 int = (SELECT MaLich FROM dbo.LichDinhKy WHERE MaMau = @m7 AND MaDonVi = @dvC159);

    /* 4. Ke hoach & Cong viec (insert truoc HoSoDeXuat de khong vuong trigger dong bang) */
    INSERT INTO dbo.KeHoach (SoKeHoach, TenKeHoach, NoiDung, MaDonViLap, MaNguoiLap, BatDau, KetThuc, NhapLuc) VALUES
        (N'KH-12/001', N'Kế hoạch công tác tháng 12/2026', N'Triển khai toàn diện nhiệm vụ quản lý, học tập, rèn luyện tháng 12/2026 của Tiểu đoàn 1.', @dvD1, @tkKH, '2026-12-01 07:00:00', '2026-12-31 17:30:00', '2026-12-01 08:00:00'),
        (N'KH-12/002', N'Kế hoạch sinh hoạt tuần 1 (30/11 - 06/12/2026)', N'Tổ chức sinh hoạt rút kinh nghiệm tuần đầu tháng 12 và phổ biến lịch công tác tuần tới.', @dvD1, @tkKH, '2026-11-30 19:00:00', '2026-12-06 21:00:00', '2026-12-01 08:30:00'),
        (N'KH-12/003', N'Kế hoạch vệ sinh doanh trại tháng 12/2026', N'Phân công các đại đội tổng dọn vệ sinh doanh trại, cảnh quan môi trường.', @dvD1, @tkKH, '2026-12-01 07:00:00', '2026-12-31 17:00:00', '2026-12-03 09:00:00'),
        (N'KH-12/004', N'Kế hoạch kiểm tra nội vụ tháng 12/2026', N'Kiểm tra trật tự nội vụ vệ sinh tại các phòng ở và giảng đường.', @dvC158, @tkC158, '2026-12-01 07:00:00', '2026-12-31 21:00:00', '2026-12-03 14:00:00'),
        (N'KH-12/005', N'Kế hoạch huấn luyện điều lệnh tuần 2', N'Huấn luyện điều lệnh đội ngũ cho các lớp chuyên ngành thuộc Đại đội 157.', @dvC157, @tkC157, '2026-12-07 14:00:00', '2026-12-13 17:00:00', '2026-12-05 10:00:00'),
        (N'KH-12/006', N'Kế hoạch trực ban, trực nhật tháng 12/2026', N'Bố trí lịch trực ban nội vụ Tiểu đoàn và trực nhật các Đại đội.', @dvD1, @tkKH, '2026-12-01 06:00:00', '2026-12-31 22:00:00', '2026-12-05 15:00:00'),
        (N'KH-12/007', N'Kế hoạch công tác thi đua, khen thưởng', N'Bình xét thi đua, khen thưởng tổng kết cuối học kỳ I năm học 2026-2027.', @dvD1, @tkKH, '2026-12-10 08:00:00', '2026-12-31 17:00:00', '2026-12-08 09:00:00');

    DECLARE @kh1 int = (SELECT MaKeHoach FROM dbo.KeHoach WHERE SoKeHoach = N'KH-12/001');
    DECLARE @kh2 int = (SELECT MaKeHoach FROM dbo.KeHoach WHERE SoKeHoach = N'KH-12/002');
    DECLARE @kh3 int = (SELECT MaKeHoach FROM dbo.KeHoach WHERE SoKeHoach = N'KH-12/003');
    DECLARE @kh5 int = (SELECT MaKeHoach FROM dbo.KeHoach WHERE SoKeHoach = N'KH-12/005');
    DECLARE @kh6 int = (SELECT MaKeHoach FROM dbo.KeHoach WHERE SoKeHoach = N'KH-12/006');
    DECLARE @kh7 int = (SELECT MaKeHoach FROM dbo.KeHoach WHERE SoKeHoach = N'KH-12/007');

    INSERT INTO dbo.CongViec (SoCongViec, MaKeHoach, MaDonViQuanLy, TenCongViec, NoiDung, Loai, MaLich, NgayLich, CheDoDanhGia, BatDau, KetThuc, PhatSinhLuc, MaNguoiNhap, NhapLuc) VALUES
        (N'CV-12/001', @kh2,  @dvD1,   N'Sinh hoạt tuần', N'Sinh hoạt giao ban đánh giá kết quả thực hiện nhiệm vụ tuần 1 tháng 12.', 'KEHOACH', NULL, NULL, 'CHATLUONG', '2026-11-30 19:00:00', '2026-12-06 20:30:00', NULL, @tkKH, '2026-12-01 08:30:00'),
        (N'CV-12/002', NULL,  @dvC157, N'Vệ sinh doanh trại (01/12/2026)', N'Tổng dọn vệ sinh khu vực ở, khuôn viên, hành lang, nhà ăn.', 'THUONGXUYEN', @l2, '2026-12-01', 'XACNHAN', '2026-12-01 16:30:00', '2026-12-01 17:30:00', NULL, @tkD1, '2026-12-01 09:00:00'),
        (N'CV-12/003', @kh3,  @dvC158, N'Kiểm tra nội vụ', N'Kiểm tra nền nếp chính quy, sắp xếp nội vụ tại khu nhà ở Đại đội 158.', 'KEHOACH', NULL, NULL, 'CHATLUONG', '2026-12-05 08:00:00', '2026-12-05 11:30:00', NULL, @tkD1, '2026-12-03 09:15:00'),
        (N'CV-12/004', NULL,  @dvC159, N'Vệ sinh khu vực (04/12/2026)', N'Vệ sinh khu vực giảng đường, sân bãi và khu sinh hoạt chung.', 'THUONGXUYEN', @l4, '2026-12-04', 'XACNHAN', '2026-12-04 16:30:00', '2026-12-04 17:30:00', NULL, @tkD1, '2026-12-04 08:00:00'),
        (N'CV-12/005', @kh6,  @dvC160, N'Trực ban, trực nhật tháng 12', N'Duy trì nghiêm chế độ trực ban, trực nhật bảo đảm an toàn đơn vị.', 'KEHOACH', NULL, NULL, 'XACNHAN', '2026-12-06 07:00:00', '2026-12-06 21:00:00', NULL, @tkKH, '2026-12-05 15:20:00'),
        (N'CV-12/006', @kh1,  @dvCCLC, N'Kiểm tra quản trị trang bị', N'Kiểm tra, rà soát sổ sách, quân trang, trang bị học tập Đại đội Chất lượng cao.', 'KEHOACH', NULL, NULL, 'CHATLUONG', '2026-12-04 14:00:00', '2026-12-04 17:00:00', NULL, @tkKH, '2026-12-01 10:00:00'),
        (N'CV-12/007', @kh7,  @dvD1,   N'Sinh hoạt chính trị, tư tưởng', N'Tổ chức sinh hoạt chính trị, tổng kết phong trào thi đua quyết thắng.', 'KEHOACH', NULL, NULL, 'CHATLUONG', '2026-12-12 19:00:00', '2026-12-12 21:00:00', NULL, @tkD1, '2026-12-08 09:30:00'),
        (N'CV-12/008', NULL,  @dvD1,   N'Bảo đảm phục vụ đoàn kiểm tra Học viện', N'Nhiệm vụ đột xuất đón và phục vụ đoàn công tác Học viện kiểm tra Tiểu đoàn.', 'DOTXUAT', NULL, NULL, 'CHATLUONG', '2026-12-11 08:00:00', '2026-12-11 11:30:00', '2026-12-09 15:00:00', @tkD1, '2026-12-09 15:05:00'),
        (N'CV-12/009', @kh5,  @dvC157, N'Luyện tập điều lệnh đội ngũ từng người', N'Tổ chức luyện tập điều lệnh đội ngũ theo phân đội.', 'KEHOACH', NULL, NULL, 'CHATLUONG', '2026-12-08 14:00:00', '2026-12-10 17:00:00', NULL, @tkC157, '2026-12-05 10:30:00'),
        (N'CV-12/010', NULL,  @dvC160, N'Khắc phục sự cố đường truyền phòng máy', N'Phối hợp kiểm tra, khôi phục đường truyền mạng học tập tại giảng đường.', 'DOTXUAT', NULL, NULL, 'XACNHAN', '2026-12-10 13:30:00', '2026-12-10 17:00:00', '2026-12-10 07:15:00', @tkD1, '2026-12-10 07:20:00');

    DECLARE @cv1 int = (SELECT MaCongViec FROM dbo.CongViec WHERE SoCongViec = N'CV-12/001');
    DECLARE @cv2 int = (SELECT MaCongViec FROM dbo.CongViec WHERE SoCongViec = N'CV-12/002');
    DECLARE @cv5 int = (SELECT MaCongViec FROM dbo.CongViec WHERE SoCongViec = N'CV-12/005');
    DECLARE @cv6 int = (SELECT MaCongViec FROM dbo.CongViec WHERE SoCongViec = N'CV-12/006');
    DECLARE @cv8 int = (SELECT MaCongViec FROM dbo.CongViec WHERE SoCongViec = N'CV-12/008');

    /* 5. Ho so de xuat va Lich su duyet */
    INSERT INTO dbo.HoSoDeXuat (MaKeHoach, MaCongViec, MaNguoiTrinh, MaDonViNhanDau, TrinhLuc) VALUES
        (@kh1, NULL, @tkKH, @dvD1, '2026-12-01 08:15:00'),
        (@kh2, NULL, @tkKH, @dvD1, '2026-12-01 08:45:00'),
        (@kh3, NULL, @tkKH, @dvD1, '2026-12-03 09:30:00'),
        (@kh6, NULL, @tkKH, @dvD1, '2026-12-05 15:30:00'),
        (@kh7, NULL, @tkKH, @dvD1, '2026-12-08 10:00:00'),
        (NULL, @cv8, @tkKH, @dvD1, '2026-12-09 15:15:00');

    DECLARE @hs1 bigint = (SELECT MaHoSo FROM dbo.HoSoDeXuat WHERE MaKeHoach = @kh1);
    DECLARE @hs2 bigint = (SELECT MaHoSo FROM dbo.HoSoDeXuat WHERE MaKeHoach = @kh2);
    DECLARE @hs3 bigint = (SELECT MaHoSo FROM dbo.HoSoDeXuat WHERE MaKeHoach = @kh3);
    DECLARE @hs4 bigint = (SELECT MaHoSo FROM dbo.HoSoDeXuat WHERE MaKeHoach = @kh6);
    DECLARE @hs6 bigint = (SELECT MaHoSo FROM dbo.HoSoDeXuat WHERE MaCongViec = @cv8);

    INSERT INTO dbo.LichSuDuyet (MaHoSo, SoBuoc, MaNguoiXuLy, MaDonViXuLy, HanhDong, MaDonViNhan, ThoiDiem, YKien) VALUES
        (@hs1, 1, @tkD1, @dvD1, 'TIEPNHAN', NULL, '2026-12-01 08:30:00', N'Tiếp nhận kế hoạch công tác tháng 12/2026.'),
        (@hs1, 2, @tkD1, @dvD1, 'DUYET',    NULL, '2026-12-01 09:00:00', N'Phê duyệt triển khai thực hiện trong toàn Tiểu đoàn.'),
        (@hs2, 1, @tkD1, @dvD1, 'TIEPNHAN', NULL, '2026-12-01 08:50:00', N'Tiếp nhận hồ sơ.'),
        (@hs2, 2, @tkD1, @dvD1, 'DUYET',    NULL, '2026-12-01 09:10:00', N'Đồng ý tổ chức sinh hoạt tuần.'),
        (@hs3, 1, @tkD1, @dvD1, 'TIEPNHAN', NULL, '2026-12-03 10:00:00', N'Đang rà soát chỉ tiêu phân công các đại đội.'),
        (@hs4, 1, @tkD1, @dvD1, 'DUYET',    NULL, '2026-12-05 16:00:00', N'Phê duyệt lịch trực ban, trực nhật.'),
        (@hs6, 1, @tkD1, @dvD1, 'TIEPNHAN', NULL, '2026-12-09 15:20:00', N'Tiếp nhận nhiệm vụ đột xuất.'),
        (@hs6, 2, @tkD1, @dvD1, 'DUYET',    NULL, '2026-12-09 15:30:00', N'Phê duyệt triển khai khẩn.');

    /* 6. Phan cong don vi (CHUTRI cung hoac truoc PHOIHOP) */
    INSERT INTO dbo.PhanCongDonVi (MaCongViec, MaDonVi, VaiTro, MaDonViGiao, NoiDungPhanViec, MaNguoiPhuTrach, GiaoLuc) VALUES
        (@cv1, @dvD1,   'CHUTRI',  @dvD1,   N'Chủ trì tổ chức sinh hoạt tuần chung toàn Tiểu đoàn.', @qnCB1, '2026-12-01 09:15:00'),
        (@cv1, @dvC160, 'PHOIHOP', @dvD1,   N'Chuẩn bị hội trường, âm thanh và báo cáo sĩ số đại đội.', @qnCB6, '2026-12-01 09:20:00'),
        (@cv2, @dvC157, 'CHUTRI',  @dvC157, N'Tổ chức tổng dọn vệ sinh khu nhà ở và sân Đại đội 157.', @qnCB3, '2026-12-01 09:10:00'),
        (@cv6, @dvCCLC, 'CHUTRI',  @dvD1,   N'Chủ trì kiểm kê quân trang, trang bị học tập tại Đại đội Chất lượng cao.', @qnCB7, '2026-12-01 10:30:00'),
        (@cv5, @dvC160, 'CHUTRI',  @dvD1,   N'Tổ chức trực ban nội vụ theo ca trực quy định.', @qnCB6, '2026-12-05 16:15:00'),
        (@cv8, @dvC160, 'CHUTRI',  @dvD1,   N'Chuẩn bị phòng họp, tài liệu và lực lượng đón đoàn kiểm tra.', @qnCB6, '2026-12-09 15:45:00'),
        (@cv8, @dvC159, 'PHOIHOP', @dvC160, N'Bảo đảm vệ sinh cảnh quan tuyến đường trục chính.', @qnCB5, '2026-12-09 16:00:00');

    /* 7. Viec nho, phan cong ca nhan, lich ban */
    DECLARE @qnHV001 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'HV-001');
    DECLARE @qnHV002 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'HV-002');
    DECLARE @qnHV253 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'HV-253');
    DECLARE @qnHV254 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'HV-254');
    DECLARE @qnHV255 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'HV-255');
    DECLARE @qnHV271 int = (SELECT MaQuanNhan FROM dbo.QuanNhan WHERE SoHieu = N'HV-271');

    INSERT INTO dbo.ViecNho (MaCongViec, MaDonVi, MaViecNhoCha, TenViecNho, NoiDung, BatDau, KetThuc, MaNguoiTao, TaoLuc)
    VALUES (@cv8, @dvC160, NULL, N'Chuẩn bị hội trường và trình chiếu', N'Kiểm tra máy chiếu, âm thanh, sắp xếp bàn ghế phòng họp Tiểu đoàn.', '2026-12-11 08:00:00', '2026-12-11 09:30:00', @tkD1, '2026-12-09 16:15:00');

    DECLARE @vn1 int = CONVERT(int, SCOPE_IDENTITY());

    INSERT INTO dbo.ViecNho (MaCongViec, MaDonVi, MaViecNhoCha, TenViecNho, NoiDung, BatDau, KetThuc, MaNguoiTao, TaoLuc) VALUES
        (@cv8, @dvC160, @vn1, N'Kiểm tra hệ thống âm thanh, micro', N'Thử mic không dây và chuẩn bị slide báo cáo Tiểu đoàn.', '2026-12-11 08:00:00', '2026-12-11 08:45:00', @tkD1, '2026-12-09 16:15:00'),
        (@cv2, @dvC157, NULL, N'Tổng vệ sinh hành lang tầng 2', N'Quét dọn, lau chùi hành lang, cầu thang và khu vực sinh hoạt chung.', '2026-12-01 16:30:00', '2026-12-01 17:30:00', @tkC157, '2026-12-01 13:30:00');

    DECLARE @vn2 int = (SELECT MaViecNho FROM dbo.ViecNho WHERE TenViecNho = N'Kiểm tra hệ thống âm thanh, micro');
    DECLARE @vn3 int = (SELECT MaViecNho FROM dbo.ViecNho WHERE TenViecNho = N'Tổng vệ sinh hành lang tầng 2');

    INSERT INTO dbo.PhanCongCaNhan (MaViecNho, MaQuanNhan, GiaoLuc) VALUES
        (@vn1, @qnHV253, '2026-12-09 16:20:00'),
        (@vn2, @qnHV254, '2026-12-09 16:25:00'),
        (@vn3, @qnHV001, '2026-12-01 14:00:00'),
        (@vn3, @qnHV002, '2026-12-01 14:00:00');

    INSERT INTO dbo.LichBan (MaQuanNhan, BatDau, KetThuc, LoaiBan, LyDo, MaNguoiNhap, NhapLuc) VALUES
        (@qnHV255, '2026-12-11 08:00:00', '2026-12-11 10:00:00', 'CUNG', N'Thi kết thúc học phần Xác suất thống kê tại giảng đường H1.', @tkD1, '2026-12-08 10:00:00'),
        (@qnHV271, '2026-12-11 08:30:00', '2026-12-11 10:30:00', 'MEM',  N'Tham gia tập huấn đội văn nghệ xung kích.', @tkD1, '2026-12-09 11:00:00');

    /* 8. Bao cao tap the, tham gia thuc te, danh gia va bao cao ca nhan */
    INSERT INTO dbo.BaoCaoTapThe (MaCongViec, MaDonVi, LanBaoCao, ThucTeLuc, KetQua, LyDo, NoiDung, MaNguoiNhap, NhapLuc) VALUES
        (@cv1, @dvD1,   1, '2026-12-06 20:30:00', 'HOAN_THANH', NULL, N'Đã tổ chức sinh hoạt tuần nghiêm túc, đúng thành phần, quán triệt đầy đủ nhiệm vụ tuần mới.', @tkD1, '2026-12-06 21:00:00'),
        (@cv2, @dvC157, 1, '2026-12-01 17:30:00', 'HOAN_THANH', NULL, N'Toàn Đại đội hoàn thành tổng dọn vệ sinh doanh trại sạch sẽ, gọn gàng.', @tkC157, '2026-12-01 17:45:00');

    DECLARE @bc1 bigint = (SELECT MaBaoCao FROM dbo.BaoCaoTapThe WHERE MaCongViec = @cv1 AND MaDonVi = @dvD1 AND LanBaoCao = 1);

    INSERT INTO dbo.ThamGiaThucTe (MaBaoCao, MaQuanNhan, TrangThai, LyDo) VALUES
        (@bc1, @qnHV253, 'COMAT', NULL),
        (@bc1, @qnHV254, 'COMAT', NULL),
        (@bc1, @qnHV255, 'VANG',  N'Trực gác vọng gác C2 theo ca.');

    INSERT INTO dbo.NhanXetCaNhan (MaBaoCao, MaQuanNhan, Loai, NoiDung, MaNguoiNhanXet, NhanXetLuc) VALUES
        (@bc1, @qnHV253, 'TICHCUC', N'Chuẩn bị nội dung báo cáo chu đáo, phát biểu xây dựng tốt.', @tkD1, '2026-12-06 21:15:00');

    INSERT INTO dbo.DanhGiaTapThe (MaBaoCao, MaDonViDanhGia, LanDanhGia, HoanThanh, MaMuc, LyDo, NhanXet, MaNguoiDanhGia, DanhGiaLuc) VALUES
        (@bc1, @dvD1, 1, 1, @mucXS, NULL, N'Tổ chức chặt chẽ, bảo đảm chất lượng sinh hoạt.', @tkD1, '2026-12-07 08:30:00');

    INSERT INTO dbo.BaoCaoCaNhan (MaViecNho, MaQuanNhan, LanBaoCao, KetQua, LyDo, NoiDung, ThucTeLuc, MaNguoiNhap, NhapLuc) VALUES
        (@vn3, @qnHV001, 1, 'HOAN_THANH', NULL, N'Đã hoàn thành vệ sinh sạch sẽ hành lang tầng 2.', '2026-12-01 17:25:00', @tkC157, '2026-12-01 17:35:00');

    DECLARE @bccn1 bigint = CONVERT(bigint, SCOPE_IDENTITY());

    INSERT INTO dbo.DanhGiaCaNhan (MaBaoCaoCaNhan, MaDonViDanhGia, LanDanhGia, HoanThanh, MaMuc, LyDo, NhanXet, MaNguoiDanhGia, DanhGiaLuc) VALUES
        (@bccn1, @dvC157, 1, 1, NULL, NULL, N'Hoàn thành đúng thời gian quy định.', @tkC157, '2026-12-01 18:00:00');

    /* 9. Nhat ky thao tac & Lich su sao luu */
    INSERT INTO dbo.LichSuSaoLuu (MaTaiKhoan, Loai, BatDau, KetThuc, ThanhCong, ViTriTep, MaKiemTra) VALUES
        (@tkD1, 'FULL', '2026-12-01 23:00:00', '2026-12-01 23:12:00', 1, N'D:/Backup/QLKeHoachCongTac_20261201_FULL.bak', 'SHA256:8B9E41D2C5F0'),
        (@tkD1, 'DIFF', '2026-12-08 23:00:00', '2026-12-08 23:03:00', 1, N'D:/Backup/QLKeHoachCongTac_20261208_DIFF.bak', 'SHA256:4A71F0E3B118');

    INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, ThoiDiem, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet) VALUES
        (@tkD1, '2026-12-01 09:00:00', 'DUYET', 'HO_SO', CONVERT(nvarchar(100), @hs1), N'Phê duyệt Kế hoạch công tác tháng 12/2026'),
        (@tkD1, '2026-12-09 15:30:00', 'DUYET', 'HO_SO', CONVERT(nvarchar(100), @hs6), N'Phê duyệt công việc đột xuất đón đoàn kiểm tra Học viện');

    COMMIT;
END TRY
BEGIN CATCH
    IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
    THROW;
END CATCH;
END;
GO
