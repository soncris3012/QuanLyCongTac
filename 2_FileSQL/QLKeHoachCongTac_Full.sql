
SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
SET NOCOUNT ON;
GO

USE master;
GO

IF EXISTS (SELECT 1 FROM sys.databases WHERE name = N'QLKeHoachCongTac')
BEGIN
    DROP DATABASE QLKeHoachCongTac;
END;
GO

CREATE DATABASE QLKeHoachCongTac;
GO

USE QLKeHoachCongTac;
GO

SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
SET NOCOUNT ON;
GO

/* ============================================================================
   PHAN 1. BANG DU LIEU COT LOI (28 BANG)
   ============================================================================ */

/* 1.1. To chuc va quan so */
CREATE TABLE dbo.CapBac (
    MaCapBac  int IDENTITY(1,1) CONSTRAINT PK_CapBac PRIMARY KEY,
    TenCapBac nvarchar(100) NOT NULL CONSTRAINT UQ_CapBac_Ten UNIQUE,
    CONSTRAINT CK_CapBac_Ten CHECK (LEN(LTRIM(RTRIM(TenCapBac))) > 0)
);

CREATE TABLE dbo.ChucVu (
    MaChucVu  int IDENTITY(1,1) CONSTRAINT PK_ChucVu PRIMARY KEY,
    TenChucVu nvarchar(100) NOT NULL CONSTRAINT UQ_ChucVu_Ten UNIQUE,
    CONSTRAINT CK_ChucVu_Ten CHECK (LEN(LTRIM(RTRIM(TenChucVu))) > 0)
);

CREATE TABLE dbo.DonVi (
    MaDonVi    int IDENTITY(1,1) CONSTRAINT PK_DonVi PRIMARY KEY,
    KyHieu     nvarchar(30)  NOT NULL CONSTRAINT UQ_DonVi_KyHieu UNIQUE,
    TenDonVi   nvarchar(200) NOT NULL,
    CapDonVi   varchar(10)   NOT NULL,
    MaDonViCha int           NULL,
    HoatDong   bit           NOT NULL CONSTRAINT DF_DonVi_HD DEFAULT (1),
    CONSTRAINT FK_DonVi_Cha FOREIGN KEY (MaDonViCha) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT CK_DonVi_KyHieu CHECK (LEN(LTRIM(RTRIM(KyHieu))) > 0),
    CONSTRAINT CK_DonVi_Ten CHECK (LEN(LTRIM(RTRIM(TenDonVi))) > 0),
    CONSTRAINT CK_DonVi_Cap CHECK (CapDonVi IN ('TIEUDOAN', 'DAIDOI', 'TRUNGDOI', 'LOPCN', 'TIEUDOI')),
    CONSTRAINT CK_DonVi_KhongTuCha CHECK (MaDonViCha IS NULL OR MaDonViCha <> MaDonVi)
);
CREATE INDEX IX_DonVi_Cha ON dbo.DonVi (MaDonViCha);

CREATE TABLE dbo.QuanNhan (
    MaQuanNhan int IDENTITY(1,1) CONSTRAINT PK_QuanNhan PRIMARY KEY,
    SoHieu     nvarchar(30)  NOT NULL CONSTRAINT UQ_QuanNhan_SoHieu UNIQUE,
    HoTen      nvarchar(150) NOT NULL,
    MaCapBac   int           NOT NULL,
    MaChucVu   int           NOT NULL,
    HoatDong   bit           NOT NULL CONSTRAINT DF_QuanNhan_HD DEFAULT (1),
    CONSTRAINT FK_QN_CapBac FOREIGN KEY (MaCapBac) REFERENCES dbo.CapBac (MaCapBac),
    CONSTRAINT FK_QN_ChucVu FOREIGN KEY (MaChucVu) REFERENCES dbo.ChucVu (MaChucVu),
    CONSTRAINT CK_QN_SoHieu CHECK (LEN(LTRIM(RTRIM(SoHieu))) > 0),
    CONSTRAINT CK_QN_HoTen CHECK (LEN(LTRIM(RTRIM(HoTen))) > 0)
);
CREATE INDEX IX_QN_CapBac_ChucVu ON dbo.QuanNhan (MaCapBac, MaChucVu);
CREATE INDEX IX_QN_HoTen ON dbo.QuanNhan (HoTen, MaQuanNhan);

CREATE TABLE dbo.QuaTrinhDonVi (
    MaQuanNhan int          NOT NULL,
    TuLuc      datetime NOT NULL,
    MaDonVi    int          NOT NULL,
    DenLuc     datetime NULL,
    CONSTRAINT PK_QTDV PRIMARY KEY (MaQuanNhan, TuLuc),
    CONSTRAINT FK_QTDV_QN FOREIGN KEY (MaQuanNhan) REFERENCES dbo.QuanNhan (MaQuanNhan),
    CONSTRAINT FK_QTDV_DV FOREIGN KEY (MaDonVi) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT CK_QTDV_Gio CHECK (DenLuc IS NULL OR TuLuc < DenLuc)
);
CREATE INDEX IX_QTDV_HienTai ON dbo.QuaTrinhDonVi (MaQuanNhan, DenLuc);
CREATE INDEX IX_QTDV_DonVi ON dbo.QuaTrinhDonVi (MaDonVi, TuLuc, DenLuc);

/* 1.2. Tai khoan va phan quyen theo pham vi */
CREATE TABLE dbo.TaiKhoan (
    MaTaiKhoan  int IDENTITY(1,1) CONSTRAINT PK_TaiKhoan PRIMARY KEY,
    MaQuanNhan  int           NOT NULL CONSTRAINT UQ_TK_QN UNIQUE,
    TenDangNhap nvarchar(100) NOT NULL CONSTRAINT UQ_TK_Ten UNIQUE,
    MatKhauBam  nvarchar(255) NOT NULL,
    Khoa        bit           NOT NULL CONSTRAINT DF_TK_Khoa DEFAULT (0),
    CONSTRAINT FK_TK_QN FOREIGN KEY (MaQuanNhan) REFERENCES dbo.QuanNhan (MaQuanNhan),
    CONSTRAINT CK_TK_Ten CHECK (LEN(LTRIM(RTRIM(TenDangNhap))) > 0),
    CONSTRAINT CK_TK_MatKhau CHECK (LEN(LTRIM(RTRIM(MatKhauBam))) > 0)
);

CREATE TABLE dbo.ChucNang (
    MaChucNang  varchar(30)   CONSTRAINT PK_ChucNang PRIMARY KEY,
    TenChucNang nvarchar(150) NOT NULL CONSTRAINT UQ_ChucNang_Ten UNIQUE,
    CONSTRAINT CK_CN_Ma CHECK (LEN(LTRIM(RTRIM(MaChucNang))) > 0),
    CONSTRAINT CK_CN_Ten CHECK (LEN(LTRIM(RTRIM(TenChucNang))) > 0)
);

CREATE TABLE dbo.CapQuyen (
    MaTaiKhoan    int         NOT NULL,
    MaChucNang    varchar(30) NOT NULL,
    MaDonViPhamVi int         NOT NULL,
    BaoGomCapDuoi bit         NOT NULL CONSTRAINT DF_CapQuyen_Con DEFAULT (0),
    CONSTRAINT PK_CapQuyen PRIMARY KEY (MaTaiKhoan, MaChucNang, MaDonViPhamVi),
    CONSTRAINT FK_CQ_TK FOREIGN KEY (MaTaiKhoan) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT FK_CQ_CN FOREIGN KEY (MaChucNang) REFERENCES dbo.ChucNang (MaChucNang),
    CONSTRAINT FK_CQ_DV FOREIGN KEY (MaDonViPhamVi) REFERENCES dbo.DonVi (MaDonVi)
);
CREATE INDEX IX_CapQuyen_DonVi ON dbo.CapQuyen (MaDonViPhamVi, MaChucNang);

/* 1.3. Ke hoach va lich dinh ky */
CREATE TABLE dbo.KeHoach (
    MaKeHoach  int IDENTITY(1,1) CONSTRAINT PK_KeHoach PRIMARY KEY,
    SoKeHoach  nvarchar(30)  NOT NULL CONSTRAINT UQ_KH_So UNIQUE,
    TenKeHoach nvarchar(250) NOT NULL,
    NoiDung    nvarchar(max) NOT NULL,
    MaDonViLap int           NOT NULL,
    MaNguoiLap int           NOT NULL,
    BatDau     datetime  NOT NULL,
    KetThuc    datetime  NOT NULL,
    NhapLuc    datetime  NOT NULL CONSTRAINT DF_KH_Nhap DEFAULT (GETDATE()),
    CONSTRAINT FK_KH_DV FOREIGN KEY (MaDonViLap) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_KH_TK FOREIGN KEY (MaNguoiLap) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT CK_KH_So CHECK (LEN(LTRIM(RTRIM(SoKeHoach))) > 0),
    CONSTRAINT CK_KH_Ten CHECK (LEN(LTRIM(RTRIM(TenKeHoach))) > 0),
    CONSTRAINT CK_KH_Gio CHECK (BatDau < KetThuc)
);
CREATE INDEX IX_KH_DV_Gio ON dbo.KeHoach (MaDonViLap, BatDau, KetThuc);

CREATE TABLE dbo.MauCongViec (
    MaMau        int IDENTITY(1,1) CONSTRAINT PK_MauCongViec PRIMARY KEY,
    TenMau       nvarchar(200)  NOT NULL,
    NoiDungMau   nvarchar(2000) NOT NULL,
    CheDoDanhGia varchar(12)    NOT NULL,
    CONSTRAINT CK_Mau_Ten CHECK (LEN(LTRIM(RTRIM(TenMau))) > 0),
    CONSTRAINT CK_Mau_CheDo CHECK (CheDoDanhGia IN ('XACNHAN', 'CHATLUONG'))
);

CREATE TABLE dbo.LichDinhKy (
    MaLich      int IDENTITY(1,1) CONSTRAINT PK_LichDinhKy PRIMARY KEY,
    MaMau       int     NOT NULL,
    MaDonVi     int     NOT NULL,
    ThuTrongTuan tinyint NOT NULL, -- 1 = Thu Hai .. 7 = Chu Nhat (chuan ISO)
    GioBatDau   time NOT NULL,
    GioKetThuc  time NOT NULL,
    TuNgay      date    NOT NULL,
    DenNgay     date    NULL,
    HoatDong    bit     NOT NULL CONSTRAINT DF_Lich_HD DEFAULT (1),
    CONSTRAINT FK_Lich_Mau FOREIGN KEY (MaMau) REFERENCES dbo.MauCongViec (MaMau),
    CONSTRAINT FK_Lich_DV FOREIGN KEY (MaDonVi) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT UQ_Lich_TuNgay UNIQUE (MaMau, MaDonVi, ThuTrongTuan, GioBatDau, TuNgay),
    CONSTRAINT CK_Lich_Thu CHECK (ThuTrongTuan BETWEEN 1 AND 7),
    CONSTRAINT CK_Lich_Gio CHECK (GioBatDau < GioKetThuc),
    CONSTRAINT CK_Lich_Ngay CHECK (DenNgay IS NULL OR TuNgay <= DenNgay)
);
CREATE INDEX IX_Lich_DV_HD ON dbo.LichDinhKy (MaDonVi, HoatDong, TuNgay, DenNgay);

/* 1.4. Cong viec, phan cong va trien khai */
CREATE TABLE dbo.CongViec (
    MaCongViec    int IDENTITY(1,1) CONSTRAINT PK_CongViec PRIMARY KEY,
    SoCongViec    nvarchar(30)   NOT NULL CONSTRAINT UQ_CV_So UNIQUE,
    MaKeHoach     int            NULL,
    MaDonViQuanLy int            NOT NULL,
    TenCongViec   nvarchar(250)  NOT NULL,
    NoiDung       nvarchar(2000) NOT NULL,
    Loai          varchar(15)    NOT NULL,
    MaLich        int            NULL,
    NgayLich      date           NULL,
    CheDoDanhGia  varchar(12)    NOT NULL,
    BatDau        datetime   NOT NULL,
    KetThuc       datetime   NOT NULL,
    PhatSinhLuc   datetime   NULL,
    MaNguoiNhap   int            NOT NULL,
    NhapLuc       datetime   NOT NULL CONSTRAINT DF_CV_Nhap DEFAULT (GETDATE()),
    CONSTRAINT FK_CV_KH FOREIGN KEY (MaKeHoach) REFERENCES dbo.KeHoach (MaKeHoach),
    CONSTRAINT FK_CV_DV FOREIGN KEY (MaDonViQuanLy) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_CV_Lich FOREIGN KEY (MaLich) REFERENCES dbo.LichDinhKy (MaLich),
    CONSTRAINT FK_CV_TK FOREIGN KEY (MaNguoiNhap) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT CK_CV_So CHECK (LEN(LTRIM(RTRIM(SoCongViec))) > 0),
    CONSTRAINT CK_CV_Ten CHECK (LEN(LTRIM(RTRIM(TenCongViec))) > 0),
    CONSTRAINT CK_CV_Gio CHECK (BatDau < KetThuc),
    CONSTRAINT CK_CV_CheDo CHECK (CheDoDanhGia IN ('XACNHAN', 'CHATLUONG')),
    CONSTRAINT CK_CV_Loai CHECK (
        (Loai = 'KEHOACH'     AND MaKeHoach IS NOT NULL AND MaLich IS NULL     AND NgayLich IS NULL     AND PhatSinhLuc IS NULL)
     OR (Loai = 'THUONGXUYEN' AND MaKeHoach IS NULL     AND MaLich IS NOT NULL AND NgayLich IS NOT NULL AND PhatSinhLuc IS NULL)
     OR (Loai = 'DOTXUAT'     AND MaKeHoach IS NULL     AND MaLich IS NULL     AND NgayLich IS NULL     AND PhatSinhLuc IS NOT NULL)
    )
);
CREATE INDEX IX_CV_LichNgay ON dbo.CongViec (MaLich, NgayLich);
CREATE INDEX IX_CV_KH ON dbo.CongViec (MaKeHoach);
CREATE INDEX IX_CV_Gio ON dbo.CongViec (BatDau, KetThuc);
CREATE INDEX IX_CV_DV ON dbo.CongViec (MaDonViQuanLy, Loai);

CREATE TABLE dbo.PhanCongDonVi (
    MaCongViec      int            NOT NULL,
    MaDonVi         int            NOT NULL,
    VaiTro          varchar(10)    NOT NULL,
    MaDonViGiao     int            NULL,
    NoiDungPhanViec nvarchar(2000) NOT NULL,
    MaNguoiPhuTrach int            NULL,
    GiaoLuc         datetime   NOT NULL CONSTRAINT DF_PCDV_Giao DEFAULT (GETDATE()),
    CONSTRAINT PK_PCDV PRIMARY KEY (MaCongViec, MaDonVi),
    CONSTRAINT FK_PCDV_CV FOREIGN KEY (MaCongViec) REFERENCES dbo.CongViec (MaCongViec),
    CONSTRAINT FK_PCDV_DV FOREIGN KEY (MaDonVi) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_PCDV_DVGiao FOREIGN KEY (MaDonViGiao) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_PCDV_QN FOREIGN KEY (MaNguoiPhuTrach) REFERENCES dbo.QuanNhan (MaQuanNhan),
    CONSTRAINT CK_PCDV_VaiTro CHECK (VaiTro IN ('CHUTRI', 'PHOIHOP')),
    CONSTRAINT CK_PCDV_PhanViec CHECK (LEN(LTRIM(RTRIM(NoiDungPhanViec))) > 0)
);
CREATE INDEX IX_PCDV_ChuTri ON dbo.PhanCongDonVi (MaCongViec, VaiTro);
CREATE INDEX IX_PCDV_DonVi ON dbo.PhanCongDonVi (MaDonVi, MaCongViec);
CREATE INDEX IX_PCDV_DonViGiao ON dbo.PhanCongDonVi (MaDonViGiao);

CREATE TABLE dbo.TrienKhai (
    MaKeHoach     int NOT NULL CONSTRAINT PK_TrienKhai PRIMARY KEY,
    MaCongViecGoc int NOT NULL,
    MaDonViNhan   int NOT NULL,
    CONSTRAINT FK_TrienKhai_KH FOREIGN KEY (MaKeHoach) REFERENCES dbo.KeHoach (MaKeHoach),
    CONSTRAINT FK_TrienKhai_PCDV FOREIGN KEY (MaCongViecGoc, MaDonViNhan) REFERENCES dbo.PhanCongDonVi (MaCongViec, MaDonVi)
);
CREATE INDEX IX_TrienKhai_Nguon ON dbo.TrienKhai (MaCongViecGoc, MaDonViNhan);

/* Don vi nhan viec (ca CHU TRI lan PHOI HOP) chia nho phan viec cua minh thanh ViecNho */
CREATE TABLE dbo.ViecNho (
    MaViecNho    int IDENTITY(1,1) CONSTRAINT PK_ViecNho PRIMARY KEY,
    MaCongViec   int            NOT NULL,
    MaDonVi      int            NOT NULL,
    MaViecNhoCha int            NULL,
    TenViecNho   nvarchar(250)  NOT NULL,
    NoiDung      nvarchar(2000) NOT NULL,
    BatDau       datetime   NOT NULL,
    KetThuc      datetime   NOT NULL,
    MaNguoiTao   int            NOT NULL,
    TaoLuc       datetime   NOT NULL CONSTRAINT DF_VN_Tao DEFAULT (GETDATE()),
    CONSTRAINT FK_VN_PCDV FOREIGN KEY (MaCongViec, MaDonVi) REFERENCES dbo.PhanCongDonVi (MaCongViec, MaDonVi),
    CONSTRAINT FK_VN_Cha FOREIGN KEY (MaViecNhoCha) REFERENCES dbo.ViecNho (MaViecNho),
    CONSTRAINT FK_VN_TK FOREIGN KEY (MaNguoiTao) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT CK_VN_Ten CHECK (LEN(LTRIM(RTRIM(TenViecNho))) > 0),
    CONSTRAINT CK_VN_NoiDung CHECK (LEN(LTRIM(RTRIM(NoiDung))) > 0),
    CONSTRAINT CK_VN_Gio CHECK (BatDau < KetThuc),
    CONSTRAINT CK_VN_KhongTuCha CHECK (MaViecNhoCha IS NULL OR MaViecNhoCha <> MaViecNho)
);
CREATE INDEX IX_VN_PCDV ON dbo.ViecNho (MaCongViec, MaDonVi);
CREATE INDEX IX_VN_DonVi_CongViec_Gio ON dbo.ViecNho (MaDonVi, MaCongViec, BatDau);
CREATE INDEX IX_VN_Cha ON dbo.ViecNho (MaViecNhoCha);
CREATE INDEX IX_VN_Gio ON dbo.ViecNho (BatDau, KetThuc);

/* Giao nguoi cu the thuc hien thong qua ViecNho (di qua PhanCongDonVi -> ViecNho) */
CREATE TABLE dbo.PhanCongCaNhan (
    MaViecNho  int          NOT NULL,
    MaQuanNhan int          NOT NULL,
    GiaoLuc    datetime NOT NULL CONSTRAINT DF_PCCN_Giao DEFAULT (GETDATE()),
    CONSTRAINT PK_PCCN PRIMARY KEY (MaViecNho, MaQuanNhan),
    CONSTRAINT FK_PCCN_VN FOREIGN KEY (MaViecNho) REFERENCES dbo.ViecNho (MaViecNho),
    CONSTRAINT FK_PCCN_QN FOREIGN KEY (MaQuanNhan) REFERENCES dbo.QuanNhan (MaQuanNhan)
);
CREATE INDEX IX_PCCN_QN ON dbo.PhanCongCaNhan (MaQuanNhan, MaViecNho);

/* 1.5. Dieu phoi lich ban */
CREATE TABLE dbo.LichBan (
    MaLichBan   bigint IDENTITY(1,1) CONSTRAINT PK_LichBan PRIMARY KEY,
    MaQuanNhan  int           NOT NULL,
    BatDau      datetime  NOT NULL,
    KetThuc     datetime  NOT NULL,
    LoaiBan     varchar(4)    NOT NULL,
    LyDo        nvarchar(500) NOT NULL,
    MaNguoiNhap int           NOT NULL,
    NhapLuc     datetime  NOT NULL CONSTRAINT DF_LB_Nhap DEFAULT (GETDATE()),
    CONSTRAINT FK_LB_QN FOREIGN KEY (MaQuanNhan) REFERENCES dbo.QuanNhan (MaQuanNhan),
    CONSTRAINT FK_LB_TK FOREIGN KEY (MaNguoiNhap) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT CK_LB_Gio CHECK (BatDau < KetThuc),
    CONSTRAINT CK_LB_Loai CHECK (LoaiBan IN ('CUNG', 'MEM')),
    CONSTRAINT CK_LB_LyDo CHECK (LEN(LTRIM(RTRIM(LyDo))) > 0)
);
CREATE INDEX IX_LB_QN_Gio ON dbo.LichBan (MaQuanNhan, BatDau, KetThuc);

/* 1.6. Trinh va phe duyet ho so */
CREATE TABLE dbo.HoSoDeXuat (
    MaHoSo         bigint IDENTITY(1,1) CONSTRAINT PK_HoSo PRIMARY KEY,
    MaKeHoach      int          NULL,
    MaCongViec     int          NULL,
    MaNguoiTrinh   int          NOT NULL,
    MaDonViNhanDau int          NOT NULL,
    TrinhLuc       datetime NOT NULL CONSTRAINT DF_HS_Trinh DEFAULT (GETDATE()),
    CONSTRAINT FK_HS_KH FOREIGN KEY (MaKeHoach) REFERENCES dbo.KeHoach (MaKeHoach),
    CONSTRAINT FK_HS_CV FOREIGN KEY (MaCongViec) REFERENCES dbo.CongViec (MaCongViec),
    CONSTRAINT FK_HS_TK FOREIGN KEY (MaNguoiTrinh) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT FK_HS_DV FOREIGN KEY (MaDonViNhanDau) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT CK_HS_Dich CHECK (
        (MaKeHoach IS NOT NULL AND MaCongViec IS NULL)
     OR (MaKeHoach IS NULL AND MaCongViec IS NOT NULL)
    )
);
CREATE INDEX IX_HS_KH ON dbo.HoSoDeXuat (MaKeHoach);
CREATE INDEX IX_HS_CV ON dbo.HoSoDeXuat (MaCongViec);

CREATE TABLE dbo.LichSuDuyet (
    MaHoSo      bigint         NOT NULL,
    SoBuoc      int            NOT NULL,
    MaNguoiXuLy int            NOT NULL,
    MaDonViXuLy int            NOT NULL,
    HanhDong    varchar(10)    NOT NULL,
    MaDonViNhan int            NULL,
    ThoiDiem    datetime2(3)   NOT NULL CONSTRAINT DF_LSD_ThoiDiem DEFAULT (GETDATE()),
    YKien       nvarchar(2000) NULL,
    CONSTRAINT PK_LSD PRIMARY KEY (MaHoSo, SoBuoc),
    CONSTRAINT FK_LSD_HS FOREIGN KEY (MaHoSo) REFERENCES dbo.HoSoDeXuat (MaHoSo),
    CONSTRAINT FK_LSD_TK FOREIGN KEY (MaNguoiXuLy) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT FK_LSD_DVXuLy FOREIGN KEY (MaDonViXuLy) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_LSD_DVNhan FOREIGN KEY (MaDonViNhan) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT CK_LSD_So CHECK (SoBuoc > 0),
    CONSTRAINT CK_LSD_HanhDong CHECK (
        (HanhDong = 'CHUYEN' AND MaDonViNhan IS NOT NULL)
     OR (HanhDong IN ('TRINH', 'TIEPNHAN', 'DUYET', 'TUCHOI') AND MaDonViNhan IS NULL)
    )
);
CREATE INDEX IX_LSD_DonViNhan ON dbo.LichSuDuyet (MaDonViNhan, HanhDong);

/* 1.7. Bao cao tap the, tham gia thuc te va danh gia tap the */
CREATE TABLE dbo.BaoCaoTapThe (
    MaBaoCao    bigint IDENTITY(1,1) CONSTRAINT PK_BCTT PRIMARY KEY,
    MaCongViec  int            NOT NULL,
    MaDonVi     int            NOT NULL,
    LanBaoCao   int            NOT NULL,
    ThucTeLuc   datetime   NOT NULL,
    KetQua      varchar(20)    NOT NULL,
    LyDo        nvarchar(1000) NULL,
    NoiDung     nvarchar(2000) NULL,
    MaNguoiNhap int            NOT NULL,
    NhapLuc     datetime   NOT NULL CONSTRAINT DF_BCTT_Nhap DEFAULT (GETDATE()),
    CONSTRAINT FK_BCTT_PC FOREIGN KEY (MaCongViec, MaDonVi) REFERENCES dbo.PhanCongDonVi (MaCongViec, MaDonVi),
    CONSTRAINT FK_BCTT_TK FOREIGN KEY (MaNguoiNhap) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT UQ_BCTT_Lan UNIQUE (MaCongViec, MaDonVi, LanBaoCao),
    CONSTRAINT UQ_BCTT_DinhDanh UNIQUE (MaBaoCao, MaCongViec, MaDonVi),
    CONSTRAINT CK_BCTT_Lan CHECK (LanBaoCao > 0),
    CONSTRAINT CK_BCTT_KetQua CHECK (KetQua IN ('DANG_LAM', 'HOAN_THANH', 'KHONG_HOAN_THANH')),
    CONSTRAINT CK_BCTT_LyDo CHECK (
        KetQua <> 'KHONG_HOAN_THANH'
     OR (LyDo IS NOT NULL AND LEN(LTRIM(RTRIM(LyDo))) > 0)
    )
);

CREATE TABLE dbo.ThamGiaThucTe (
    MaBaoCao   bigint        NOT NULL,
    MaQuanNhan int           NOT NULL,
    TrangThai  varchar(6)    NOT NULL,
    LyDo       nvarchar(500) NULL,
    CONSTRAINT PK_TGTT PRIMARY KEY (MaBaoCao, MaQuanNhan),
    CONSTRAINT FK_TGTT_BC FOREIGN KEY (MaBaoCao) REFERENCES dbo.BaoCaoTapThe (MaBaoCao),
    CONSTRAINT FK_TGTT_QN FOREIGN KEY (MaQuanNhan) REFERENCES dbo.QuanNhan (MaQuanNhan),
    CONSTRAINT CK_TGTT_TrangThai CHECK (TrangThai IN ('COMAT', 'VANG', 'MIEN')),
    CONSTRAINT CK_TGTT_LyDo CHECK (
        TrangThai = 'COMAT'
     OR (LyDo IS NOT NULL AND LEN(LTRIM(RTRIM(LyDo))) > 0)
    )
);

CREATE TABLE dbo.MucDanhGia (
    MaMuc  int IDENTITY(1,1) CONSTRAINT PK_MucDG PRIMARY KEY,
    TenMuc nvarchar(100) NOT NULL CONSTRAINT UQ_MucDG_Ten UNIQUE,
    CONSTRAINT CK_MucDG_Ten CHECK (LEN(LTRIM(RTRIM(TenMuc))) > 0)
);

CREATE TABLE dbo.DanhGiaTapThe (
    MaDanhGia      bigint IDENTITY(1,1) CONSTRAINT PK_DGTT PRIMARY KEY,
    MaBaoCao       bigint         NOT NULL,
    MaDonViDanhGia int            NOT NULL,
    LanDanhGia     int            NOT NULL,
    HoanThanh      bit            NOT NULL,
    MaMuc          int            NULL,
    LyDo           nvarchar(1000) NULL,
    NhanXet        nvarchar(2000) NULL,
    MaNguoiDanhGia int            NOT NULL,
    DanhGiaLuc     datetime   NOT NULL CONSTRAINT DF_DGTT_Luc DEFAULT (GETDATE()),
    CONSTRAINT FK_DGTT_BC FOREIGN KEY (MaBaoCao) REFERENCES dbo.BaoCaoTapThe (MaBaoCao),
    CONSTRAINT FK_DGTT_DV FOREIGN KEY (MaDonViDanhGia) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_DGTT_Muc FOREIGN KEY (MaMuc) REFERENCES dbo.MucDanhGia (MaMuc),
    CONSTRAINT FK_DGTT_TK FOREIGN KEY (MaNguoiDanhGia) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT UQ_DGTT_Lan UNIQUE (MaBaoCao, MaDonViDanhGia, LanDanhGia),
    CONSTRAINT CK_DGTT_Lan CHECK (LanDanhGia > 0),
    CONSTRAINT CK_DGTT_KetQua CHECK (
        (HoanThanh = 1 AND LyDo IS NULL)
     OR (HoanThanh = 0 AND MaMuc IS NULL AND LyDo IS NOT NULL AND LEN(LTRIM(RTRIM(LyDo))) > 0)
    )
);

CREATE TABLE dbo.NhanXetCaNhan (
    MaNhanXet      bigint IDENTITY(1,1) CONSTRAINT PK_NXCN PRIMARY KEY,
    MaBaoCao       bigint         NOT NULL,
    MaQuanNhan     int            NOT NULL,
    Loai           varchar(20)    NOT NULL,
    NoiDung        nvarchar(2000) NOT NULL,
    MaNguoiNhanXet int            NOT NULL,
    NhanXetLuc     datetime   NOT NULL CONSTRAINT DF_NXCN_Luc DEFAULT (GETDATE()),
    CONSTRAINT FK_NXCN_TG FOREIGN KEY (MaBaoCao, MaQuanNhan) REFERENCES dbo.ThamGiaThucTe (MaBaoCao, MaQuanNhan),
    CONSTRAINT FK_NXCN_TK FOREIGN KEY (MaNguoiNhanXet) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT CK_NXCN_Loai CHECK (Loai IN ('TICHCUC', 'CANRUTKINHNGHIEM')),
    CONSTRAINT CK_NXCN_NoiDung CHECK (LEN(LTRIM(RTRIM(NoiDung))) > 0)
);
CREATE INDEX IX_NXCN_TG ON dbo.NhanXetCaNhan (MaBaoCao, MaQuanNhan);

/* 1.8. Bao cao va danh gia cong viec ca nhan */
CREATE TABLE dbo.BaoCaoCaNhan (
    MaBaoCaoCaNhan bigint IDENTITY(1,1) CONSTRAINT PK_BCCN PRIMARY KEY,
    MaViecNho      int            NOT NULL,
    MaQuanNhan     int            NOT NULL,
    LanBaoCao      int            NOT NULL,
    KetQua         varchar(20)    NOT NULL,
    LyDo           nvarchar(1000) NULL,
    NoiDung        nvarchar(2000) NULL,
    ThucTeLuc      datetime   NOT NULL,
    MaNguoiNhap    int            NOT NULL,
    NhapLuc        datetime   NOT NULL CONSTRAINT DF_BCCN_Nhap DEFAULT (GETDATE()),
    CONSTRAINT FK_BCCN_PC FOREIGN KEY (MaViecNho, MaQuanNhan) REFERENCES dbo.PhanCongCaNhan (MaViecNho, MaQuanNhan),
    CONSTRAINT FK_BCCN_TK FOREIGN KEY (MaNguoiNhap) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT UQ_BCCN_Lan UNIQUE (MaViecNho, MaQuanNhan, LanBaoCao),
    CONSTRAINT CK_BCCN_Lan CHECK (LanBaoCao > 0),
    CONSTRAINT CK_BCCN_KetQua CHECK (KetQua IN ('DANG_LAM', 'HOAN_THANH', 'KHONG_HOAN_THANH')),
    CONSTRAINT CK_BCCN_LyDo CHECK (
        KetQua <> 'KHONG_HOAN_THANH'
     OR (LyDo IS NOT NULL AND LEN(LTRIM(RTRIM(LyDo))) > 0)
    )
);
CREATE INDEX IX_BCCN_QN_VN_Lan ON dbo.BaoCaoCaNhan (MaQuanNhan, MaViecNho, LanBaoCao DESC)
    INCLUDE (MaBaoCaoCaNhan, KetQua, ThucTeLuc, NhapLuc);

CREATE TABLE dbo.DanhGiaCaNhan (
    MaDanhGiaCaNhan bigint IDENTITY(1,1) CONSTRAINT PK_DGCN PRIMARY KEY,
    MaBaoCaoCaNhan  bigint         NOT NULL,
    MaDonViDanhGia  int            NOT NULL,
    LanDanhGia      int            NOT NULL,
    HoanThanh       bit            NOT NULL,
    MaMuc           int            NULL,
    LyDo            nvarchar(1000) NULL,
    NhanXet         nvarchar(2000) NULL,
    MaNguoiDanhGia  int            NOT NULL,
    DanhGiaLuc      datetime   NOT NULL CONSTRAINT DF_DGCN_Luc DEFAULT (GETDATE()),
    CONSTRAINT FK_DGCN_BC FOREIGN KEY (MaBaoCaoCaNhan) REFERENCES dbo.BaoCaoCaNhan (MaBaoCaoCaNhan),
    CONSTRAINT FK_DGCN_DV FOREIGN KEY (MaDonViDanhGia) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_DGCN_Muc FOREIGN KEY (MaMuc) REFERENCES dbo.MucDanhGia (MaMuc),
    CONSTRAINT FK_DGCN_TK FOREIGN KEY (MaNguoiDanhGia) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT UQ_DGCN_Lan UNIQUE (MaBaoCaoCaNhan, MaDonViDanhGia, LanDanhGia),
    CONSTRAINT CK_DGCN_Lan CHECK (LanDanhGia > 0),
    CONSTRAINT CK_DGCN_KetQua CHECK (
        (HoanThanh = 1 AND LyDo IS NULL)
     OR (HoanThanh = 0 AND MaMuc IS NULL AND LyDo IS NOT NULL AND LEN(LTRIM(RTRIM(LyDo))) > 0)
    )
);

/* 1.9. Van hanh, nhat ky va sao luu */
CREATE TABLE dbo.NhatKyThaoTac (
    MaNhatKy    bigint IDENTITY(1,1) CONSTRAINT PK_NhatKy PRIMARY KEY,
    MaTaiKhoan  int            NULL,
    ThoiDiem    datetime   NOT NULL CONSTRAINT DF_NK_Luc DEFAULT (GETDATE()),
    LoaiThaoTac varchar(30)    NOT NULL,
    DoiTuong    varchar(50)    NOT NULL,
    MaDoiTuong  nvarchar(100)  NOT NULL,
    ChiTiet     nvarchar(2000) NULL,
    CONSTRAINT FK_NK_TK FOREIGN KEY (MaTaiKhoan) REFERENCES dbo.TaiKhoan (MaTaiKhoan)
);
CREATE INDEX IX_NK_ThoiDiem ON dbo.NhatKyThaoTac (ThoiDiem DESC, MaNhatKy DESC);

CREATE TABLE dbo.LichSuSaoLuu (
    MaLan      bigint IDENTITY(1,1) CONSTRAINT PK_LSSL PRIMARY KEY,
    MaTaiKhoan int            NULL,
    Loai       varchar(7)     NOT NULL,
    BatDau     datetime   NOT NULL,
    KetThuc    datetime   NULL,
    ThanhCong  bit            NULL,
    ViTriTep   nvarchar(1000) NOT NULL,
    MaKiemTra  varchar(128)   NULL,
    CONSTRAINT FK_LSSL_TK FOREIGN KEY (MaTaiKhoan) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT CK_LSSL_Loai CHECK (Loai IN ('FULL', 'DIFF', 'LOG', 'RESTORE')),
    CONSTRAINT CK_LSSL_Gio CHECK (KetThuc IS NULL OR BatDau <= KetThuc),
    CONSTRAINT CK_LSSL_Tep CHECK (LEN(LTRIM(RTRIM(ViTriTep))) > 0)
);
GO


/* 1.10. Phan he De xuat kien nghi (schema dexuat: 2 bang vat ly + 3 chi muc) */
IF NOT EXISTS (SELECT 1 FROM sys.schemas WHERE name = N'dexuat')
    EXEC(N'CREATE SCHEMA dexuat AUTHORIZATION dbo;');
GO

CREATE TABLE dexuat.DeXuatKienNghi (
    MaDeXuat        bigint IDENTITY(1,1) CONSTRAINT PK_DeXuatKienNghi PRIMARY KEY,
    MaDonViDeXuat   int            NOT NULL,
    MaNguoiDeXuat   int            NOT NULL,
    MaDonViNhan     int            NOT NULL,
    NoiDungDeXuat   nvarchar(2000) NOT NULL,
    ThoiDiemDeXuat  datetime       NOT NULL CONSTRAINT DF_DXKN_Luc DEFAULT (GETDATE()),
    TrangThai       varchar(10)    NOT NULL CONSTRAINT DF_DXKN_TrangThai DEFAULT ('MOI'),
    MaNguoiXuLy     int            NULL,
    ThoiDiemXuLy    datetime       NULL,
    YKienXuLy       nvarchar(2000) NULL,
    CONSTRAINT FK_DXKN_DVDeXuat  FOREIGN KEY (MaDonViDeXuat) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_DXKN_NguoiDX   FOREIGN KEY (MaNguoiDeXuat) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT FK_DXKN_DVNhan    FOREIGN KEY (MaDonViNhan)   REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_DXKN_NguoiXL   FOREIGN KEY (MaNguoiXuLy)   REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT CK_DXKN_NoiDung   CHECK (LEN(LTRIM(RTRIM(NoiDungDeXuat))) > 0),
    CONSTRAINT CK_DXKN_TrangThai CHECK (TrangThai IN ('MOI', 'DUYET', 'TUCHOI'))
);
CREATE INDEX IX_DXKN_ThoiDiem ON dexuat.DeXuatKienNghi (ThoiDiemDeXuat DESC, MaDeXuat DESC);
CREATE INDEX IX_DXKN_TrangThai ON dexuat.DeXuatKienNghi (TrangThai, MaDonViDeXuat);

CREATE TABLE dexuat.LichSuXuLyDeXuat (
    MaLichSu     bigint IDENTITY(1,1) CONSTRAINT PK_LichSuXuLyDeXuat PRIMARY KEY,
    MaDeXuat     bigint         NOT NULL,
    SoBuoc       int            NOT NULL,
    MaDonViXuLy  int            NOT NULL,
    MaNguoiXuLy  int            NOT NULL,
    HanhDong     varchar(10)    NOT NULL,
    ThoiDiem     datetime       NOT NULL CONSTRAINT DF_LSXLDX_Luc DEFAULT (GETDATE()),
    YKien        nvarchar(2000) NULL,
    CONSTRAINT FK_LSXLDX_DX    FOREIGN KEY (MaDeXuat)    REFERENCES dexuat.DeXuatKienNghi (MaDeXuat),
    CONSTRAINT FK_LSXLDX_DV    FOREIGN KEY (MaDonViXuLy) REFERENCES dbo.DonVi (MaDonVi),
    CONSTRAINT FK_LSXLDX_Nguoi FOREIGN KEY (MaNguoiXuLy) REFERENCES dbo.TaiKhoan (MaTaiKhoan),
    CONSTRAINT UQ_LSXLDX_Buoc  UNIQUE (MaDeXuat, SoBuoc),
    CONSTRAINT CK_LSXLDX_HD    CHECK (HanhDong IN ('DUYET', 'TUCHOI'))
);
CREATE INDEX IX_LSXLDX_ThoiDiem ON dexuat.LichSuXuLyDeXuat (ThoiDiem DESC, MaLichSu DESC);
GO

/* ============================================================================
   PHAN 2. TRIGGER RANG BUOC NGHIEP VU VA BAT BIEN DU LIEU (DA DONG)
   ============================================================================ */

/* 2.1. Danh gia theo che do CHATLUONG bat buoc co MaMuc */
CREATE TRIGGER dbo.TR_DGTT_CheDo
ON dbo.DanhGiaTapThe
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.BaoCaoTapThe b ON b.MaBaoCao = i.MaBaoCao
        JOIN dbo.CongViec c ON c.MaCongViec = b.MaCongViec
        WHERE i.HoanThanh = 1
          AND c.CheDoDanhGia = 'CHATLUONG'
          AND i.MaMuc IS NULL
    )
        THROW 51001, N'Danh gia tap the hoan thanh phai co muc chat luong.', 1;
END;
GO

CREATE TRIGGER dbo.TR_DGCN_CheDo
ON dbo.DanhGiaCaNhan
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.BaoCaoCaNhan b ON b.MaBaoCaoCaNhan = i.MaBaoCaoCaNhan
        JOIN dbo.ViecNho vn ON vn.MaViecNho = b.MaViecNho
        JOIN dbo.CongViec c ON c.MaCongViec = vn.MaCongViec
        WHERE i.HoanThanh = 1
          AND c.CheDoDanhGia = 'CHATLUONG'
          AND i.MaMuc IS NULL
    )
        THROW 51002, N'Danh gia ca nhan hoan thanh phai co muc chat luong.', 1;
END;
GO

/* 2.2. Nhat ky su kien va bao cao/danh gia: chi them moi, cam sua/xoa */
CREATE TRIGGER dbo.TR_LSD_ChiThem
ON dbo.LichSuDuyet
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM deleted)
        THROW 51003, N'Lich su duyet khong duoc sua/xoa.', 1;
END;
GO

CREATE TRIGGER dbo.TR_BCTT_ChiThem
ON dbo.BaoCaoTapThe
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM deleted)
        THROW 51004, N'Bao cao tap the phai bo sung lan moi.', 1;
END;
GO

CREATE TRIGGER dbo.TR_BCCN_ChiThem
ON dbo.BaoCaoCaNhan
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM deleted)
        THROW 51005, N'Bao cao ca nhan phai bo sung lan moi.', 1;
END;
GO

CREATE TRIGGER dbo.TR_DGTT_ChiThem
ON dbo.DanhGiaTapThe
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM deleted)
        THROW 51006, N'Danh gia tap the phai bo sung lan moi.', 1;
END;
GO

CREATE TRIGGER dbo.TR_DGCN_ChiThem
ON dbo.DanhGiaCaNhan
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM deleted)
        THROW 51007, N'Danh gia ca nhan phai bo sung lan moi.', 1;
END;
GO

CREATE TRIGGER dbo.TR_HS_ChiThem
ON dbo.HoSoDeXuat
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM deleted)
        THROW 51016, N'Ho so de xuat da trinh khong duoc sua/xoa.', 1;
END;
GO

CREATE TRIGGER dbo.TR_NK_ChiThem
ON dbo.NhatKyThaoTac
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM deleted)
        THROW 51018, N'Nhat ky thao tac chi duoc ghi them, khong duoc sua/xoa.', 1;
END;
GO

/* 2.3. Dong bang noi dung ke hoach va cong viec sau khi trinh ho so */
CREATE TRIGGER dbo.TR_KH_DongBang
ON dbo.KeHoach
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT 1
        FROM deleted d
        WHERE EXISTS (SELECT 1 FROM dbo.HoSoDeXuat h WHERE h.MaKeHoach = d.MaKeHoach)
    )
        THROW 51008, N'Ke hoach da trinh khong duoc sua/xoa.', 1;
END;
GO

CREATE TRIGGER dbo.TR_CV_DongBang
ON dbo.CongViec
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT 1
        FROM (
            SELECT MaCongViec, MaKeHoach FROM deleted
            UNION ALL
            SELECT MaCongViec, MaKeHoach FROM inserted
        ) x
        WHERE EXISTS (
            SELECT 1
            FROM dbo.HoSoDeXuat h
            WHERE h.MaCongViec = x.MaCongViec OR h.MaKeHoach = x.MaKeHoach
        )
    )
        THROW 51009, N'Cong viec thuoc noi dung da trinh khong duoc sua/xoa.', 1;
END;
GO

CREATE TRIGGER dbo.TR_CV_KhongTrungLichNgay
ON dbo.CongViec
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT c.MaLich, c.NgayLich
        FROM dbo.CongViec c
        WHERE c.MaLich IS NOT NULL AND c.NgayLich IS NOT NULL
        GROUP BY c.MaLich, c.NgayLich
        HAVING COUNT(*) > 1
    )
        THROW 51018, N'Cong viec dinh ky cua lich nay trong ngay nay da ton tai.', 1;
END;
GO

CREATE TRIGGER dbo.TR_PCDV_MotChuTri
ON dbo.PhanCongDonVi
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT p.MaCongViec
        FROM dbo.PhanCongDonVi p
        WHERE p.VaiTro = 'CHUTRI'
        GROUP BY p.MaCongViec
        HAVING COUNT(*) > 1
    )
        THROW 51019, N'Moi cong viec chi duoc phep co duy nhat 1 don vi chu tri.', 1;
END;
GO

CREATE TRIGGER dbo.TR_CV_KhongThemVaoKHDaTrinh
ON dbo.CongViec
AFTER INSERT
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.HoSoDeXuat h ON h.MaKeHoach = i.MaKeHoach
    )
        THROW 51010, N'Khong them viec vao ke hoach da trinh.', 1;
END;
GO

/* 2.4. Toan ven cay don vi, qua trinh don vi, trien khai va ho so */
CREATE TRIGGER dbo.TR_DonVi_ChongChuTrinh
ON dbo.DonVi
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;
    IF NOT EXISTS (SELECT 1 FROM inserted WHERE MaDonViCha IS NOT NULL)
        RETURN;

    DECLARE @CoLoi bit = 0;
    DECLARE @VuotDoSau bit = 0;

    ;WITH Cay AS (
        SELECT
            i.MaDonVi    AS NutGoc,
            d.MaDonViCha AS NutHienTai,
            1            AS DoSau
        FROM inserted i
        JOIN dbo.DonVi d ON d.MaDonVi = i.MaDonVi
        WHERE d.MaDonViCha IS NOT NULL
        UNION ALL
        SELECT
            c.NutGoc,
            p.MaDonViCha,
            c.DoSau + 1
        FROM Cay c
        JOIN dbo.DonVi p ON p.MaDonVi = c.NutHienTai
        WHERE p.MaDonViCha IS NOT NULL
          AND c.NutHienTai <> c.NutGoc
          AND c.DoSau < 64
    )
    SELECT
        @CoLoi    = MAX(CASE WHEN NutHienTai = NutGoc THEN 1 ELSE 0 END),
        @VuotDoSau = MAX(CASE WHEN DoSau >= 64 THEN 1 ELSE 0 END)
    FROM Cay;

    IF @CoLoi = 1
        THROW 51011, N'Cay don vi khong duoc tao chu trinh.', 1;
    IF @VuotDoSau = 1
        THROW 51012, N'Cay don vi vuot qua do sau toi da cho phep.', 1;
END;
GO

CREATE TRIGGER dbo.TR_QTDV_KhongChongCheo
ON dbo.QuaTrinhDonVi
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @MaxTime datetime = CONVERT(datetime, '9999-12-31 23:59:59');

    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.QuaTrinhDonVi q
          ON q.MaQuanNhan = i.MaQuanNhan
         AND q.TuLuc <> i.TuLuc
        WHERE i.TuLuc < (CASE WHEN q.DenLuc IS NOT NULL THEN q.DenLuc ELSE @MaxTime END)
          AND q.TuLuc < (CASE WHEN i.DenLuc IS NOT NULL THEN i.DenLuc ELSE @MaxTime END)
    )
        THROW 51013, N'Khoang thoi gian cong tac cua quan nhan khong duoc chong cheo.', 1;
END;
GO

CREATE TRIGGER dbo.TR_TrienKhai_HopLe
ON dbo.TrienKhai
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;

    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.KeHoach k ON k.MaKeHoach = i.MaKeHoach
        WHERE k.MaDonViLap <> i.MaDonViNhan
    )
        THROW 51019, N'Don vi lap ke hoach trien khai phai trung voi don vi nhan phan cong.', 1;

    DECLARE @CoChuTrinh bit = 0;
    ;WITH Chuoi AS (
        SELECT
            i.MaKeHoach AS KeHoachCon,
            cv.MaKeHoach AS KeHoachNguon,
            1 AS DoSau
        FROM inserted i
        JOIN dbo.CongViec cv ON cv.MaCongViec = i.MaCongViecGoc
        WHERE cv.MaKeHoach IS NOT NULL
        UNION ALL
        SELECT
            ch.KeHoachCon,
            cv2.MaKeHoach,
            ch.DoSau + 1
        FROM Chuoi ch
        JOIN dbo.TrienKhai tk ON tk.MaKeHoach = ch.KeHoachNguon
        JOIN dbo.CongViec cv2 ON cv2.MaCongViec = tk.MaCongViecGoc
        WHERE cv2.MaKeHoach IS NOT NULL
          AND ch.KeHoachNguon <> ch.KeHoachCon
          AND ch.DoSau < 32
    )
    SELECT TOP (1) @CoChuTrinh = 1
    FROM Chuoi
    WHERE KeHoachNguon = KeHoachCon OR DoSau >= 32;

    IF @CoChuTrinh = 1
        THROW 51014, N'Chuoi trien khai ke hoach khong duoc tao chu trinh.', 1;
END;
GO

CREATE TRIGGER dbo.TR_CV_ChongChuTrinhTrienKhai
ON dbo.CongViec
AFTER UPDATE
AS
BEGIN
    SET NOCOUNT ON;
    IF NOT EXISTS (SELECT 1 FROM inserted WHERE MaKeHoach IS NOT NULL)
        RETURN;

    DECLARE @CoChuTrinh bit = 0;
    ;WITH Chuoi AS (
        SELECT
            i.MaKeHoach AS KeHoachGoc,
            tk.MaKeHoach AS KeHoachCha,
            1 AS DoSau
        FROM inserted i
        JOIN dbo.PhanCongDonVi p ON p.MaCongViec = i.MaCongViec
        JOIN dbo.TrienKhai tk ON tk.MaCongViecGoc = p.MaCongViec AND tk.MaDonViNhan = p.MaDonVi
        WHERE i.MaKeHoach IS NOT NULL
        UNION ALL
        SELECT
            ch.KeHoachGoc,
            tk2.MaKeHoach,
            ch.DoSau + 1
        FROM Chuoi ch
        JOIN dbo.CongViec cv2 ON cv2.MaKeHoach = ch.KeHoachCha
        JOIN dbo.PhanCongDonVi p2 ON p2.MaCongViec = cv2.MaCongViec
        JOIN dbo.TrienKhai tk2 ON tk2.MaCongViecGoc = p2.MaCongViec AND tk2.MaDonViNhan = p2.MaDonVi
        WHERE ch.KeHoachCha <> ch.KeHoachGoc
          AND ch.DoSau < 32
    )
    SELECT TOP (1) @CoChuTrinh = 1
    FROM Chuoi
    WHERE KeHoachCha = KeHoachGoc OR DoSau >= 32;

    IF @CoChuTrinh = 1
        THROW 51015, N'Cap nhat ke hoach cho cong viec tao chu trinh trien khai.', 1;
END;
GO

CREATE TRIGGER dbo.TR_HS_HopLe
ON dbo.HoSoDeXuat
AFTER INSERT
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.CongViec c ON c.MaCongViec = i.MaCongViec
        WHERE c.Loai <> 'DOTXUAT'
    )
        THROW 51017, N'Ho so de xuat theo cong viec chi ap dung cho viec DOTXUAT.', 1;
END;
GO

/* Moi cong viec khi da giao phai co dung mot don vi CHU TRI */
CREATE TRIGGER dbo.TR_PCDV_PhaiCoChuTri
ON dbo.PhanCongDonVi
AFTER INSERT, UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (
        SELECT 1
        FROM (
            SELECT MaCongViec FROM inserted
            UNION
            SELECT MaCongViec FROM deleted
        ) b
        WHERE EXISTS (SELECT 1 FROM dbo.PhanCongDonVi p WHERE p.MaCongViec = b.MaCongViec)
          AND NOT EXISTS (
              SELECT 1
              FROM dbo.PhanCongDonVi p
              WHERE p.MaCongViec = b.MaCongViec
                AND p.VaiTro = 'CHUTRI'
          )
    )
        THROW 51020, N'Moi cong viec khi giao phai co dung mot don vi CHU TRI.', 1;
END;
GO

/* Viec nho con phai thuoc cung phan cong don vi va khong tao chu trinh */
CREATE TRIGGER dbo.TR_VN_HopLe
ON dbo.ViecNho
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;

    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.ViecNho p ON p.MaViecNho = i.MaViecNhoCha
        WHERE p.MaCongViec <> i.MaCongViec
           OR p.MaDonVi <> i.MaDonVi
           OR i.BatDau < p.BatDau
           OR i.KetThuc > p.KetThuc
    )
        THROW 51022, N'Viec nho cha phai cung cong viec, don vi va bao trum thoi gian viec con.', 1;

    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.CongViec c ON c.MaCongViec = i.MaCongViec
        WHERE i.BatDau < c.BatDau OR i.KetThuc > c.KetThuc
    )
        THROW 51023, N'Thoi gian viec nho phai nam trong thoi gian cong viec goc.', 1;

    DECLARE @CoLoi bit = 0;
    ;WITH Cay AS (
        SELECT
            i.MaViecNho    AS NutGoc,
            v.MaViecNhoCha AS NutHienTai,
            1              AS DoSau
        FROM inserted i
        JOIN dbo.ViecNho v ON v.MaViecNho = i.MaViecNho
        WHERE v.MaViecNhoCha IS NOT NULL
        UNION ALL
        SELECT
            c.NutGoc,
            p.MaViecNhoCha,
            c.DoSau + 1
        FROM Cay c
        JOIN dbo.ViecNho p ON p.MaViecNho = c.NutHienTai
        WHERE p.MaViecNhoCha IS NOT NULL
          AND c.NutHienTai <> c.NutGoc
          AND c.DoSau < 32
    )
    SELECT TOP (1) @CoLoi = 1
    FROM Cay
    WHERE NutHienTai = NutGoc OR DoSau >= 32;

    IF @CoLoi = 1
        THROW 51021, N'Chuoi chia nho cong viec khong duoc tao chu trinh.', 1;
END;
GO


/* 2.5. Trigger bao ve tinh bat bien cua bang dexuat.LichSuXuLyDeXuat */
CREATE TRIGGER dexuat.TR_LSXLDX_ChiThem
ON dexuat.LichSuXuLyDeXuat
AFTER UPDATE, DELETE
AS
BEGIN
    SET NOCOUNT ON;
    IF EXISTS (SELECT 1 FROM deleted)
        THROW 51007, N'LichSuXuLyDeXuat chi cho phep them moi, khong duoc sua hoac xoa.', 1;
END;
GO

/* ============================================================================
   PHAN 3. VIEW VA HAM TRA CUU
   ============================================================================ */

CREATE VIEW dbo.vBaoCaoTapTheMoiNhat
AS
WITH X AS (
    SELECT
        b.*,
        ROW_NUMBER() OVER (
            PARTITION BY b.MaCongViec, b.MaDonVi
            ORDER BY b.LanBaoCao DESC, b.MaBaoCao DESC
        ) AS rn
    FROM dbo.BaoCaoTapThe b
)
SELECT
    MaBaoCao, MaCongViec, MaDonVi, LanBaoCao,
    ThucTeLuc, KetQua, LyDo, NoiDung, MaNguoiNhap, NhapLuc
FROM X
WHERE rn = 1;
GO

CREATE VIEW dbo.vBaoCaoCaNhanMoiNhat
AS
WITH X AS (
    SELECT
        b.*,
        vn.MaCongViec,
        vn.MaDonVi,
        ROW_NUMBER() OVER (
            PARTITION BY b.MaViecNho, b.MaQuanNhan
            ORDER BY b.LanBaoCao DESC, b.MaBaoCaoCaNhan DESC
        ) AS rn
    FROM dbo.BaoCaoCaNhan b
    JOIN dbo.ViecNho vn ON vn.MaViecNho = b.MaViecNho
)
SELECT
    MaBaoCaoCaNhan, MaViecNho, MaCongViec, MaDonVi, MaQuanNhan, LanBaoCao,
    KetQua, LyDo, NoiDung, ThucTeLuc, MaNguoiNhap, NhapLuc
FROM X
WHERE rn = 1;
GO

/* Truy vet moi viec nho ve phan cong don vi va cong viec goc */
CREATE VIEW dbo.vTruyVetViecNho
AS
SELECT
    vn.MaViecNho,
    vn.MaViecNhoCha,
    vn.TenViecNho,
    vn.NoiDung          AS NoiDungViecNho,
    vn.BatDau           AS BatDauViecNho,
    vn.KetThuc          AS KetThucViecNho,
    pc.MaDonVi          AS MaDonViChiaViec,
    dv.KyHieu           AS KyHieuDonViChia,
    dv.TenDonVi         AS TenDonViChia,
    pc.VaiTro           AS VaiTroDonVi,
    pc.NoiDungPhanViec,
    cv.MaCongViec       AS MaCongViecGoc,
    cv.SoCongViec       AS SoCongViecGoc,
    cv.TenCongViec      AS TenCongViecGoc,
    pccn.MaQuanNhan,
    qn.SoHieu           AS SoHieuQuanNhan,
    qn.HoTen            AS HoTenQuanNhan
FROM dbo.ViecNho vn
JOIN dbo.PhanCongDonVi pc ON pc.MaCongViec = vn.MaCongViec AND pc.MaDonVi = vn.MaDonVi
JOIN dbo.DonVi dv         ON dv.MaDonVi = pc.MaDonVi
JOIN dbo.CongViec cv      ON cv.MaCongViec = vn.MaCongViec
LEFT JOIN dbo.PhanCongCaNhan pccn ON pccn.MaViecNho = vn.MaViecNho
LEFT JOIN dbo.QuanNhan qn         ON qn.MaQuanNhan = pccn.MaQuanNhan;
GO

CREATE VIEW dbo.vTrangThaiHoSo
AS
WITH X AS (
    SELECT
        h.MaHoSo,
        l.HanhDong,
        l.MaDonViXuLy,
        l.MaDonViNhan,
        l.ThoiDiem,
        ROW_NUMBER() OVER (PARTITION BY h.MaHoSo ORDER BY l.SoBuoc DESC) AS rn
    FROM dbo.HoSoDeXuat h
    LEFT JOIN dbo.LichSuDuyet l ON l.MaHoSo = h.MaHoSo
)
SELECT
    MaHoSo,
    (CASE WHEN HanhDong IS NOT NULL THEN HanhDong ELSE 'MOI' END) AS HanhDongCuoi,
    MaDonViXuLy,
    MaDonViNhan,
    ThoiDiem
FROM X
WHERE rn = 1;
GO

CREATE VIEW dbo.vPhanCongChuaBaoCao
AS
SELECT
    p.MaCongViec,
    p.MaDonVi,
    c.TenCongViec,
    c.BatDau,
    c.KetThuc
FROM dbo.PhanCongDonVi p
JOIN dbo.CongViec c ON c.MaCongViec = p.MaCongViec
WHERE NOT EXISTS (
    SELECT 1
    FROM dbo.BaoCaoTapThe b
    WHERE b.MaCongViec = p.MaCongViec
      AND b.MaDonVi = p.MaDonVi
);
GO

CREATE FUNCTION dbo.fnXungDotDaGhiNhan (
    @Tu  datetime,
    @Den datetime
)
RETURNS TABLE
AS
RETURN
(
    SELECT
        q.MaQuanNhan,
        q.SoHieu,
        q.HoTen,
        CASE
            WHEN EXISTS (
                SELECT 1
                FROM dbo.LichBan b
                WHERE b.MaQuanNhan = q.MaQuanNhan
                  AND b.LoaiBan = 'CUNG'
                  AND b.BatDau < @Den
                  AND @Tu < b.KetThuc
            ) THEN 'CUNG'
            WHEN EXISTS (
                SELECT 1
                FROM dbo.LichBan b
                WHERE b.MaQuanNhan = q.MaQuanNhan
                  AND b.LoaiBan = 'MEM'
                  AND b.BatDau < @Den
                  AND @Tu < b.KetThuc
            )
            OR EXISTS (
                SELECT 1
                FROM dbo.PhanCongCaNhan p
                JOIN dbo.ViecNho vn ON vn.MaViecNho = p.MaViecNho
                WHERE p.MaQuanNhan = q.MaQuanNhan
                  AND vn.BatDau < @Den
                  AND @Tu < vn.KetThuc
            ) THEN 'MEM'
            ELSE 'KHONG_GHI_NHAN'
        END AS XungDot
    FROM dbo.QuanNhan q
    WHERE q.HoatDong = 1
      AND @Tu < @Den
);
GO

/* Tra cuu toan bo quyen hieu luc cua mot tai khoan (tu dong bung don vi con khi BaoGomCapDuoi = 1) */
CREATE FUNCTION dbo.fnQuyenHieuLucTaiKhoan (
    @MaTaiKhoan int
)
RETURNS TABLE
AS
RETURN
(
    WITH CayQuyen AS (
        SELECT
            cq.MaChucNang,
            cq.MaDonViPhamVi AS MaDonVi,
            cq.BaoGomCapDuoi,
            0 AS DoSau
        FROM dbo.CapQuyen cq
        JOIN dbo.TaiKhoan tk ON tk.MaTaiKhoan = cq.MaTaiKhoan
        JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = tk.MaQuanNhan
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND tk.Khoa = 0
          AND qn.HoatDong = 1
        UNION ALL
        SELECT
            c.MaChucNang,
            d.MaDonVi,
            c.BaoGomCapDuoi,
            c.DoSau + 1
        FROM CayQuyen c
        JOIN dbo.DonVi d ON d.MaDonViCha = c.MaDonVi
        WHERE c.BaoGomCapDuoi = 1
          AND d.HoatDong = 1
          AND c.DoSau < 16
    )
    SELECT DISTINCT
        c.MaChucNang,
        cn.TenChucNang,
        d.MaDonVi,
        d.KyHieu AS KyHieuDonVi,
        d.TenDonVi,
        d.CapDonVi
    FROM CayQuyen c
    JOIN dbo.ChucNang cn ON cn.MaChucNang = c.MaChucNang
    JOIN dbo.DonVi d     ON d.MaDonVi = c.MaDonVi
    WHERE d.HoatDong = 1
);
GO

/* ============================================================================
   PHAN 4. THU TUC NGHIEP VU TRONG GIAO DICH AN TOAN
   Luu y: MaTaiKhoan phai duoc anh xa tu phien dang nhap tin cay o tang ung dung.
   ============================================================================ */

/* 4.1. Sinh cong viec dinh ky tu LichDinhKy theo khoang ngay (tinh theo chuan ISO Thu 2=1..CN=7) */
CREATE PROCEDURE dbo.spSinhCongViecDinhKy
    @TuNgay            date,
    @DenNgay           date,
    @MaTaiKhoan        int,
    @MaDonVi           int = NULL,
    @TuDongGiaoDonVi   bit = 1,
    @SoViecTaoRa       int = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF @TuNgay IS NULL OR @DenNgay IS NULL OR @TuNgay > @DenNgay
            THROW 51140, N'Khoang ngay sinh lich dinh ky khong hop le.', 1;
        IF DATEDIFF(DAY, @TuNgay, @DenNgay) > 366
            THROW 51141, N'Chi cho phep sinh lich toi da 366 ngay moi lan.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51142, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        IF @MaDonVi IS NOT NULL
        BEGIN
            DECLARE @CoQuyenDV bit = 0;
            ;WITH ToTien AS (
                SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonVi
                UNION ALL
                SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
                FROM ToTien t
                JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
                WHERE t.DoSau < 16
            )
            SELECT @CoQuyenDV = 1
            FROM ToTien tt
            JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
            WHERE cq.MaTaiKhoan = @MaTaiKhoan
              AND cq.MaChucNang = 'SINH_LICH_DINH_KY'
              AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

            IF @CoQuyenDV = 0
                THROW 51143, N'Khong co quyen sinh lich dinh ky cho don vi nay.', 1;
        END;

        DECLARE @DonViChoPhep TABLE (MaDonVi int PRIMARY KEY);

        ;WITH CayQuyen AS (
            SELECT cq.MaDonViPhamVi AS MaDonVi, cq.BaoGomCapDuoi, 0 AS DoSau
            FROM dbo.CapQuyen cq
            WHERE cq.MaTaiKhoan = @MaTaiKhoan
              AND cq.MaChucNang = 'SINH_LICH_DINH_KY'
            UNION ALL
            SELECT d.MaDonVi, cq.BaoGomCapDuoi, cq.DoSau + 1
            FROM CayQuyen cq
            JOIN dbo.DonVi d ON d.MaDonViCha = cq.MaDonVi
            WHERE cq.BaoGomCapDuoi = 1
              AND cq.DoSau < 16
        )
        INSERT INTO @DonViChoPhep (MaDonVi)
        SELECT DISTINCT MaDonVi
        FROM CayQuyen
        WHERE @MaDonVi IS NULL OR MaDonVi = @MaDonVi;

        IF NOT EXISTS (SELECT 1 FROM @DonViChoPhep)
            THROW 51143, N'Tai khoan khong co quyen sinh lich dinh ky.', 1;

        DECLARE @NgayList TABLE (
            Ngay   date PRIMARY KEY,
            ThuISO tinyint NOT NULL
        );

        DECLARE @NgayDuyet date = @TuNgay;
        WHILE @NgayDuyet <= @DenNgay
        BEGIN
            INSERT INTO @NgayList (Ngay, ThuISO)
            VALUES (
                @NgayDuyet,
                CASE WHEN DATEPART(WEEKDAY, @NgayDuyet) = 1 THEN 7 ELSE DATEPART(WEEKDAY, @NgayDuyet) - 1 END
            );
            SET @NgayDuyet = DATEADD(DAY, 1, @NgayDuyet);
        END;

        DECLARE @SoTruoc int = 0;
        DECLARE @SoSau   int = 0;
        SELECT @SoTruoc = COUNT(*) FROM dbo.CongViec;

        INSERT INTO dbo.CongViec (
            SoCongViec, MaKeHoach, MaDonViQuanLy, TenCongViec, NoiDung,
            Loai, MaLich, NgayLich, CheDoDanhGia, BatDau, KetThuc, PhatSinhLuc, MaNguoiNhap
        )
        SELECT
            N'TX-' + CONVERT(nvarchar(20), l.MaLich) + N'-' + CONVERT(nvarchar(8), n.Ngay, 112),
            NULL,
            l.MaDonVi,
            m.TenMau + N' (' + CONVERT(nvarchar(10), n.Ngay, 23) + N')',
            m.NoiDungMau,
            'THUONGXUYEN',
            l.MaLich,
            n.Ngay,
            m.CheDoDanhGia,
            DATEADD(SECOND, DATEDIFF(SECOND, CAST('00:00:00' AS time), l.GioBatDau), CAST(n.Ngay AS datetime)),
            DATEADD(SECOND, DATEDIFF(SECOND, CAST('00:00:00' AS time), l.GioKetThuc), CAST(n.Ngay AS datetime)),
            NULL,
            @MaTaiKhoan
        FROM dbo.LichDinhKy l
        JOIN dbo.MauCongViec m ON m.MaMau = l.MaMau
        JOIN dbo.DonVi dv ON dv.MaDonVi = l.MaDonVi AND dv.HoatDong = 1
        JOIN @DonViChoPhep p ON p.MaDonVi = l.MaDonVi
        JOIN @NgayList n ON n.ThuISO = l.ThuTrongTuan
        WHERE l.HoatDong = 1
          AND n.Ngay >= l.TuNgay
          AND (l.DenNgay IS NULL OR n.Ngay <= l.DenNgay)
          AND NOT EXISTS (
              SELECT 1
              FROM dbo.CongViec c
              WHERE c.MaLich = l.MaLich
                AND c.NgayLich = n.Ngay
          );

        SELECT @SoSau = COUNT(*) FROM dbo.CongViec;
        SET @SoViecTaoRa = @SoSau - @SoTruoc;

        IF @TuDongGiaoDonVi = 1 AND @SoViecTaoRa > 0
        BEGIN
            INSERT INTO dbo.PhanCongDonVi (MaCongViec, MaDonVi, VaiTro, MaDonViGiao, NoiDungPhanViec)
            SELECT cv.MaCongViec, cv.MaDonViQuanLy, 'CHUTRI', cv.MaDonViQuanLy, cv.NoiDung
            FROM dbo.CongViec cv
            JOIN @DonViChoPhep p ON p.MaDonVi = cv.MaDonViQuanLy
            WHERE cv.Loai = 'THUONGXUYEN'
              AND cv.NgayLich BETWEEN @TuNgay AND @DenNgay
              AND NOT EXISTS (
                  SELECT 1
                  FROM dbo.PhanCongDonVi pc
                  WHERE pc.MaCongViec = cv.MaCongViec
                    AND pc.VaiTro = 'CHUTRI'
              );
        END;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'SINH_LICH',
            'LICH_DINH_KY',
            CASE WHEN @MaDonVi IS NOT NULL THEN CONVERT(nvarchar(100), @MaDonVi) ELSE N'TAT_CA' END,
            CONVERT(nvarchar(10), @TuNgay, 23) + N'..' + CONVERT(nvarchar(10), @DenNgay, 23) + N' | So viec: ' + CONVERT(nvarchar(20), @SoViecTaoRa)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.2. Trinh ho so de xuat phe duyet (KeHoach hoac CongViec DOTXUAT) */
CREATE PROCEDURE dbo.spTrinhHoSo
    @MaKeHoach      int = NULL,
    @MaCongViec     int = NULL,
    @MaNguoiTrinh   int,
    @MaDonViNhanDau int,
    @MaHoSoOut      bigint = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF (@MaKeHoach IS NULL AND @MaCongViec IS NULL)
           OR (@MaKeHoach IS NOT NULL AND @MaCongViec IS NOT NULL)
            THROW 51120, N'Ho so phai gan dung mot ke hoach hoac mot cong viec.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaNguoiTrinh AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51121, N'Tai khoan trinh ho so khong hop le.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonViNhanDau AND HoatDong = 1)
            THROW 51122, N'Don vi nhan dau khong ton tai hoac da ngung hoat dong.', 1;

        DECLARE @DonViNguon int;

        IF @MaKeHoach IS NOT NULL
        BEGIN
            SELECT @DonViNguon = MaDonViLap
            FROM dbo.KeHoach
            WHERE MaKeHoach = @MaKeHoach;

            IF @DonViNguon IS NULL
                THROW 51123, N'Ke hoach khong ton tai.', 1;

            IF NOT EXISTS (SELECT 1 FROM dbo.CongViec WHERE MaKeHoach = @MaKeHoach)
                THROW 51124, N'Ke hoach chua co cong viec nao de trinh.', 1;

            IF EXISTS (SELECT 1 FROM dbo.HoSoDeXuat WHERE MaKeHoach = @MaKeHoach)
                THROW 51125, N'Ke hoach da duoc trinh ho so truoc do.', 1;
        END
        ELSE
        BEGIN
            DECLARE @LoaiCV varchar(15);
            SELECT @DonViNguon = MaDonViQuanLy, @LoaiCV = Loai
            FROM dbo.CongViec
            WHERE MaCongViec = @MaCongViec;

            IF @DonViNguon IS NULL
                THROW 51123, N'Cong viec khong ton tai.', 1;

            IF @LoaiCV <> 'DOTXUAT'
                THROW 51128, N'Chi cong viec DOTXUAT moi trinh ho so doc lap.', 1;

            IF EXISTS (SELECT 1 FROM dbo.HoSoDeXuat WHERE MaCongViec = @MaCongViec)
                THROW 51125, N'Cong viec da duoc trinh ho so truoc do.', 1;
        END;

        DECLARE @CoQuyen bit = 0;
        DECLARE @HopLeDich bit = 0;

        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @DonViNguon
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT
            @CoQuyen = MAX(CASE
                WHEN cq.MaTaiKhoan = @MaNguoiTrinh
                 AND cq.MaChucNang = 'TRINH_HO_SO'
                 AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1)
                THEN 1 ELSE 0 END),
            @HopLeDich = MAX(CASE WHEN tt.MaDonVi = @MaDonViNhanDau THEN 1 ELSE 0 END)
        FROM ToTien tt
        LEFT JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi;

        IF (CASE WHEN @CoQuyen IS NOT NULL THEN @CoQuyen ELSE 0 END) = 0
            THROW 51126, N'Khong co quyen trinh ho so trong pham vi don vi.', 1;

        IF (CASE WHEN @HopLeDich IS NOT NULL THEN @HopLeDich ELSE 0 END) = 0
            THROW 51127, N'Don vi nhan dau phai la don vi lap hoac cap tren truc tiep/gian tiep.', 1;

        INSERT INTO dbo.HoSoDeXuat (MaKeHoach, MaCongViec, MaNguoiTrinh, MaDonViNhanDau)
        VALUES (@MaKeHoach, @MaCongViec, @MaNguoiTrinh, @MaDonViNhanDau);

        SET @MaHoSoOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.LichSuDuyet (MaHoSo, SoBuoc, MaNguoiXuLy, MaDonViXuLy, HanhDong, MaDonViNhan, YKien)
        VALUES (@MaHoSoOut, 1, @MaNguoiTrinh, @DonViNguon, 'TRINH', NULL, N'Đã trình hồ sơ phê duyệt.');

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaNguoiTrinh,
            'TRINH_HO_SO',
            'HO_SO',
            CONVERT(nvarchar(100), @MaHoSoOut),
            N'Don vi nhan dau: ' + CONVERT(nvarchar(200), @MaDonViNhanDau)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.3. Xu ly ho so de xuat (TIEPNHAN, CHUYEN, DUYET, TUCHOI) */
CREATE PROCEDURE dbo.spXuLyHoSo
    @MaHoSo      bigint,
    @MaTaiKhoan  int,
    @MaDonViXuLy int,
    @HanhDong    varchar(10),
    @MaDonViNhan int = NULL,
    @YKien       nvarchar(2000) = NULL
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        DECLARE @DonViCho int, @DonViCuoi int, @Lan int, @Cuoi varchar(10);
        DECLARE @ThoiDiemCuoi datetime2(3), @ThoiDiem datetime2(3);

        SELECT @DonViCho = MaDonViNhanDau
        FROM dbo.HoSoDeXuat
        WHERE MaHoSo = @MaHoSo;

        IF @DonViCho IS NULL
            THROW 51110, N'Ho so khong ton tai.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51111, N'Tai khoan khong hop le.', 1;

        IF @HanhDong IS NULL OR @HanhDong NOT IN ('TIEPNHAN', 'CHUYEN', 'DUYET', 'TUCHOI')
            THROW 51112, N'Hanh dong khong hop le.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonViXuLy AND HoatDong = 1)
            THROW 51119, N'Don vi xu ly khong hoat dong.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.fnQuyenHieuLucTaiKhoan(@MaTaiKhoan) q
            WHERE q.MaChucNang = 'XU_LY_HO_SO'
              AND q.MaDonVi = @MaDonViXuLy
        )
            THROW 51113, N'Khong co quyen xu ly ho so tai don vi.', 1;

        SELECT TOP (1)
            @Cuoi = HanhDong,
            @DonViCuoi = MaDonViXuLy,
            @ThoiDiemCuoi = ThoiDiem
        FROM dbo.LichSuDuyet
        WHERE MaHoSo = @MaHoSo
        ORDER BY SoBuoc DESC;

        IF @Cuoi IN ('DUYET', 'TUCHOI')
        BEGIN
            IF @HanhDong NOT IN ('DUYET', 'TUCHOI')
                THROW 51114, N'Ho so da ket thuc; chi co the sua lai quyet dinh tai don vi da xu ly.', 1;
            SET @DonViCho = @DonViCuoi;
        END;

        IF @HanhDong = 'TIEPNHAN' AND @Cuoi = 'TIEPNHAN'
            THROW 51119, N'Ho so da duoc tiep nhan o buoc hien tai.', 1;

        SELECT TOP (1) @DonViCho = MaDonViNhan
        FROM dbo.LichSuDuyet
        WHERE MaHoSo = @MaHoSo
          AND HanhDong = 'CHUYEN'
        ORDER BY SoBuoc DESC;

        IF @DonViCho <> @MaDonViXuLy
            THROW 51115, N'Ho so dang cho don vi khac xu ly.', 1;

        IF @HanhDong = 'CHUYEN' AND (@MaDonViNhan IS NULL OR @MaDonViNhan = @MaDonViXuLy)
            THROW 51116, N'Chuyen ho so can don vi nhan khac.', 1;

        IF @HanhDong <> 'CHUYEN' AND @MaDonViNhan IS NOT NULL
            THROW 51117, N'Chi hanh dong CHUYEN duoc co don vi nhan.', 1;

        IF @HanhDong = 'CHUYEN'
           AND NOT EXISTS (
               SELECT 1
               FROM dbo.DonVi dvCon
               JOIN dbo.DonVi dvCha ON dvCha.MaDonVi = dvCon.MaDonViCha
               WHERE dvCon.MaDonVi = @MaDonViXuLy
                 AND dvCon.MaDonViCha = @MaDonViNhan
                 AND dvCha.HoatDong = 1
           )
            THROW 51118, N'Ho so chi duoc chuyen len don vi cha truc tiep dang hoat dong.', 1;

        SELECT @Lan = (CASE WHEN MAX(SoBuoc) IS NOT NULL THEN MAX(SoBuoc) ELSE 0 END) + 1
        FROM dbo.LichSuDuyet
        WHERE MaHoSo = @MaHoSo;

        SET @ThoiDiem = CONVERT(datetime2(3), GETDATE());
        IF @ThoiDiemCuoi IS NOT NULL AND @ThoiDiem <= @ThoiDiemCuoi
            SET @ThoiDiem = DATEADD(millisecond, 1, @ThoiDiemCuoi);

        INSERT INTO dbo.LichSuDuyet (MaHoSo, SoBuoc, MaNguoiXuLy, MaDonViXuLy, HanhDong, MaDonViNhan, ThoiDiem, YKien)
        VALUES (@MaHoSo, @Lan, @MaTaiKhoan, @MaDonViXuLy, @HanhDong, @MaDonViNhan, @ThoiDiem, @YKien);

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, @HanhDong, 'HO_SO', CONVERT(nvarchar(100), @MaHoSo), @YKien);

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.4. Phan cong don vi cho cong viec da duyet hoac thuong xuyen:
        - Moi cong viec khi giao phai co dung 1 don vi CHU TRI va >=0 don vi PHOI HOP.
        - Ghi ro NoiDungPhanViec cua tung don vi nhan va MaDonViGiao (ben giao).
        - Don vi CHU TRI co quyen giao phan viec cho cac don vi PHOI HOP. */
CREATE PROCEDURE dbo.spPhanCongDonVi
    @MaCongViec      int,
    @MaDonVi         int,
    @VaiTro          varchar(10),
    @NoiDungPhanViec nvarchar(2000),
    @MaNguoiPhuTrach int = NULL,
    @MaTaiKhoan      int,
    @MaDonViGiao     int = NULL
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51130, N'Tai khoan khong hop le.', 1;

        IF @VaiTro IS NULL OR @VaiTro NOT IN ('CHUTRI', 'PHOIHOP')
            THROW 51131, N'Vai tro phan cong don vi khong hop le.', 1;

        IF @NoiDungPhanViec IS NULL OR LEN(LTRIM(RTRIM(@NoiDungPhanViec))) = 0
            THROW 51170, N'Phai ghi ro noi dung phan viec cua don vi nhan.', 1;

        DECLARE @MaDonViQuanLy int;
        SELECT @MaDonViQuanLy = MaDonViQuanLy
        FROM dbo.CongViec
        WHERE MaCongViec = @MaCongViec;

        IF @MaDonViQuanLy IS NULL
            THROW 51132, N'Cong viec khong ton tai.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CongViec c
            WHERE c.MaCongViec = @MaCongViec
              AND (
                  (c.Loai = 'THUONGXUYEN' AND EXISTS (
                      SELECT 1 FROM dbo.LichDinhKy l WHERE l.MaLich = c.MaLich AND l.HoatDong = 1
                  ))
                  OR (c.Loai <> 'THUONGXUYEN' AND EXISTS (
                      SELECT 1
                      FROM dbo.HoSoDeXuat h
                      JOIN dbo.vTrangThaiHoSo v ON v.MaHoSo = h.MaHoSo
                      WHERE v.HanhDongCuoi = 'DUYET'
                        AND (h.MaCongViec = c.MaCongViec OR h.MaKeHoach = c.MaKeHoach)
                  ))
              )
        )
            THROW 51133, N'Chi duoc phan cong cong viec da duyet hoac lich thuong xuyen con hieu luc.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonVi AND HoatDong = 1)
            THROW 51134, N'Don vi nhan phan cong khong ton tai hoac da ngung hoat dong.', 1;

        IF @MaNguoiPhuTrach IS NOT NULL
           AND NOT EXISTS (SELECT 1 FROM dbo.QuanNhan WHERE MaQuanNhan = @MaNguoiPhuTrach AND HoatDong = 1)
            THROW 51135, N'Quan nhan phu trach khong ton tai hoac da ngung hoat dong.', 1;

        IF EXISTS (SELECT 1 FROM dbo.PhanCongDonVi WHERE MaCongViec = @MaCongViec AND MaDonVi = @MaDonVi)
            THROW 51137, N'Don vi da duoc phan cong cong viec nay.', 1;

        DECLARE @MaDonViChuTri int;
        SELECT @MaDonViChuTri = MaDonVi
        FROM dbo.PhanCongDonVi
        WHERE MaCongViec = @MaCongViec AND VaiTro = 'CHUTRI';

        IF @VaiTro = 'CHUTRI' AND @MaDonViChuTri IS NOT NULL
            THROW 51138, N'Moi cong viec chi co toi da mot don vi CHU TRI.', 1;

        IF @VaiTro = 'PHOIHOP' AND @MaDonViChuTri IS NULL
            THROW 51138, N'Phai giao don vi CHU TRI truoc khi giao don vi PHOI HOP.', 1;

        DECLARE @CoQuyenQuanLy bit = 0, @CoQuyenChuTri bit = 0, @HopLeDVGiao bit = 0;

        ;WITH ToTienQL AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonViQuanLy
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTienQL t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT
            @CoQuyenQuanLy = MAX(CASE
                WHEN cq.MaTaiKhoan = @MaTaiKhoan
                 AND cq.MaChucNang = 'PHAN_CONG'
                 AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1)
                THEN 1 ELSE 0 END),
            @HopLeDVGiao = MAX(CASE
                WHEN @MaDonViGiao IS NOT NULL AND tt.MaDonVi = @MaDonViGiao
                THEN 1 ELSE 0 END)
        FROM ToTienQL tt
        LEFT JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi;

        IF @MaDonViChuTri IS NOT NULL
        BEGIN
            ;WITH ToTienCT AS (
                SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonViChuTri
                UNION ALL
                SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
                FROM ToTienCT t
                JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
                WHERE t.DoSau < 16
            )
            SELECT @CoQuyenChuTri = 1
            FROM ToTienCT tt
            JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
            WHERE cq.MaTaiKhoan = @MaTaiKhoan
              AND cq.MaChucNang = 'PHAN_CONG'
              AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);
        END;

        IF @VaiTro = 'CHUTRI'
        BEGIN
            IF (CASE WHEN @CoQuyenQuanLy IS NOT NULL THEN @CoQuyenQuanLy ELSE 0 END) = 0
                THROW 51136, N'Khong co quyen giao don vi CHU TRI cho cong viec nay.', 1;

            IF @MaDonViGiao IS NULL
                SET @MaDonViGiao = @MaDonViQuanLy;
            ELSE IF (CASE WHEN @HopLeDVGiao IS NOT NULL THEN @HopLeDVGiao ELSE 0 END) = 0
                THROW 51171, N'Don vi giao viec CHU TRI khong hop le.', 1;
        END
        ELSE
        BEGIN
            IF (CASE WHEN @CoQuyenChuTri IS NOT NULL THEN @CoQuyenChuTri ELSE 0 END) = 0 AND (CASE WHEN @CoQuyenQuanLy IS NOT NULL THEN @CoQuyenQuanLy ELSE 0 END) = 0
                THROW 51136, N'Chi don vi CHU TRI hoac cap quan ly moi duoc giao phan viec PHOI HOP.', 1;

            IF @MaDonViGiao IS NULL
                SET @MaDonViGiao = CASE WHEN @CoQuyenChuTri = 1 THEN @MaDonViChuTri ELSE @MaDonViQuanLy END;
            ELSE
            BEGIN
                IF NOT (@MaDonViGiao = @MaDonViChuTri OR (CASE WHEN @HopLeDVGiao IS NOT NULL THEN @HopLeDVGiao ELSE 0 END) = 1)
                    THROW 51171, N'Don vi giao phan viec PHOI HOP phai la don vi CHU TRI hoac don vi quan ly.', 1;

                DECLARE @CoQuyenDVGiao bit = 0;
                ;WITH ToTienG AS (
                    SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonViGiao
                    UNION ALL
                    SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
                    FROM ToTienG t
                    JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
                    WHERE t.DoSau < 16
                )
                SELECT @CoQuyenDVGiao = 1
                FROM ToTienG tt
                JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
                WHERE cq.MaTaiKhoan = @MaTaiKhoan
                  AND cq.MaChucNang = 'PHAN_CONG'
                  AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

                IF @CoQuyenDVGiao = 0
                    THROW 51136, N'Khong co quyen phan cong duoi danh nghia don vi giao da chon.', 1;
            END;
        END;

        IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonViGiao AND HoatDong = 1)
            THROW 51171, N'Don vi giao viec khong ton tai hoac da ngung hoat dong.', 1;

        INSERT INTO dbo.PhanCongDonVi (MaCongViec, MaDonVi, VaiTro, MaDonViGiao, NoiDungPhanViec, MaNguoiPhuTrach)
        VALUES (@MaCongViec, @MaDonVi, @VaiTro, @MaDonViGiao, @NoiDungPhanViec, @MaNguoiPhuTrach);

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'PHAN_CONG_DV',
            'PHAN_CONG_DON_VI',
            CONVERT(nvarchar(200), @MaCongViec) + N':' + CONVERT(nvarchar(200), @MaDonVi),
            CONVERT(nvarchar(200), @VaiTro) + N' | Giao boi DV=' + CONVERT(nvarchar(200), @MaDonViGiao)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.4b. Chia nho nhiem vu cua don vi nhan viec (ca CHU TRI lan PHOI HOP) */
CREATE PROCEDURE dbo.spChiaViecNho
    @MaCongViec   int,
    @MaDonVi      int,
    @MaViecNhoCha int = NULL,
    @TenViecNho   nvarchar(250),
    @NoiDung      nvarchar(2000),
    @BatDau       datetime,
    @KetThuc      datetime,
    @MaTaiKhoan   int,
    @MaViecNhoOut int = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51130, N'Tai khoan khong hop le.', 1;

        IF @TenViecNho IS NULL OR LEN(LTRIM(RTRIM(@TenViecNho))) = 0
           OR @NoiDung IS NULL OR LEN(LTRIM(RTRIM(@NoiDung))) = 0
           OR @BatDau IS NULL OR @KetThuc IS NULL OR @BatDau >= @KetThuc
            THROW 51174, N'Ten, noi dung hoac khoang thoi gian viec nho khong hop le.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CongViec c
            WHERE c.MaCongViec = @MaCongViec
              AND @BatDau >= c.BatDau
              AND @KetThuc <= c.KetThuc
        )
            THROW 51175, N'Khoang thoi gian viec nho phai nam trong thoi gian cong viec goc.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.PhanCongDonVi
            WHERE MaCongViec = @MaCongViec AND MaDonVi = @MaDonVi
        )
            THROW 51101, N'Don vi chua duoc phan cong cong viec nay de chia viec nho.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CongViec c
            WHERE c.MaCongViec = @MaCongViec
              AND (
                  (c.Loai = 'THUONGXUYEN' AND EXISTS (
                      SELECT 1 FROM dbo.LichDinhKy l
                      WHERE l.MaLich = c.MaLich AND l.HoatDong = 1
                        AND c.NgayLich >= l.TuNgay
                        AND (l.DenNgay IS NULL OR c.NgayLich <= l.DenNgay)
                  ))
                  OR (c.Loai <> 'THUONGXUYEN' AND EXISTS (
                      SELECT 1
                      FROM dbo.HoSoDeXuat h
                      JOIN dbo.vTrangThaiHoSo v ON v.MaHoSo = h.MaHoSo
                      WHERE v.HanhDongCuoi = 'DUYET'
                        AND (h.MaCongViec = c.MaCongViec OR h.MaKeHoach = c.MaKeHoach)
                  ))
              )
        )
            THROW 51133, N'Cong viec goc chua duoc phe duyet hoac lich khong hieu luc.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonVi
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND cq.MaChucNang = 'PHAN_CONG'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51136, N'Khong co quyen chia nho nhiem vu trong pham vi don vi nay.', 1;

        IF @MaViecNhoCha IS NOT NULL
           AND NOT EXISTS (
               SELECT 1
               FROM dbo.ViecNho
               WHERE MaViecNho = @MaViecNhoCha
                 AND MaCongViec = @MaCongViec
                 AND MaDonVi = @MaDonVi
                 AND @BatDau >= BatDau
                 AND @KetThuc <= KetThuc
           )
            THROW 51173, N'Viec nho cha phai cung cong viec, don vi va bao trum thoi gian viec con.', 1;

        INSERT INTO dbo.ViecNho (MaCongViec, MaDonVi, MaViecNhoCha, TenViecNho, NoiDung, BatDau, KetThuc, MaNguoiTao)
        VALUES (@MaCongViec, @MaDonVi, @MaViecNhoCha, @TenViecNho, @NoiDung, @BatDau, @KetThuc, @MaTaiKhoan);

        SET @MaViecNhoOut = CONVERT(int, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'CHIA_VIEC_NHO',
            'VIEC_NHO',
            CONVERT(nvarchar(100), @MaViecNhoOut),
            N'CV=' + CONVERT(nvarchar(200), @MaCongViec) + N' | DV=' + CONVERT(nvarchar(200), @MaDonVi)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.5. Phan cong ca nhan tren ViecNho co khoa quan nhan va kiem tra xung dot LichBan */
CREATE PROCEDURE dbo.spPhanCongCaNhan
    @MaViecNho          int,
    @MaQuanNhan         int,
    @MaTaiKhoan         int,
    @ChoPhepXungDotMem  bit = 0
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51130, N'Tai khoan khong hop le.', 1;

        DECLARE @MaCongViec int, @MaDonVi int, @BatDau datetime, @KetThuc datetime;
        SELECT
            @MaCongViec = MaCongViec,
            @MaDonVi = MaDonVi,
            @BatDau = BatDau,
            @KetThuc = KetThuc
        FROM dbo.ViecNho
        WHERE MaViecNho = @MaViecNho;

        IF @MaCongViec IS NULL
            THROW 51172, N'Viec nho khong ton tai.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CongViec c
            WHERE c.MaCongViec = @MaCongViec
              AND (
                  (c.Loai = 'THUONGXUYEN' AND EXISTS (
                      SELECT 1 FROM dbo.LichDinhKy l
                      WHERE l.MaLich = c.MaLich AND l.HoatDong = 1
                        AND c.NgayLich >= l.TuNgay
                        AND (l.DenNgay IS NULL OR c.NgayLich <= l.DenNgay)
                  ))
                  OR (c.Loai <> 'THUONGXUYEN' AND EXISTS (
                      SELECT 1
                      FROM dbo.HoSoDeXuat h
                      JOIN dbo.vTrangThaiHoSo v ON v.MaHoSo = h.MaHoSo
                      WHERE v.HanhDongCuoi = 'DUYET'
                        AND (h.MaCongViec = c.MaCongViec OR h.MaKeHoach = c.MaKeHoach)
                  ))
              )
        )
            THROW 51133, N'Chi duoc phan cong viec nho thuoc cong viec da duyet hoac lich con hieu luc.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.QuanNhan
            WHERE MaQuanNhan = @MaQuanNhan AND HoatDong = 1
        )
            THROW 51139, N'Quan nhan khong ton tai hoac da ngung hoat dong.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonVi
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND cq.MaChucNang = 'PHAN_CONG'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51136, N'Khong co quyen giao viec nho cho ca nhan trong don vi nay.', 1;

        IF EXISTS (SELECT 1 FROM dbo.PhanCongCaNhan WHERE MaViecNho = @MaViecNho AND MaQuanNhan = @MaQuanNhan)
            THROW 51137, N'Quan nhan da duoc phan cong viec nho nay.', 1;

        DECLARE @XungDot varchar(16);
        SELECT @XungDot = XungDot
        FROM dbo.fnXungDotDaGhiNhan(@BatDau, @KetThuc)
        WHERE MaQuanNhan = @MaQuanNhan;

        IF @XungDot = 'CUNG'
            THROW 51144, N'Quan nhan dang co lich ban CUNG trong khoang thoi gian viec nho.', 1;

        IF @XungDot = 'MEM' AND @ChoPhepXungDotMem = 0
            THROW 51145, N'Quan nhan dang co lich ban MEM hoac viec nho khac trung gio.', 1;

        INSERT INTO dbo.PhanCongCaNhan (MaViecNho, MaQuanNhan)
        VALUES (@MaViecNho, @MaQuanNhan);

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'PHAN_CONG_CN',
            'PHAN_CONG_CA_NHAN',
            CONVERT(nvarchar(200), @MaViecNho) + N':' + CONVERT(nvarchar(200), @MaQuanNhan),
            (CASE WHEN @XungDot IS NOT NULL THEN @XungDot ELSE N'KHONG_GHI_NHAN' END)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.6. Ghi nhan lich ban cua quan nhan */
CREATE PROCEDURE dbo.spThemLichBan
    @MaQuanNhan   int,
    @BatDau       datetime,
    @KetThuc      datetime,
    @LoaiBan      varchar(4),
    @LyDo         nvarchar(500),
    @MaTaiKhoan   int,
    @MaLichBanOut bigint = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51130, N'Tai khoan khong hop le.', 1;

        IF @BatDau IS NULL OR @KetThuc IS NULL OR @BatDau >= @KetThuc
            THROW 51146, N'Khoang thoi gian lich ban khong hop le.', 1;

        IF @LoaiBan IS NULL OR @LoaiBan NOT IN ('CUNG', 'MEM')
            THROW 51147, N'Loai ban chi duoc la CUNG hoac MEM.', 1;

        IF @LyDo IS NULL OR LEN(LTRIM(RTRIM(@LyDo))) = 0
            THROW 51148, N'Phai nhap ly do lich ban.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.QuanNhan
            WHERE MaQuanNhan = @MaQuanNhan AND HoatDong = 1
        )
            THROW 51139, N'Quan nhan khong ton tai hoac da ngung hoat dong.', 1;

        DECLARE @DonViHienTai int;
        SELECT @DonViHienTai = MaDonVi
        FROM dbo.QuaTrinhDonVi
        WHERE MaQuanNhan = @MaQuanNhan
          AND DenLuc IS NULL;

        IF @DonViHienTai IS NULL
            THROW 51149, N'Quan nhan chua co qua trinh cong tac don vi hien tai.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @DonViHienTai
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND cq.MaChucNang = 'PHAN_CONG'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51136, N'Khong co quyen cap nhat lich ban trong pham vi don vi.', 1;

        INSERT INTO dbo.LichBan (MaQuanNhan, BatDau, KetThuc, LoaiBan, LyDo, MaNguoiNhap)
        VALUES (@MaQuanNhan, @BatDau, @KetThuc, @LoaiBan, @LyDo, @MaTaiKhoan);

        SET @MaLichBanOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'THEM_LICH_BAN', 'LICH_BAN', CONVERT(nvarchar(100), @MaLichBanOut), @LoaiBan);

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.7. Nop bao cao tap the */
CREATE PROCEDURE dbo.spNopBaoCaoTapThe
    @MaCongViec  int,
    @MaDonVi     int,
    @ThucTeLuc   datetime,
    @KetQua      varchar(20),
    @LyDo        nvarchar(1000) = NULL,
    @NoiDung     nvarchar(2000) = NULL,
    @MaTaiKhoan  int,
    @MaBaoCaoOut bigint = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51100, N'Tai khoan khong hop le.', 1;

        IF @ThucTeLuc IS NULL
            THROW 51104, N'Phai nhap thoi diem thuc te.', 1;

        IF @KetQua IS NULL OR @KetQua NOT IN ('DANG_LAM', 'HOAN_THANH', 'KHONG_HOAN_THANH')
            THROW 51105, N'Ket qua bao cao khong hop le.', 1;

        IF @KetQua = 'KHONG_HOAN_THANH' AND (@LyDo IS NULL OR LEN(LTRIM(RTRIM(@LyDo))) = 0)
            THROW 51106, N'Bao cao KHONG_HOAN_THANH phai co ly do.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.PhanCongDonVi
            WHERE MaCongViec = @MaCongViec AND MaDonVi = @MaDonVi
        )
            THROW 51101, N'Don vi chua duoc giao viec.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CongViec c
            WHERE c.MaCongViec = @MaCongViec
              AND (
                  (c.Loai = 'THUONGXUYEN' AND EXISTS (
                      SELECT 1
                      FROM dbo.LichDinhKy l
                      WHERE l.MaLich = c.MaLich
                        AND l.HoatDong = 1
                        AND c.NgayLich >= l.TuNgay
                        AND (l.DenNgay IS NULL OR c.NgayLich <= l.DenNgay)
                  ))
                  OR (c.Loai <> 'THUONGXUYEN' AND EXISTS (
                      SELECT 1
                      FROM dbo.HoSoDeXuat h
                      JOIN dbo.vTrangThaiHoSo v ON v.MaHoSo = h.MaHoSo
                      WHERE v.HanhDongCuoi = 'DUYET'
                        AND (h.MaCongViec = c.MaCongViec OR h.MaKeHoach = c.MaKeHoach)
                  ))
              )
        )
            THROW 51103, N'Cong viec chua duoc phe duyet hoac lich khong hieu luc.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonVi
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien t
        JOIN dbo.CapQuyen q ON q.MaDonViPhamVi = t.MaDonVi
        WHERE q.MaTaiKhoan = @MaTaiKhoan
          AND q.MaChucNang = 'NOP_BAO_CAO'
          AND (t.DoSau = 0 OR q.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51102, N'Khong co quyen bao cao trong pham vi don vi.', 1;

        DECLARE @Lan int;
        SELECT @Lan = (CASE WHEN MAX(LanBaoCao) IS NOT NULL THEN MAX(LanBaoCao) ELSE 0 END) + 1
        FROM dbo.BaoCaoTapThe
        WHERE MaCongViec = @MaCongViec AND MaDonVi = @MaDonVi;

        INSERT INTO dbo.BaoCaoTapThe (MaCongViec, MaDonVi, LanBaoCao, ThucTeLuc, KetQua, LyDo, NoiDung, MaNguoiNhap)
        VALUES (@MaCongViec, @MaDonVi, @Lan, @ThucTeLuc, @KetQua, @LyDo, @NoiDung, @MaTaiKhoan);

        SET @MaBaoCaoOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'NOP_BAO_CAO',
            'PHAN_CONG_DON_VI',
            CONVERT(nvarchar(200), @MaCongViec) + N':' + CONVERT(nvarchar(200), @MaDonVi),
            N'Lan ' + CONVERT(nvarchar(200), @Lan) + N' - ' + CONVERT(nvarchar(200), @KetQua)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.8. Ghi nhan / cap nhat quan so tham gia thuc te cua bao cao tap the */
CREATE PROCEDURE dbo.spGhiNhanThamGiaThucTe
    @MaBaoCao   bigint,
    @MaQuanNhan int,
    @TrangThai  varchar(6),
    @LyDo       nvarchar(500) = NULL,
    @MaTaiKhoan int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51100, N'Tai khoan khong hop le.', 1;

        IF @TrangThai IS NULL OR @TrangThai NOT IN ('COMAT', 'VANG', 'MIEN')
            THROW 51107, N'Trang thai tham gia khong hop le.', 1;

        IF @TrangThai <> 'COMAT' AND (@LyDo IS NULL OR LEN(LTRIM(RTRIM(@LyDo))) = 0)
            THROW 51108, N'Trang thai VANG/MIEN phai ghi ro ly do.', 1;

        DECLARE @MaDonVi int;
        SELECT @MaDonVi = MaDonVi
        FROM dbo.BaoCaoTapThe
        WHERE MaBaoCao = @MaBaoCao;

        IF @MaDonVi IS NULL
            THROW 51109, N'Bao cao tap the khong ton tai.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.QuanNhan WHERE MaQuanNhan = @MaQuanNhan AND HoatDong = 1)
            THROW 51139, N'Quan nhan khong ton tai hoac da ngung hoat dong.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonVi
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND cq.MaChucNang = 'NOP_BAO_CAO'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51102, N'Khong co quyen ghi nhan tham gia trong pham vi don vi.', 1;

        IF EXISTS (SELECT 1 FROM dbo.ThamGiaThucTe WHERE MaBaoCao = @MaBaoCao AND MaQuanNhan = @MaQuanNhan)
            UPDATE dbo.ThamGiaThucTe
            SET TrangThai = @TrangThai, LyDo = @LyDo
            WHERE MaBaoCao = @MaBaoCao AND MaQuanNhan = @MaQuanNhan;
        ELSE
            INSERT INTO dbo.ThamGiaThucTe (MaBaoCao, MaQuanNhan, TrangThai, LyDo)
            VALUES (@MaBaoCao, @MaQuanNhan, @TrangThai, @LyDo);

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'GHI_THAM_GIA',
            'THAM_GIA_THUC_TE',
            CONVERT(nvarchar(200), @MaBaoCao) + N':' + CONVERT(nvarchar(200), @MaQuanNhan),
            @TrangThai
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.9. Danh gia ket qua bao cao tap the */
CREATE PROCEDURE dbo.spDanhGiaTapThe
    @MaBaoCao       bigint,
    @MaDonViDanhGia int,
    @HoanThanh      bit,
    @MaMuc          int = NULL,
    @LyDo           nvarchar(1000) = NULL,
    @NhanXet        nvarchar(2000) = NULL,
    @MaTaiKhoan     int,
    @MaDanhGiaOut   bigint = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51150, N'Tai khoan danh gia khong hop le.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonViDanhGia AND HoatDong = 1)
            THROW 51151, N'Don vi danh gia khong hop le.', 1;

        DECLARE @MaDonViBaoCao int, @MaDonViQuanLy int, @CheDo varchar(12);
        SELECT
            @MaDonViBaoCao = b.MaDonVi,
            @MaDonViQuanLy = c.MaDonViQuanLy,
            @CheDo = c.CheDoDanhGia
        FROM dbo.BaoCaoTapThe b
        JOIN dbo.CongViec c ON c.MaCongViec = b.MaCongViec
        WHERE b.MaBaoCao = @MaBaoCao;

        IF @MaDonViBaoCao IS NULL
            THROW 51152, N'Bao cao tap the khong ton tai.', 1;

        IF @HoanThanh IS NULL
            THROW 51153, N'Phai chi ro ket qua hoan thanh (0 hoac 1).', 1;

        IF @HoanThanh = 1
        BEGIN
            IF @LyDo IS NOT NULL
                THROW 51154, N'Danh gia hoan thanh khong duoc kem ly do khong hoan thanh.', 1;
            IF @CheDo = 'CHATLUONG' AND @MaMuc IS NULL
                THROW 51155, N'Cong viec che do CHATLUONG phai chon muc danh gia.', 1;
        END
        ELSE
        BEGIN
            IF @MaMuc IS NOT NULL OR @LyDo IS NULL OR LEN(LTRIM(RTRIM(@LyDo))) = 0
                THROW 51156, N'Danh gia khong hoan thanh khong chon muc va phai co ly do.', 1;
        END;

        IF @MaMuc IS NOT NULL AND NOT EXISTS (SELECT 1 FROM dbo.MucDanhGia WHERE MaMuc = @MaMuc)
            THROW 51157, N'Muc danh gia khong ton tai.', 1;

        DECLARE @HopLeDonVi bit = 0;
        ;WITH ToTienDV AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi IN (@MaDonViBaoCao, @MaDonViQuanLy)
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTienDV t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @HopLeDonVi = 1
        FROM ToTienDV
        WHERE MaDonVi = @MaDonViDanhGia;

        IF @HopLeDonVi = 0
            THROW 51158, N'Don vi danh gia khong co tham quyen tren bao cao nay.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTienDG AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonViDanhGia
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTienDG t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTienDG tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND cq.MaChucNang = 'DANH_GIA'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51159, N'Khong co quyen danh gia trong pham vi don vi.', 1;

        DECLARE @Lan int;
        SELECT @Lan = (CASE WHEN MAX(LanDanhGia) IS NOT NULL THEN MAX(LanDanhGia) ELSE 0 END) + 1
        FROM dbo.DanhGiaTapThe
        WHERE MaBaoCao = @MaBaoCao AND MaDonViDanhGia = @MaDonViDanhGia;

        INSERT INTO dbo.DanhGiaTapThe (
            MaBaoCao, MaDonViDanhGia, LanDanhGia, HoanThanh, MaMuc, LyDo, NhanXet, MaNguoiDanhGia
        )
        VALUES (
            @MaBaoCao, @MaDonViDanhGia, @Lan, @HoanThanh, @MaMuc, @LyDo, @NhanXet, @MaTaiKhoan
        );

        SET @MaDanhGiaOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'DANH_GIA_TT',
            'BAO_CAO_TAP_THE',
            CONVERT(nvarchar(100), @MaBaoCao),
            N'Lan ' + CONVERT(nvarchar(200), @Lan) + N' | HT=' + CONVERT(nvarchar(200), @HoanThanh)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.10. Nop bao cao ca nhan tren ViecNho */
CREATE PROCEDURE dbo.spNopBaoCaoCaNhan
    @MaViecNho         int,
    @MaQuanNhan        int,
    @ThucTeLuc         datetime,
    @KetQua            varchar(20),
    @LyDo              nvarchar(1000) = NULL,
    @NoiDung           nvarchar(2000) = NULL,
    @MaTaiKhoan        int,
    @MaBaoCaoCaNhanOut bigint = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51100, N'Tai khoan khong hop le.', 1;

        IF @ThucTeLuc IS NULL
            THROW 51104, N'Phai nhap thoi diem thuc te.', 1;

        IF @KetQua IS NULL OR @KetQua NOT IN ('DANG_LAM', 'HOAN_THANH', 'KHONG_HOAN_THANH')
            THROW 51105, N'Ket qua bao cao khong hop le.', 1;

        IF @KetQua = 'KHONG_HOAN_THANH' AND (@LyDo IS NULL OR LEN(LTRIM(RTRIM(@LyDo))) = 0)
            THROW 51106, N'Bao cao KHONG_HOAN_THANH phai co ly do.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.PhanCongCaNhan
            WHERE MaViecNho = @MaViecNho AND MaQuanNhan = @MaQuanNhan
        )
            THROW 51101, N'Quan nhan chua duoc phan cong viec nho nay.', 1;

        DECLARE @MaCongViec int, @MaDonViViecNho int;
        SELECT @MaCongViec = MaCongViec, @MaDonViViecNho = MaDonVi
        FROM dbo.ViecNho
        WHERE MaViecNho = @MaViecNho;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CongViec c
            WHERE c.MaCongViec = @MaCongViec
              AND (
                  (c.Loai = 'THUONGXUYEN' AND EXISTS (
                      SELECT 1
                      FROM dbo.LichDinhKy l
                      WHERE l.MaLich = c.MaLich
                        AND l.HoatDong = 1
                        AND c.NgayLich >= l.TuNgay
                        AND (l.DenNgay IS NULL OR c.NgayLich <= l.DenNgay)
                  ))
                  OR (c.Loai <> 'THUONGXUYEN' AND EXISTS (
                      SELECT 1
                      FROM dbo.HoSoDeXuat h
                      JOIN dbo.vTrangThaiHoSo v ON v.MaHoSo = h.MaHoSo
                      WHERE v.HanhDongCuoi = 'DUYET'
                        AND (h.MaCongViec = c.MaCongViec OR h.MaKeHoach = c.MaKeHoach)
                  ))
              )
        )
            THROW 51103, N'Cong viec chua duoc phe duyet hoac lich khong hieu luc.', 1;

        DECLARE @DonViQuanNhan int;
        SELECT @DonViQuanNhan = MaDonVi
        FROM dbo.QuaTrinhDonVi
        WHERE MaQuanNhan = @MaQuanNhan AND DenLuc IS NULL;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau
            FROM dbo.DonVi
            WHERE MaDonVi IN (@MaDonViViecNho, (CASE WHEN @DonViQuanNhan IS NOT NULL THEN @DonViQuanNhan ELSE @MaDonViViecNho END))
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND cq.MaChucNang = 'NOP_BAO_CAO'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51102, N'Khong co quyen nop bao cao ca nhan trong pham vi don vi.', 1;

        DECLARE @Lan int;
        SELECT @Lan = (CASE WHEN MAX(LanBaoCao) IS NOT NULL THEN MAX(LanBaoCao) ELSE 0 END) + 1
        FROM dbo.BaoCaoCaNhan
        WHERE MaViecNho = @MaViecNho AND MaQuanNhan = @MaQuanNhan;

        INSERT INTO dbo.BaoCaoCaNhan (MaViecNho, MaQuanNhan, LanBaoCao, KetQua, LyDo, NoiDung, ThucTeLuc, MaNguoiNhap)
        VALUES (@MaViecNho, @MaQuanNhan, @Lan, @KetQua, @LyDo, @NoiDung, @ThucTeLuc, @MaTaiKhoan);

        SET @MaBaoCaoCaNhanOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'NOP_BAO_CAO_CN',
            'PHAN_CONG_CA_NHAN',
            CONVERT(nvarchar(200), @MaViecNho) + N':' + CONVERT(nvarchar(200), @MaQuanNhan),
            N'Lan ' + CONVERT(nvarchar(200), @Lan) + N' - ' + CONVERT(nvarchar(200), @KetQua)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.11. Danh gia ket qua bao cao ca nhan */
CREATE PROCEDURE dbo.spDanhGiaCaNhan
    @MaBaoCaoCaNhan     bigint,
    @MaDonViDanhGia     int,
    @HoanThanh          bit,
    @MaMuc              int = NULL,
    @LyDo               nvarchar(1000) = NULL,
    @NhanXet            nvarchar(2000) = NULL,
    @MaTaiKhoan         int,
    @MaDanhGiaCaNhanOut bigint = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51150, N'Tai khoan danh gia khong hop le.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonViDanhGia AND HoatDong = 1)
            THROW 51151, N'Don vi danh gia khong hop le.', 1;

        DECLARE @MaQuanNhan int, @MaDonViViecNho int, @MaDonViQuanLy int, @CheDo varchar(12);
        SELECT
            @MaQuanNhan = b.MaQuanNhan,
            @MaDonViViecNho = vn.MaDonVi,
            @MaDonViQuanLy = c.MaDonViQuanLy,
            @CheDo = c.CheDoDanhGia
        FROM dbo.BaoCaoCaNhan b
        JOIN dbo.ViecNho vn ON vn.MaViecNho = b.MaViecNho
        JOIN dbo.CongViec c ON c.MaCongViec = vn.MaCongViec
        WHERE b.MaBaoCaoCaNhan = @MaBaoCaoCaNhan;

        IF @MaQuanNhan IS NULL
            THROW 51152, N'Bao cao ca nhan khong ton tai.', 1;

        IF @HoanThanh IS NULL
            THROW 51153, N'Phai chi ro ket qua hoan thanh (0 hoac 1).', 1;

        IF @HoanThanh = 1
        BEGIN
            IF @LyDo IS NOT NULL
                THROW 51154, N'Danh gia hoan thanh khong duoc kem ly do khong hoan thanh.', 1;
            IF @CheDo = 'CHATLUONG' AND @MaMuc IS NULL
                THROW 51155, N'Cong viec che do CHATLUONG phai chon muc danh gia.', 1;
        END
        ELSE
        BEGIN
            IF @MaMuc IS NOT NULL OR @LyDo IS NULL OR LEN(LTRIM(RTRIM(@LyDo))) = 0
                THROW 51156, N'Danh gia khong hoan thanh khong chon muc va phai co ly do.', 1;
        END;

        IF @MaMuc IS NOT NULL AND NOT EXISTS (SELECT 1 FROM dbo.MucDanhGia WHERE MaMuc = @MaMuc)
            THROW 51157, N'Muc danh gia khong ton tai.', 1;

        DECLARE @DonViQuanNhan int;
        SELECT @DonViQuanNhan = MaDonVi
        FROM dbo.QuaTrinhDonVi
        WHERE MaQuanNhan = @MaQuanNhan AND DenLuc IS NULL;

        DECLARE @HopLeDonVi bit = 0;
        ;WITH ToTienDV AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau
            FROM dbo.DonVi
            WHERE MaDonVi IN (@MaDonViViecNho, @MaDonViQuanLy, (CASE WHEN @DonViQuanNhan IS NOT NULL THEN @DonViQuanNhan ELSE @MaDonViViecNho END))
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTienDV t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @HopLeDonVi = 1
        FROM ToTienDV
        WHERE MaDonVi = @MaDonViDanhGia;

        IF @HopLeDonVi = 0
            THROW 51158, N'Don vi danh gia khong co tham quyen tren bao cao ca nhan nay.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTienDG AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonViDanhGia
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTienDG t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTienDG tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND cq.MaChucNang = 'DANH_GIA'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51159, N'Khong co quyen danh gia trong pham vi don vi.', 1;

        DECLARE @Lan int;
        SELECT @Lan = (CASE WHEN MAX(LanDanhGia) IS NOT NULL THEN MAX(LanDanhGia) ELSE 0 END) + 1
        FROM dbo.DanhGiaCaNhan
        WHERE MaBaoCaoCaNhan = @MaBaoCaoCaNhan AND MaDonViDanhGia = @MaDonViDanhGia;

        INSERT INTO dbo.DanhGiaCaNhan (
            MaBaoCaoCaNhan, MaDonViDanhGia, LanDanhGia, HoanThanh, MaMuc, LyDo, NhanXet, MaNguoiDanhGia
        )
        VALUES (
            @MaBaoCaoCaNhan, @MaDonViDanhGia, @Lan, @HoanThanh, @MaMuc, @LyDo, @NhanXet, @MaTaiKhoan
        );

        SET @MaDanhGiaCaNhanOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'DANH_GIA_CN',
            'BAO_CAO_CA_NHAN',
            CONVERT(nvarchar(100), @MaBaoCaoCaNhan),
            N'Lan ' + CONVERT(nvarchar(200), @Lan) + N' | HT=' + CONVERT(nvarchar(200), @HoanThanh)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* 4.12. Ghi nhan lich su sao luu / phuc hoi */
CREATE PROCEDURE dbo.spGhiNhanSaoLuu
    @MaTaiKhoan int,
    @Loai       varchar(7),
    @BatDau     datetime,
    @KetThuc    datetime = NULL,
    @ThanhCong  bit = NULL,
    @ViTriTep   nvarchar(1000),
    @MaKiemTra  varchar(128) = NULL,
    @MaLanOut   bigint = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51160, N'Tai khoan thuc hien khong hop le.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CapQuyen
            WHERE MaTaiKhoan = @MaTaiKhoan AND MaChucNang = 'QUAN_TRI_SAO_LUU'
        )
            THROW 51161, N'Tai khoan khong co quyen quan tri sao luu.', 1;

        IF @Loai IS NULL OR @Loai NOT IN ('FULL', 'DIFF', 'LOG', 'RESTORE')
            THROW 51162, N'Loai sao luu khong hop le.', 1;

        IF @BatDau IS NULL OR (@KetThuc IS NOT NULL AND @BatDau > @KetThuc)
            THROW 51163, N'Thoi gian sao luu khong hop le.', 1;

        IF @ViTriTep IS NULL OR LEN(LTRIM(RTRIM(@ViTriTep))) = 0
            THROW 51164, N'Phai chi ro vi tri tep sao luu.', 1;

        INSERT INTO dbo.LichSuSaoLuu (MaTaiKhoan, Loai, BatDau, KetThuc, ThanhCong, ViTriTep, MaKiemTra)
        VALUES (@MaTaiKhoan, @Loai, @BatDau, @KetThuc, @ThanhCong, @ViTriTep, @MaKiemTra);

        SET @MaLanOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, @Loai, 'SAO_LUU', CONVERT(nvarchar(100), @MaLanOut), @ViTriTep);

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* ============================================================================
   PHAN 5. DANH MUC CHUC NANG CO BAN
   ============================================================================ */
INSERT INTO dbo.ChucNang (MaChucNang, TenChucNang)
VALUES
    ('TRINH_HO_SO',       N'Trinh ho so de xuat phe duyet'),
    ('XU_LY_HO_SO',       N'Tiep nhan, chuyen tiep, duyet va tu choi ho so'),
    ('SINH_LICH_DINH_KY', N'Sinh cong viec tu lich dinh ky'),
    ('PHAN_CONG',         N'Phan cong don vi, ca nhan va cap nhat lich ban'),
    ('NOP_BAO_CAO',       N'Nop bao cao tap the, tham gia thuc te va ca nhan'),
    ('DANH_GIA',          N'Danh gia ket qua cong viec tap the va ca nhan'),
    ('QUAN_TRI_SAO_LUU',  N'Ghi nhan va theo doi lich su sao luu phuc hoi');
GO

/* ============================================================================
   PHAN 6. DANH MUC CHUAN, CAY DON VI THUC TE VA 401 HOC VIEN TIEU DOAN 1
   ============================================================================ */
GO

BEGIN TRY
    BEGIN TRANSACTION;

    /* 1. Danh muc CapBac, ChucVu, MucDanhGia chuan */
    INSERT INTO dbo.CapBac (TenCapBac)
    SELECT v.TenCapBac
    FROM (VALUES
        (N'Chưa cập nhật'),
        (N'Binh nhì'),
        (N'Binh nhất'),
        (N'Hạ sĩ'),
        (N'Trung sĩ'),
        (N'Thượng sĩ'),
        (N'Thiếu úy'),
        (N'Trung úy'),
        (N'Đại úy'),
        (N'Thiếu tá'),
        (N'Trung tá'),
        (N'Thượng tá')
    ) AS v(TenCapBac)
    WHERE NOT EXISTS (
        SELECT 1 FROM dbo.CapBac cb WHERE cb.TenCapBac = v.TenCapBac
    );

    INSERT INTO dbo.ChucVu (TenChucVu)
    SELECT v.TenChucVu
    FROM (VALUES
        (N'Học viên'),
        (N'Tiểu đội trưởng'),
        (N'Lớp phó'),
        (N'Lớp trưởng'),
        (N'Trung đội trưởng'),
        (N'Đại đội trưởng'),
        (N'Phó Đại đội trưởng'),
        (N'Tiểu đoàn trưởng'),
        (N'Phó Tiểu đoàn trưởng')
    ) AS v(TenChucVu)
    WHERE NOT EXISTS (
        SELECT 1 FROM dbo.ChucVu cv WHERE cv.TenChucVu = v.TenChucVu
    );

    INSERT INTO dbo.MucDanhGia (TenMuc)
    SELECT v.TenMuc
    FROM (VALUES
        (N'Xuất sắc'),
        (N'Giỏi'),
        (N'Khá'),
        (N'Đạt yêu cầu')
    ) AS v(TenMuc)
    WHERE NOT EXISTS (
        SELECT 1 FROM dbo.MucDanhGia m WHERE m.TenMuc = v.TenMuc
    );

    /* 2. Cay don vi 3 tang thuc te: Tieu doan (d1) -> Dai doi (5) -> Lop CN (31) */
    IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE KyHieu = N'd1')
        INSERT INTO dbo.DonVi (KyHieu, TenDonVi, CapDonVi, MaDonViCha, HoatDong)
        VALUES (N'd1', N'Tiểu đoàn 1', 'TIEUDOAN', NULL, 1);

    DECLARE @DV_d1 int = (SELECT MaDonVi FROM dbo.DonVi WHERE KyHieu = N'd1');

    INSERT INTO dbo.DonVi (KyHieu, TenDonVi, CapDonVi, MaDonViCha, HoatDong)
    SELECT v.KyHieu, v.TenDonVi, 'DAIDOI', @DV_d1, 1
    FROM (VALUES
        (N'c157', N'Đại đội 157'),
        (N'c158', N'Đại đội 158'),
        (N'c159', N'Đại đội 159'),
        (N'c160', N'Đại đội 160'),
        (N'cCLC', N'Đại đội Chất lượng cao')
    ) AS v(KyHieu, TenDonVi)
    WHERE NOT EXISTS (
        SELECT 1 FROM dbo.DonVi d WHERE d.KyHieu = v.KyHieu
    );

    /* 31 Lop chuyen nganh (LOPCN - tuong duong cap Trung doi tu nam 2 tro len) */
    INSERT INTO dbo.DonVi (KyHieu, TenDonVi, CapDonVi, MaDonViCha, HoatDong)
    SELECT v.KyHieu, v.TenDonVi, 'LOPCN', p.MaDonVi, 1
    FROM (VALUES
        (N'c157-PTDL', N'Lớp PTDL (c157)', N'c157'),
        (N'c157-KTPM', N'Lớp KTPM (c157)', N'c157'),
        (N'c157-HTTT', N'Lớp HTTT (c157)', N'c157'),
        (N'c157-MMT-TTDL', N'Lớp MMT & TTDL (c157)', N'c157'),
        (N'c157-DKTH', N'Lớp ĐKTH (c157)', N'c157'),
        (N'c157-TLPK1', N'Lớp TLPK1 (c157)', N'c157'),
        (N'c157-TLPK2', N'Lớp TLPK2 (c157)', N'c157'),
        (N'c157-TLHQ', N'Lớp TLHQ (c157)', N'c157'),
        (N'c158-BDATTT', N'Lớp BĐATTT (c158)', N'c158'),
        (N'c158-DTH', N'Lớp ĐTH (c158)', N'c158'),
        (N'c158-CNTT', N'Lớp CNTT (c158)', N'c158'),
        (N'c158-TLPK', N'Lớp TLPK (c158)', N'c158'),
        (N'c158-PTDL', N'Lớp PTDL (c158)', N'c158'),
        (N'c158-NL', N'Lớp NL (c158)', N'c158'),
        (N'c158-ANHTTT', N'Lớp ANHTTT (c158)', N'c158'),
        (N'c159-CNTT1', N'Lớp CNTT1 (c159)', N'c159'),
        (N'c159-CNTT2', N'Lớp CNTT2 (c159)', N'c159'),
        (N'c159-CNTT3', N'Lớp CNTT3 (c159)', N'c159'),
        (N'c159-TLHQ', N'Lớp TLHQ (c159)', N'c159'),
        (N'cCLC-ANHTTT-K23', N'Lớp ANHTTT - K23 (cCLC)', N'cCLC'),
        (N'cCLC-TT-K23', N'Lớp TT - K23 (cCLC)', N'cCLC'),
        (N'c160-CNTT1', N'Lớp CNTT1 (c160)', N'c160'),
        (N'c160-CNTT2', N'Lớp CNTT2 (c160)', N'c160'),
        (N'c160-TTNT', N'Lớp TTNT (c160)', N'c160'),
        (N'c160-BDATTT', N'Lớp BĐATTT (c160)', N'c160'),
        (N'c160-TBBKNL', N'Lớp TBBKNL (c160)', N'c160'),
        (N'c160-TKCTTL', N'Lớp TKCTTL (c160)', N'c160'),
        (N'cCLC-ANHTTT-K24', N'Lớp ANHTTT - K24 (cCLC)', N'cCLC'),
        (N'cCLC-TT-K24', N'Lớp TT - K24 (cCLC)', N'cCLC'),
        (N'cCLC-ANHTTT-K25', N'Lớp ANHTTT - K25 (cCLC)', N'cCLC'),
        (N'cCLC-TT-K25', N'Lớp TT - K25 (cCLC)', N'cCLC')
    ) AS v(KyHieu, TenDonVi, KyHieuCha)
    JOIN dbo.DonVi p ON p.KyHieu = v.KyHieuCha
    WHERE NOT EXISTS (
        SELECT 1 FROM dbo.DonVi d WHERE d.KyHieu = v.KyHieu
    );

    /* 3. Bang tam chua 401 hoc vien da loc va chuan hoa tu Excel */
    CREATE TABLE #HocVienNguon (
        SoHieu    nvarchar(30)  NOT NULL PRIMARY KEY,
        HoTen     nvarchar(150) NOT NULL,
        KyHieuLop nvarchar(30)  NOT NULL,
        TuLuc     datetime  NOT NULL
    );

    /* --- Dai doi c157: 79 hoc vien --- */
    INSERT INTO #HocVienNguon (SoHieu, HoTen, KyHieuLop, TuLuc) VALUES
        (N'HV-001', N'NGUYỄN HẢI ĐĂNG', N'c157-PTDL', '2021-10-01 00:00:00'),
        (N'HV-002', N'TRẦN VŨ ĐỨC', N'c157-PTDL', '2021-10-01 00:00:00'),
        (N'HV-003', N'QUÀNG THỊ ÁNH NAM', N'c157-PTDL', '2021-10-01 00:00:00'),
        (N'HV-004', N'TÔ KHÁNH DUNG', N'c157-PTDL', '2021-10-01 00:00:00'),
        (N'HV-005', N'PHẠM QUỐC VIỆT', N'c157-PTDL', '2021-10-01 00:00:00'),
        (N'HV-006', N'TRẦN VĂN THANH HÙNG', N'c157-PTDL', '2021-10-01 00:00:00'),
        (N'HV-007', N'NGUYỄN ĐẶNG KHÔI NGUYÊN', N'c157-PTDL', '2021-10-01 00:00:00'),
        (N'HV-008', N'HOÀNG NGỌC BÁCH', N'c157-PTDL', '2018-08-01 00:00:00'),
        (N'HV-009', N'VŨ XUÂN AN', N'c157-KTPM', '2021-10-01 00:00:00'),
        (N'HV-010', N'TRƯƠNG THỊ LAN ANH', N'c157-KTPM', '2021-10-01 00:00:00'),
        (N'HV-011', N'NGUYỄN HỒNG THẮM', N'c157-KTPM', '2021-10-01 00:00:00'),
        (N'HV-012', N'NGUYỄN HOÀI NAM', N'c157-KTPM', '2021-10-01 00:00:00'),
        (N'HV-013', N'NGUYỄN CÔNG HẢI NAM', N'c157-KTPM', '2021-10-01 00:00:00'),
        (N'HV-014', N'TRẦN TRUNG HIẾU', N'c157-KTPM', '2021-10-01 00:00:00'),
        (N'HV-015', N'NGUYỄN NGỌC HẢI', N'c157-KTPM', '2021-10-01 00:00:00'),
        (N'HV-016', N'VŨ CÔNG THIỆU', N'c157-KTPM', '2021-10-01 00:00:00'),
        (N'HV-017', N'NGUYỄN TRỌNG ĐẠT', N'c157-HTTT', '2021-10-01 00:00:00'),
        (N'HV-018', N'LÊ THỊ THUÝ NGA', N'c157-HTTT', '2021-10-01 00:00:00'),
        (N'HV-019', N'PHẠM ĐỨC ANH', N'c157-HTTT', '2021-10-01 00:00:00'),
        (N'HV-020', N'KHỔNG QUANG HUY', N'c157-HTTT', '2021-10-01 00:00:00'),
        (N'HV-021', N'LÊ THỊ HIỀN', N'c157-HTTT', '2021-10-01 00:00:00'),
        (N'HV-022', N'TRẦN VĂN SANG', N'c157-HTTT', '2021-10-01 00:00:00'),
        (N'HV-023', N'NGUYỄN ĐỨC TRUNG', N'c157-HTTT', '2021-10-01 00:00:00'),
        (N'HV-024', N'HOÀNG THU TRÀ', N'c157-HTTT', '2021-10-01 00:00:00'),
        (N'HV-025', N'THÁI THỊ MINH TÚ', N'c157-MMT-TTDL', '2021-10-01 00:00:00'),
        (N'HV-026', N'VƯƠNG LINH THAO', N'c157-MMT-TTDL', '2021-10-01 00:00:00'),
        (N'HV-027', N'PHẠM ANH DŨNG', N'c157-MMT-TTDL', '2021-10-01 00:00:00'),
        (N'HV-028', N'ĐÀM VŨ ĐỨC ANH', N'c157-MMT-TTDL', '2021-10-01 00:00:00'),
        (N'HV-029', N'LÊ NGUYỄN NHỰT NAM', N'c157-MMT-TTDL', '2021-10-01 00:00:00'),
        (N'HV-030', N'LÊ ĐẠI DƯƠNG', N'c157-MMT-TTDL', '2017-09-01 00:00:00'),
        (N'HV-031', N'LỘC THỊ SA SA', N'c157-MMT-TTDL', '2021-10-01 00:00:00'),
        (N'HV-032', N'PHẠM ĐỨC THỊNH', N'c157-MMT-TTDL', '2021-10-01 00:00:00'),
        (N'HV-033', N'NGUYỄN DUY KHÔI', N'c157-MMT-TTDL', '2017-09-01 00:00:00'),
        (N'HV-034', N'PHAN VĂN HIẾU', N'c157-DKTH', '2021-10-01 00:00:00'),
        (N'HV-035', N'NGUYỄN QUỐC TUẤN', N'c157-DKTH', '2021-10-01 00:00:00'),
        (N'HV-036', N'CHU THỊ THU HOÀI', N'c157-DKTH', '2021-10-01 00:00:00'),
        (N'HV-037', N'NGUYỄN CÔNG BÌNH NGUYÊN', N'c157-DKTH', '2021-10-01 00:00:00'),
        (N'HV-038', N'ĐÀO VIẾT ĐOÀN', N'c157-DKTH', '2021-10-01 00:00:00'),
        (N'HV-039', N'NGUYỄN THỊ NHƯ HUỲNH', N'c157-DKTH', '2021-10-01 00:00:00'),
        (N'HV-040', N'NGUYỄN QUÝ DƯƠNG', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-041', N'PHẠM VĂN TÚ', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-042', N'NGUYỄN ĐĂNG TIẾN', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-043', N'DƯ MINH ĐỨC', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-044', N'TẠ ANH DŨNG', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-045', N'HÀ VĂN NGHIỆP', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-046', N'NGUYỄN THẾ HIẾU', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-047', N'NGUYỄN ĐÌNH ĐỨC', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-048', N'MAI VĂN SƠN', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-049', N'NGUYỄN ĐỨC CHIẾN', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-050', N'HOÀNG ANH TUẤN', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-051', N'NINH VIẾT TÀI', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-052', N'TRẦN QUANG THẮNG', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-053', N'TRẦN VĂN BÌNH', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-054', N'PHAN HUY TÚ', N'c157-TLPK1', '2018-08-01 00:00:00'),
        (N'HV-055', N'ĐÀO DUY KHANG', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-056', N'NGUYỄN TRẦN THIỆN NHÂN', N'c157-TLPK1', '2021-10-01 00:00:00'),
        (N'HV-057', N'TRẦN TIẾN DŨNG', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-058', N'CAO XUÂN ĐÔNG', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-059', N'ĐẶNG ĐÌNH ĐỨC', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-060', N'DƯƠNG LÊ CÔNG HẢI', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-061', N'NGUYỄN TRUNG HIẾU', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-062', N'ĐỖ VĂN HÙNG', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-063', N'CAO DUY KHÁNH', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-064', N'QUÁCH HOÀNG MINH', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-065', N'HUỲNH THANH NAM', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-066', N'NGUYỄN VÕ ĐỨC QUANG', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-067', N'PHẠM KIẾN THÀNH', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-068', N'ĐẶNG HỒNG THÁI', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-069', N'NGUYỄN QUỐC THÁI', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-070', N'HOÀNG ĐỨC TOÀN', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-071', N'LÊ ANH TUẤN', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-072', N'TỐNG QUANG TÚ', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-073', N'LIÊU ANH VŨ', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-074', N'PHẠM VĂN VŨ', N'c157-TLPK2', '2021-10-01 00:00:00'),
        (N'HV-075', N'NGUYỄN ANH TUẤN', N'c157-TLHQ', '2021-10-01 00:00:00'),
        (N'HV-076', N'NGUYỄN THANH SƠN', N'c157-TLHQ', '2021-10-01 00:00:00'),
        (N'HV-077', N'NGUYỄN MINH TUẤN', N'c157-TLHQ', '2021-10-01 00:00:00'),
        (N'HV-078', N'ĐẶNG TRỌNG LÂM', N'c157-TLHQ', '2021-10-01 00:00:00'),
        (N'HV-079', N'ĐINH TRỌNG ĐẠO', N'c157-TLHQ', '2021-10-01 00:00:00');

    /* --- Dai doi c158: 70 hoc vien --- */
    INSERT INTO #HocVienNguon (SoHieu, HoTen, KyHieuLop, TuLuc) VALUES
        (N'HV-080', N'NGUYỄN VĂN MẠNH', N'c158-BDATTT', '2022-10-01 00:00:00'),
        (N'HV-081', N'PHẠM THỊ TUYẾN', N'c158-BDATTT', '2022-10-01 00:00:00'),
        (N'HV-082', N'TRẦN TIẾN', N'c158-BDATTT', '2022-10-01 00:00:00'),
        (N'HV-083', N'NGUYỄN ANH TÍN', N'c158-BDATTT', '2022-10-01 00:00:00'),
        (N'HV-084', N'BÙI MINH TUYỀN', N'c158-BDATTT', '2022-10-01 00:00:00'),
        (N'HV-085', N'BÙI PHI HÙNG', N'c158-BDATTT', '2022-10-01 00:00:00'),
        (N'HV-086', N'NGUYỄN TIẾN LONG', N'c158-BDATTT', '2022-10-01 00:00:00'),
        (N'HV-087', N'PHAN THANH TÙNG', N'c158-BDATTT', '2022-10-01 00:00:00'),
        (N'HV-088', N'PHÙNG QUỐC BÌNH', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-089', N'TRẦN DANH ĐỨC', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-090', N'ĐOÀN QUỐC KHÁNH', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-091', N'TRƯƠNG KHÁNH LINH', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-092', N'LÊ NHƯ THẾ', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-093', N'NGUYỄN VĂN CHÍ THIỆN', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-094', N'TRẦN MINH THUẬN', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-095', N'VƯƠNG QUỐC QUÂN', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-096', N'HÀ MINH QUANG', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-097', N'LÊ TRẦN ĐĂNG PHONG', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-098', N'NGUYỄN VIẾT HẢI PHONG', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-099', N'TRẦN NGỌC PHÚC', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-100', N'PHAN VĂN TRUNG', N'c158-DTH', '2022-10-01 00:00:00'),
        (N'HV-101', N'LÂM PHÚC TRƯỜNG AN', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-102', N'TRẦN THỊ NGỌC BÍCH', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-103', N'TRẦN NAM HẢI', N'c158-CNTT', '2022-08-01 00:00:00'),
        (N'HV-104', N'TRẦN MINH HIẾU', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-105', N'NGUYỄN TRỊNH BẢO LONG', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-106', N'CHÂU THỊ HOÀNG MỸ', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-107', N'NGUYỄN QUANG PHÚC', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-108', N'PHẠM TRẦN NHẬT QUANG', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-109', N'ĐỖ SAN SAN', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-110', N'VÕ TÁ THỌ', N'c158-CNTT', '2018-09-01 00:00:00'),
        (N'HV-111', N'NGUYỄN THÀNH AN TÔN', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-112', N'NGUYỀN THỊ VINH', N'c158-CNTT', '2022-10-01 00:00:00'),
        (N'HV-113', N'PHẠM XUÂN HOÀN', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-114', N'NGUYỄN ĐÌNH LỘC', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-115', N'NGUYỄN ĐỨC TRUNG', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-116', N'NGUYỄN QUANG HUY', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-117', N'HOÀNG ANH VŨ', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-118', N'NGUYỄN TRUNG HIẾU', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-119', N'NGUYỄN ĐỨC NHẬT', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-120', N'NGUYỄN PHƯỚC QUÝ AN', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-121', N'BÙI ĐỖ MINH ĐÌNH', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-122', N'TRẦN CHÍ BẢO', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-123', N'PHẠM HOÀNG QUÂN', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-124', N'NGUYỄN VĂN TÚ', N'c158-TLPK', '2022-10-01 00:00:00'),
        (N'HV-125', N'PHAN VĂN HIẾU', N'c158-TLPK', '2019-10-01 00:00:00'),
        (N'HV-126', N'BÙI HẢI AN', N'c158-PTDL', '2022-10-01 00:00:00'),
        (N'HV-127', N'NGUYỄN VĂN ANH', N'c158-PTDL', '2022-10-01 00:00:00'),
        (N'HV-128', N'HOÀNG TRỌNG KHÁNH', N'c158-PTDL', '2022-10-01 00:00:00'),
        (N'HV-129', N'HOÀNG VĂN NGUYÊN', N'c158-PTDL', '2022-10-01 00:00:00'),
        (N'HV-130', N'LÊ THỊ MAI', N'c158-PTDL', '2022-10-01 00:00:00'),
        (N'HV-131', N'MAI VŨ NGUYỆT ANH', N'c158-PTDL', '2022-10-01 00:00:00'),
        (N'HV-132', N'NGUYỄN HỮU THẮNG', N'c158-PTDL', '2022-10-01 00:00:00'),
        (N'HV-133', N'ĐẦU VŨ THỊNH', N'c158-PTDL', '2022-10-01 00:00:00'),
        (N'HV-134', N'PHẠM QUANG PHÁT', N'c158-NL', '2022-10-01 00:00:00'),
        (N'HV-135', N'TRƯƠNG THẾ ANH', N'c158-NL', '2022-10-01 00:00:00'),
        (N'HV-136', N'HOÀNG NGỌC LONG', N'c158-NL', '2022-10-01 00:00:00'),
        (N'HV-137', N'HUỲNH BỮU KHANG', N'c158-NL', '2022-10-01 00:00:00'),
        (N'HV-138', N'LÊ TRỌNG THƯỞNG', N'c158-NL', '2022-10-01 00:00:00'),
        (N'HV-139', N'LƯU KIM TOÀN', N'c158-NL', '2022-10-01 00:00:00'),
        (N'HV-140', N'NGUYỄN TẤN SANG', N'c158-NL', '2022-10-01 00:00:00'),
        (N'HV-141', N'NGUYỄN BÁ TƯỚC', N'c158-NL', '2022-10-01 00:00:00'),
        (N'HV-142', N'LÊ ĐỨC Ý', N'c158-ANHTTT', '2022-10-01 00:00:00'),
        (N'HV-143', N'NGUYỄN ĐỨC HÒA', N'c158-ANHTTT', '2022-10-01 00:00:00'),
        (N'HV-144', N'LÊ HUỲNH ĐỨC', N'c158-ANHTTT', '2022-10-01 00:00:00'),
        (N'HV-145', N'HOÀNG THỊ KHÁNH LINH', N'c158-ANHTTT', '2022-10-01 00:00:00'),
        (N'HV-146', N'LƯỜNG THỊ NGÀN', N'c158-ANHTTT', '2022-10-01 00:00:00'),
        (N'HV-147', N'LÊ QUANG TRƯỜNG ANH', N'c158-ANHTTT', '2022-10-01 00:00:00'),
        (N'HV-148', N'PHAN XUÂN TRÁNG', N'c158-ANHTTT', '2022-10-01 00:00:00'),
        (N'HV-149', N'NGUYỄN LÊ HỒNG NHUNG', N'c158-ANHTTT', '2022-10-01 00:00:00');

    /* --- Dai doi c159: 73 hoc vien --- */
    INSERT INTO #HocVienNguon (SoHieu, HoTen, KyHieuLop, TuLuc) VALUES
        (N'HV-150', N'HỒ SỸ VINH', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-151', N'HỨA THU TRÀ', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-152', N'NGUYỄN NGỌC KHUÊ', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-153', N'PHẠM THỊ BÌNH', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-154', N'HUỲNH THẢO QUYÊN', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-155', N'PHẠM THỊ THÙY', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-156', N'TRÁNG THỊ NHUNG', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-157', N'PHẠM MINH HIẾU', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-158', N'HOÀNG THỊ BÍCH TRÂM', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-159', N'LƯƠNG HỒNG QUYÊN', N'c159-CNTT1', '2022-10-01 00:00:00'),
        (N'HV-160', N'ĐẶNG THỊ HỒNG XUÂN', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-161', N'LÊ THỊ HỒNG NGỌC', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-162', N'VŨ LÊ NGỌC MAI', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-163', N'NGUYỄN TRỌNG LINH', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-164', N'NGUYỄN HUY HOÀNG', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-165', N'LÙ NGUYỄN BIÊN HÒA', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-166', N'BÙI QUÝ TRƯỜNG', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-167', N'TRỊNH MINH TRÍ', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-168', N'LÊ TRÍ DŨNG', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-169', N'ĐÀO TRỌNG THUYÊN', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-170', N'ĐÀO VIỆT TOÀN', N'c159-CNTT1', '2021-10-01 00:00:00'),
        (N'HV-171', N'DƯƠNG CÔNG LƯƠNG', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-172', N'NGUYỄN TÔ KHANG VINH', N'c159-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-173', N'Phạm Tiến Dũng', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-174', N'NGUYỄN ĐÌNH TƯ', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-175', N'PHẠM PU TINL', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-176', N'NGUYỄN CẢNH HIỆP', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-177', N'CAO VIỆT NHẬT', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-178', N'TRẦN THANH TÙNG', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-179', N'LÊ THẾ BÌNH', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-180', N'PHAN KHÔI NGUYÊN', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-181', N'BÙI ĐỨC BẰNG', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-182', N'QUẢN ANH MINH', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-183', N'NGUYỄN CÔNG NAM', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-184', N'VŨ NAM KHÁNH', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-185', N'VŨ NGUYỄN TUẤN KIỆT', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-186', N'NGUYỄN PHƯƠNG TÂY', N'c159-CNTT2', '2022-02-01 00:00:00'),
        (N'HV-187', N'HOÀNG PHẠM MINH NHẬT', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-188', N'NGUYỄN HOÀNG THÁI EM', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-189', N'LÝ AN NINH', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-190', N'Trần Văn Tính', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-191', N'Đào Hữu Giang', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-192', N'Huỳnh Tiến Hùng', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-193', N'Bùi Gia Hiếu', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-194', N'Nguyễn Phi Hùng', N'c159-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-195', N'TỐNG VĂN ĐÔNG', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-196', N'ĐỖ MẠNH THÀNH CÔNG', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-197', N'LÊ QUANG NAM', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-198', N'TRẦN TUẤN DŨNG', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-199', N'ĐINH THÀNH NGUYÊN', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-200', N'TRƯƠNG VĂN AN', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-201', N'NGUYỄN NGỌC QUỐC ANH', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-202', N'TÔ THÀNH TÂN', N'c159-CNTT3', '2019-08-01 00:00:00'),
        (N'HV-203', N'ĐẶNG NGỌC KHÁNH', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-204', N'BÙI QUANG MINH', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-205', N'LẠI ĐỨC TÙNG', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-206', N'NGÔ QUANG HIẾU', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-207', N'TRẦN VĂN TUẤN VŨ', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-208', N'NGUYỄN ĐỨC MẠNH', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-209', N'PHẠM THÀNH ĐẠT', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-210', N'ĐỖ PHÚ LUẬN', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-211', N'BÙI DUY HIẾU', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-212', N'NGUYỄN HUY HOÀNG', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-213', N'NGUYỄN HOÀNG PHÚC', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-214', N'NGUYỄN QUỐC TIẾN', N'c159-CNTT3', '2019-08-01 00:00:00'),
        (N'HV-215', N'TRẦN HOÀNG NGỌC ĐẠT', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-216', N'NGUYỄN LÊ KHANG', N'c159-CNTT3', '2023-09-01 00:00:00'),
        (N'HV-217', N'HUỲNH ĐỨC', N'c159-TLHQ', '2023-10-01 00:00:00'),
        (N'HV-218', N'VŨ TRUNG HIẾU', N'c159-TLHQ', '2023-09-01 00:00:00'),
        (N'HV-219', N'LÊ TRỌNG HÒA', N'c159-TLHQ', '2022-10-01 00:00:00'),
        (N'HV-220', N'PHAN NGỌC THÀNH NHÂN', N'c159-TLHQ', '2023-09-01 00:00:00'),
        (N'HV-221', N'ĐỖ DUY KHANG', N'c159-TLHQ', '2023-09-01 00:00:00'),
        (N'HV-222', N'NGUYỄN TIẾN TÀI', N'c159-TLHQ', '2023-09-01 00:00:00');

    /* --- Dai doi c160: 89 hoc vien --- */
    INSERT INTO #HocVienNguon (SoHieu, HoTen, KyHieuLop, TuLuc) VALUES
        (N'HV-253', N'TRẦN TRỌNG HẢI ĐĂNG', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-254', N'BÙI TRUNG KIÊN', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-255', N'LÊ XUÂN BÁCH', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-256', N'TRẦN DUY PHÚC', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-257', N'LƯƠNG MINH TUẤN', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-258', N'SƠN HUỲNH NHƯ', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-259', N'VŨ NGỌC TRƯỜNG SƠN', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-260', N'TẠ TUẤN LINH', N'c160-CNTT1', '2023-09-01 00:00:00'),
        (N'HV-261', N'ĐẶNG NGỌC CHINH', N'c160-CNTT1', '2020-10-01 00:00:00'),
        (N'HV-262', N'NGUYỄN ĐÌNH TÙNG LÂM', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-263', N'NGÔ THANH XUÂN GIAO', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-264', N'TRẦN THỊ NHƯ QUỲNH', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-265', N'NGUYỄN MINH HIẾU', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-266', N'PHẠM THỊ YẾN NHI', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-267', N'NGUYỄN VÕ TRUNG HIẾU', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-268', N'HỒ PHAN VÂN LONG', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-269', N'VŨ QUANG TIẾN', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-270', N'ĐOÀN MINH TUẤN', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-271', N'NGUYỄN ANH KHOA', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-272', N'ĐINH THỊ YẾN', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-273', N'LÊ QUANG HUY', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-274', N'ĐÀM CÔNG TÂM', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-275', N'HOÀNG NAM KHÁNH', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-276', N'LÊ QUANG HUY', N'c160-CNTT1', '2024-09-01 00:00:00'),
        (N'HV-277', N'TRƯƠNG VI THIỆN', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-278', N'PHẠM TIẾN ĐẠT', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-279', N'NGUYỄN TRỌNG BẢO', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-280', N'NGUYỄN HỮU TRƯỜNG SƠN', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-281', N'LÊ KHẢ DUY', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-282', N'HUỲNH GIA HÂN', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-283', N'PHAN ĐĂNG XUÂN', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-284', N'HOÀNG HẢI ĐĂNG', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-285', N'BHNƯỚCH THỊ Y THAO', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-286', N'PHẠM ĐỨC ANH', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-287', N'PHẠM HUYỀN TRANG', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-288', N'BÙI TRI ĐÍCH', N'c160-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-289', N'PHẠM VĂN TRÀ', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-290', N'NGUYỄN BẢO LONG', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-291', N'TRƯƠNG HOÀNG MINH', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-292', N'LÊ MINH HÙNG', N'c160-CNTT2', '2023-09-01 00:00:00'),
        (N'HV-293', N'VŨ NGỌC QUYẾT', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-294', N'NGUYỄN VIỆT HOÀNG', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-295', N'ĐOÀN TUẤN MINH', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-296', N'PHÙNG VINH HIỂN', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-297', N'VÀNG THỊ VI', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-298', N'NGUYỄN NGỌC NAM KHÁNH', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-299', N'ĐỖ QUÝ BẮC', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-300', N'VŨ THỊ THANH XUÂN', N'c160-CNTT2', '2024-09-01 00:00:00'),
        (N'HV-301', N'NGUYỄN NGỌC LINH', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-302', N'NGUYỄN THỊ TÙNG CHI', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-303', N'BÙI NAM ĐÔNG', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-304', N'NGUYỄN VĂN QUANG HUY', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-305', N'NGUYỄN LÊ MINH VŨ', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-306', N'NGUYỄN BẢO DUY', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-307', N'TRẦN NAM KHÁNH', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-308', N'VŨ NGỌC BẢO', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-309', N'HẢNG THỊ MÁI', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-310', N'LÊ ANH MINH', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-311', N'NGUYỄN ĐỨC THỊNH', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-312', N'LÊ HOÀNG TIẾN ĐẠT', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-313', N'VŨ VĂN DƯƠNG', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-314', N'LÊ VĂN HIẾU', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-315', N'NGUYỄN QUANG HƯNG', N'c160-TTNT', '2024-09-01 00:00:00'),
        (N'HV-316', N'TÔN LONG KHÁNH', N'c160-BDATTT', '2024-09-01 00:00:00'),
        (N'HV-317', N'LÝ QUANG TRÍ', N'c160-BDATTT', '2024-09-01 00:00:00'),
        (N'HV-318', N'BÙI THỊ KIM NGÂN', N'c160-BDATTT', '2024-09-01 00:00:00'),
        (N'HV-319', N'NGUYỄN VŨ THÁI DƯƠNG', N'c160-BDATTT', '2024-09-01 00:00:00'),
        (N'HV-320', N'NGUYỄN THỊ HƯƠNG', N'c160-BDATTT', '2024-09-01 00:00:00'),
        (N'HV-321', N'HỒ QUANG VINH', N'c160-BDATTT', '2024-09-01 00:00:00'),
        (N'HV-322', N'TRẦN PHÚ QUÝ', N'c160-BDATTT', '2023-09-01 00:00:00'),
        (N'HV-323', N'DƯƠNG THỊ THU THỦY', N'c160-BDATTT', '2024-09-01 00:00:00'),
        (N'HV-324', N'VŨ VĂN LONG', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-325', N'NGUYỄN QUANG MẠNH', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-326', N'NGUYỄN HẢI HÙNG', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-327', N'PHAN QUANG THẮNG', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-328', N'HỒ KHẮC PHAN', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-329', N'NGUYỄN SƠN THÀNH', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-330', N'NGUYỄN LÂM DANH', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-331', N'VÕ THẾ VĂN', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-332', N'TÒNG THANH ĐỊNH', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-333', N'LÊ TRỌNG ĐỨC', N'c160-TBBKNL', '2024-09-01 00:00:00'),
        (N'HV-334', N'VŨ MẠNH HOÀNG', N'c160-TKCTTL', '2024-09-01 00:00:00'),
        (N'HV-335', N'NGUYỄN THẾ KIỆT', N'c160-TKCTTL', '2024-09-01 00:00:00'),
        (N'HV-336', N'BÙI XUÂN ĐẠT', N'c160-TKCTTL', '2024-09-01 00:00:00'),
        (N'HV-337', N'TRỊNH QUANG MINH', N'c160-TKCTTL', '2024-09-01 00:00:00'),
        (N'HV-338', N'THÁI HOÀNG ANH', N'c160-TKCTTL', '2024-09-01 00:00:00'),
        (N'HV-339', N'NGUYỄN QUANG VINH', N'c160-TKCTTL', '2024-09-01 00:00:00'),
        (N'HV-340', N'HOÀNG ĐẠI LONG', N'c160-TKCTTL', '2024-09-01 00:00:00'),
        (N'HV-341', N'BÙI NHẬT MINH', N'c160-TKCTTL', '2024-09-01 00:00:00');

    /* --- Dai doi cCLC: 90 hoc vien --- */
    INSERT INTO #HocVienNguon (SoHieu, HoTen, KyHieuLop, TuLuc) VALUES
        (N'HV-223', N'HOÀNG MINH BẢO', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-224', N'NGUYỄN NGỌC BÍCH', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-225', N'TRẦN KIM CHÂU', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-226', N'NGUYỄN TRUNG ĐỊNH', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-227', N'NGUYỄN TUẤN GIANG', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-228', N'PHAN ĐÌNH HẢI', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-229', N'PHAN VĂN LƯU', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-230', N'LÊ DUY MẠNH', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-231', N'NGUYỄN HOÀNG MINH', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-232', N'CHU CÔNG NGHĨA', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-233', N'NGUYỄN HỒNG NHUNG', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-234', N'LÊ MINH TÀI', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-235', N'DƯƠNG THẦN THI', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-236', N'TẠ ĐỨC THỌ', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-237', N'BÙI QUANG VŨ', N'cCLC-ANHTTT-K23', '2023-09-01 00:00:00'),
        (N'HV-238', N'ĐẶNG THỊ HỒNG CHINH', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-239', N'HÀ HỒNG ĐĂNG', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-240', N'DIỆP VĂN DU', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-241', N'ĐÀO MINH ĐỨC', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-242', N'ĐINH VĂN HÙNG', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-243', N'VI VĂN HUYỆN', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-244', N'ĐẶNG QUANG MINH', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-245', N'NGUYỄN THỊ THANH NGÂN', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-246', N'TRẦN KHÁNH NGUYÊN', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-247', N'HOÀNG GIA NHẬT', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-248', N'LÒ VĂN THÁI', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-249', N'LÊ QUANG THẮNG', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-250', N'BÙI XUÂN THANH', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-251', N'NGÔ THỊ THU THẢO', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-252', N'NGUYỄN VĂN THỌ', N'cCLC-TT-K23', '2023-09-01 00:00:00'),
        (N'HV-342', N'HOÀNG QUỐC BẢO', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-343', N'VŨ ĐỨC CƯỜNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-344', N'VŨ DUY CƯỜNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-345', N'ĐỒNG MINH CHUNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-346', N'TẠ ĐỨC ANH HÙNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-347', N'NGUYỄN HUY HÙNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-348', N'TRẦN TUẤN KHANG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-349', N'HÀ HUY NGHĨA', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-350', N'NGHIÊM THỊ NHÀN', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-351', N'TRỊNH MINH TIẾN', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-352', N'LÊ ĐÌNH TÙNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-353', N'NGUYỄN THANH TÙNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-354', N'NGUYỄN HUY TƯỜNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-355', N'NGUYỄN DƯƠNG KHÁNH TRUNG', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-356', N'ĐỖ VĂN QUỐC VIỆT', N'cCLC-ANHTTT-K24', '2024-09-01 00:00:00'),
        (N'HV-357', N'PHẠM HOÀNG ANH', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-358', N'NGUYỄN THANH BÌNH', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-359', N'PHÚC VĂN ĐỨC', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-360', N'MAI MINH HOÀNG', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-361', N'BÙI QUÝ HƯNG', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-362', N'HOÀNG LÊ NAM KHÁNH', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-363', N'NGUYỄN GIA KHÁNH', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-364', N'NGUYỄN THÀNH LONG', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-365', N'TẠ ĐỨC MINH', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-366', N'TRẦN TRỌNG HẢI NINH', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-367', N'NGUYỄN PHÚC NGUYÊN', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-368', N'ĐỖ VĂN THUẬN', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-369', N'NGUYỄN HỮU TRƯỜNG', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-370', N'LÊ HOÀNG VIỆT', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-371', N'LÊ QUỐC VỸ', N'cCLC-TT-K24', '2024-09-01 00:00:00'),
        (N'HV-372', N'HOÀNG BẢO MINH', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-373', N'BẠCH NGUYỄN THÁI HOÀNG', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-374', N'NGUYỄN THÁI THỌ', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-375', N'NGUYỄN MINH TÂM', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-376', N'ĐỖ HẢI PHÚ', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-377', N'DƯƠNG HOÀNG PHONG', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-378', N'PHAN MINH ĐỨC', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-379', N'NGUYỄN THỊ KIM NGÂN', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-380', N'TRẦN QUANG ANH', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-381', N'PHẠM ÁNH NGỌC', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-382', N'PHẠM TUẤN ANH', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-383', N'LÊ GIA HUY', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-384', N'LÊ THÀNH MUA', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-385', N'DƯƠNG XUÂN ÂN ĐỨC', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-386', N'LUYỆN NGỌC MINH', N'cCLC-ANHTTT-K25', '2025-09-01 00:00:00'),
        (N'HV-387', N'LÊ ĐỨC TOÀN', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-388', N'LÊ HỒNG MINH', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-389', N'DƯƠNG KIẾN QUỐC', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-390', N'TRẦN DUY HƯNG', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-391', N'NGUYỄN HƯƠNG THẢO', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-392', N'PHẠM XUÂN BẮC', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-393', N'VŨ TIẾN DUY', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-394', N'LÊ ĐỨC TUẤN', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-395', N'NGUYỄN XUÂN QUYỀN', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-396', N'ĐINH DUY THÁI', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-397', N'TỐNG XUÂN HIỆP', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-398', N'NGUYỄN XUÂN TỚI', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-399', N'NGUYỄN TIẾN VIỆT', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-400', N'LÊ THỊ THÙY TRANG', N'cCLC-TT-K25', '2025-09-01 00:00:00'),
        (N'HV-401', N'ĐINH HUY HẢI', N'cCLC-TT-K25', '2025-09-01 00:00:00');

    /* 4. Nap QuanNhan va QuaTrinhDonVi (gan truc tiep vao Lop CN) */
    DECLARE @CB_MacDinh int = (SELECT MaCapBac FROM dbo.CapBac WHERE TenCapBac = N'Chưa cập nhật');
    DECLARE @CV_HocVien int = (SELECT MaChucVu FROM dbo.ChucVu WHERE TenChucVu = N'Học viên');

    INSERT INTO dbo.QuanNhan (SoHieu, HoTen, MaCapBac, MaChucVu, HoatDong)
    SELECT h.SoHieu, h.HoTen, @CB_MacDinh, @CV_HocVien, 1
    FROM #HocVienNguon h
    WHERE NOT EXISTS (
        SELECT 1 FROM dbo.QuanNhan q WHERE q.SoHieu = h.SoHieu
    );

    INSERT INTO dbo.QuaTrinhDonVi (MaQuanNhan, TuLuc, MaDonVi, DenLuc)
    SELECT q.MaQuanNhan, h.TuLuc, d.MaDonVi, NULL
    FROM #HocVienNguon h
    JOIN dbo.QuanNhan q ON q.SoHieu = h.SoHieu
    JOIN dbo.DonVi d    ON d.KyHieu = h.KyHieuLop
    WHERE NOT EXISTS (
        SELECT 1
        FROM dbo.QuaTrinhDonVi qt
        WHERE qt.MaQuanNhan = q.MaQuanNhan
          AND (qt.TuLuc = h.TuLuc OR qt.DenLuc IS NULL)
    );

    DROP TABLE #HocVienNguon;

    COMMIT TRANSACTION;
END TRY
BEGIN CATCH
    ROLLBACK TRANSACTION;
    THROW;
END CATCH;
GO

/* Kiem tra quan so theo tung Lop chuyen nganh va tong hop theo Dai doi */
SELECT
    c.KyHieu AS DaiDoi,
    l.KyHieu AS LopCN,
    l.TenDonVi,
    l.CapDonVi,
    COUNT(qt.MaQuanNhan) AS QuanSoLop
FROM dbo.DonVi l
JOIN dbo.DonVi c ON c.MaDonVi = l.MaDonViCha
LEFT JOIN dbo.QuaTrinhDonVi qt
       ON qt.MaDonVi = l.MaDonVi
      AND qt.DenLuc IS NULL
WHERE l.CapDonVi = 'LOPCN'
GROUP BY c.MaDonVi, c.KyHieu, l.MaDonVi, l.KyHieu, l.TenDonVi, l.CapDonVi
ORDER BY c.MaDonVi, l.MaDonVi;

SELECT
    c.KyHieu AS DaiDoi,
    c.TenDonVi,
    COUNT(qt.MaQuanNhan) AS TongQuanSoDaiDoi
FROM dbo.DonVi c
LEFT JOIN dbo.DonVi l ON l.MaDonViCha = c.MaDonVi
LEFT JOIN dbo.QuaTrinhDonVi qt
       ON qt.MaDonVi = l.MaDonVi
      AND qt.DenLuc IS NULL
WHERE c.CapDonVi = 'DAIDOI'
GROUP BY c.MaDonVi, c.KyHieu, c.TenDonVi
ORDER BY c.MaDonVi;
GO

/* Tong hop so luong doi tuong va quan so sau khi khoi tao */
SELECT
    (SELECT COUNT(*) FROM sys.tables WHERE schema_id IN (SCHEMA_ID('dbo'), SCHEMA_ID('dexuat'))) AS SoBang,
    (SELECT COUNT(*) FROM sys.triggers WHERE parent_class = 1) AS SoTrigger,
    (SELECT COUNT(*) FROM sys.views WHERE schema_id = SCHEMA_ID('dbo')) AS SoView,
    (SELECT COUNT(*) FROM sys.procedures WHERE schema_id IN (SCHEMA_ID('dbo'), SCHEMA_ID('dexuat'))) AS SoThuTuc,
    (SELECT COUNT(*) FROM dbo.DonVi) AS TongDonVi,
    (SELECT COUNT(*) FROM dbo.QuanNhan) AS TongQuanNhan;
GO
/* ============================================================================
   PHAN 7. API THEO NGUOI DUNG (GOP PHAN HE DON VI / PHAN CONG / BAO CAO TAP THE
           VA PHAN HE QUAN SO / VIEC NHO / LICH BAN / BAO CAO CA NHAN)
   Cac form nen goi stored procedure; khong doc/ghi truc tiep cac bang nghiep vu.
   Tai khoan dang nhap @MaTaiKhoan phai duoc xac thuc tai tang ung dung tin cay.
   ============================================================================ */
GO

/* Bo sung quyen quan ly co cau to chuc cay don vi va quan ly quan so. */
IF NOT EXISTS (SELECT 1 FROM dbo.ChucNang WHERE MaChucNang = 'QUAN_LY_DON_VI')
    INSERT INTO dbo.ChucNang (MaChucNang, TenChucNang)
    VALUES ('QUAN_LY_DON_VI', N'Quan ly co cau to chuc cay don vi');

IF NOT EXISTS (SELECT 1 FROM dbo.ChucNang WHERE MaChucNang = 'QUAN_LY_QUAN_SO')
    INSERT INTO dbo.ChucNang (MaChucNang, TenChucNang)
    VALUES ('QUAN_LY_QUAN_SO', N'Quan ly quan so va qua trinh cong tac');
GO

/* Tra ve don vi ma tai khoan duoc phep quan ly theo chuc nang va quyen cap duoi. */
CREATE FUNCTION dbo.fnDonViTrongPhamVi
(
    @MaTaiKhoan int,
    @MaChucNang varchar(30)
)
RETURNS TABLE
AS
RETURN
(
    WITH QuyenGoc AS (
        SELECT cq.MaDonViPhamVi, cq.BaoGomCapDuoi
        FROM dbo.CapQuyen cq
        WHERE cq.MaTaiKhoan = @MaTaiKhoan
          AND cq.MaChucNang = @MaChucNang
    ),
    CayDonVi AS (
        SELECT MaDonViPhamVi AS MaDonVi, BaoGomCapDuoi, 0 AS DoSau
        FROM QuyenGoc
        UNION ALL
        SELECT d.MaDonVi, c.BaoGomCapDuoi, c.DoSau + 1
        FROM CayDonVi c
        JOIN dbo.DonVi d ON d.MaDonViCha = c.MaDonVi
        WHERE c.BaoGomCapDuoi = 1
          AND c.DoSau < 16
    )
    SELECT DISTINCT MaDonVi
    FROM CayDonVi
);
GO

/* ----------------------------------------------------------------------------
   7.1. PHAN HE DON VI, PHAN CONG DON VI, TRIEN KHAI VA BAO CAO TAP THE
   ---------------------------------------------------------------------------- */

/* Tra ve don vi goc va cac don vi cap duoi truc thuoc. */
CREATE FUNCTION dbo.fnDonViCon
(
    @MaDonViGoc int,
    @BaoGomCapDuoi bit
)
RETURNS TABLE
AS
RETURN
(
    WITH CayDonVi AS (
        SELECT d.MaDonVi, 0 AS DoSau
        FROM dbo.DonVi d
        WHERE (@MaDonViGoc IS NULL AND d.MaDonViCha IS NULL)
           OR (@MaDonViGoc IS NOT NULL AND d.MaDonVi = @MaDonViGoc)
        UNION ALL
        SELECT con.MaDonVi, cha.DoSau + 1
        FROM CayDonVi cha
        JOIN dbo.DonVi con ON con.MaDonViCha = cha.MaDonVi
        WHERE @BaoGomCapDuoi = 1
          AND cha.DoSau < 16
    )
    SELECT DISTINCT MaDonVi
    FROM CayDonVi
);
GO

/* Dem quan so dang cong tac cua mot don vi (co tuy chon tinh ca don vi cap duoi). */
CREATE FUNCTION dbo.fnDemQuanSoDonVi
(
    @MaDonVi int,
    @BaoGomCapDuoi bit = 1
)
RETURNS int
AS
BEGIN
    DECLARE @KetQua int = 0;

    IF @MaDonVi IS NULL
        RETURN 0;

    SELECT @KetQua = COUNT(*)
    FROM dbo.QuaTrinhDonVi qt
    JOIN dbo.QuanNhan q ON q.MaQuanNhan = qt.MaQuanNhan
    JOIN dbo.fnDonViCon(@MaDonVi, @BaoGomCapDuoi) dv ON dv.MaDonVi = qt.MaDonVi
    WHERE qt.DenLuc IS NULL
      AND q.HoatDong = 1;

    RETURN (CASE WHEN @KetQua IS NOT NULL THEN @KetQua ELSE 0 END);
END;
GO

/* Tinh ty le phan tram (%) quan so COMAT trong mot bao cao tap the. */
CREATE FUNCTION dbo.fnTyLeThamGiaThucTe
(
    @MaBaoCao bigint
)
RETURNS decimal(5,2)
AS
BEGIN
    IF @MaBaoCao IS NULL
        RETURN 0.00;

    DECLARE @Tong int = 0, @CoMat int = 0;

    SELECT
        @Tong = COUNT(*),
        @CoMat = SUM(CASE WHEN TrangThai = 'COMAT' THEN 1 ELSE 0 END)
    FROM dbo.ThamGiaThucTe
    WHERE MaBaoCao = @MaBaoCao;

    IF (CASE WHEN @Tong IS NOT NULL THEN @Tong ELSE 0 END) = 0
        RETURN 0.00;

    RETURN CAST(@CoMat * 100.0 / @Tong AS decimal(5,2));
END;
GO

/* Read model: thong tin don vi kem don vi cha va quan so hien tai. */
CREATE VIEW dbo.vDonViChiTiet
AS
SELECT
    d.MaDonVi,
    d.KyHieu,
    d.TenDonVi,
    d.CapDonVi,
    d.MaDonViCha,
    cha.KyHieu AS KyHieuDonViCha,
    cha.TenDonVi AS TenDonViCha,
    d.HoatDong,
    dbo.fnDemQuanSoDonVi(d.MaDonVi, 1) AS QuanSoHienTai
FROM dbo.DonVi d
LEFT JOIN dbo.DonVi cha ON cha.MaDonVi = d.MaDonViCha;
GO

/* Read model: moi dong la mot phan cong don vi, kem ke hoach trien khai va bao cao tap the moi nhat. */
CREATE VIEW dbo.vTienDoPhanCongDonVi
AS
WITH TrienKhaiMoiNhat AS (
    SELECT
        tk.MaCongViecGoc,
        tk.MaDonViNhan,
        kh.MaKeHoach,
        kh.SoKeHoach,
        ROW_NUMBER() OVER (
            PARTITION BY tk.MaCongViecGoc, tk.MaDonViNhan
            ORDER BY tk.MaKeHoach DESC
        ) AS ThuTu
    FROM dbo.TrienKhai tk
    JOIN dbo.KeHoach kh ON kh.MaKeHoach = tk.MaKeHoach
)
SELECT
    pc.MaCongViec,
    cv.SoCongViec,
    cv.TenCongViec,
    cv.BatDau AS BatDauCongViec,
    cv.KetThuc AS KetThucCongViec,
    pc.MaDonVi,
    dvNhan.KyHieu AS KyHieuDonViNhan,
    dvNhan.TenDonVi AS TenDonViNhan,
    pc.VaiTro,
    pc.MaDonViGiao,
    dvGiao.TenDonVi AS TenDonViGiao,
    pc.MaNguoiPhuTrach,
    qn.HoTen AS TenNguoiPhuTrach,
    pc.NoiDungPhanViec,
    pc.GiaoLuc,
    tk.MaKeHoach AS MaKeHoachTrienKhai,
    tk.SoKeHoach AS SoKeHoachTrienKhai,
    bc.MaBaoCao,
    (CASE WHEN bc.LanBaoCao IS NOT NULL THEN bc.LanBaoCao ELSE 0 END) AS LanMoiNhat,
    bc.ThucTeLuc,
    bc.KetQua,
    bc.LyDo AS LyDoBaoCao,
    bc.NoiDung AS NoiDungBaoCao,
    CASE WHEN bc.MaBaoCao IS NULL THEN 'CHUA_BAO_CAO' ELSE bc.KetQua END AS TrangThaiBaoCao,
    dbo.fnTyLeThamGiaThucTe(bc.MaBaoCao) AS TyLeCoMatPhanTram
FROM dbo.PhanCongDonVi pc
JOIN dbo.CongViec cv ON cv.MaCongViec = pc.MaCongViec
JOIN dbo.DonVi dvNhan ON dvNhan.MaDonVi = pc.MaDonVi
LEFT JOIN dbo.DonVi dvGiao ON dvGiao.MaDonVi = pc.MaDonViGiao
LEFT JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = pc.MaNguoiPhuTrach
LEFT JOIN TrienKhaiMoiNhat tk
       ON tk.MaCongViecGoc = pc.MaCongViec
      AND tk.MaDonViNhan = pc.MaDonVi
      AND tk.ThuTu = 1
LEFT JOIN dbo.vBaoCaoTapTheMoiNhat bc
       ON bc.MaCongViec = pc.MaCongViec
      AND bc.MaDonVi = pc.MaDonVi;
GO

/* Ham doc bang: tra cuu danh sach phan cong theo cay don vi. */
CREATE FUNCTION dbo.fnDanhSachPhanCongDonVi
(
    @MaCongViec int,
    @MaDonVi int,
    @VaiTro varchar(10)
)
RETURNS TABLE
AS
RETURN
(
    SELECT
        v.MaCongViec,
        v.SoCongViec,
        v.TenCongViec,
        v.MaDonVi,
        v.KyHieuDonViNhan,
        v.TenDonViNhan,
        v.VaiTro,
        v.MaDonViGiao,
        v.TenDonViGiao,
        v.MaNguoiPhuTrach,
        v.TenNguoiPhuTrach,
        v.NoiDungPhanViec,
        v.GiaoLuc,
        v.SoKeHoachTrienKhai
    FROM dbo.vTienDoPhanCongDonVi v
    WHERE (@MaCongViec IS NULL OR v.MaCongViec = @MaCongViec)
      AND (@VaiTro IS NULL OR v.VaiTro = @VaiTro)
      AND (
            @MaDonVi IS NULL
         OR v.MaDonVi IN (SELECT MaDonVi FROM dbo.fnDonViCon(@MaDonVi, 1))
      )
);
GO

/* Ham doc bang: thong ke khoi luong va tien do bao cao cong tac cua don vi va cap duoi. */
CREATE FUNCTION dbo.fnThongKeCongTacDonVi
(
    @MaDonVi int
)
RETURNS TABLE
AS
RETURN
(
    SELECT
        dv.MaDonVi,
        dv.KyHieu,
        dv.TenDonVi,
        dv.CapDonVi,
        dbo.fnDemQuanSoDonVi(dv.MaDonVi, 1) AS QuanSo,
        COUNT(v.MaCongViec) AS TongViecDuocGiao,
        SUM(CASE WHEN v.VaiTro = 'CHUTRI' THEN 1 ELSE 0 END) AS ViecChuTri,
        SUM(CASE WHEN v.VaiTro = 'PHOIHOP' THEN 1 ELSE 0 END) AS ViecPhoiHop,
        SUM(CASE WHEN v.TrangThaiBaoCao = 'HOAN_THANH' THEN 1 ELSE 0 END) AS DaBaoCaoHoanThanh,
        SUM(CASE WHEN v.MaCongViec IS NOT NULL AND v.TrangThaiBaoCao = 'CHUA_BAO_CAO' THEN 1 ELSE 0 END) AS ChuaBaoCao
    FROM dbo.DonVi dv
    JOIN dbo.fnDonViCon(@MaDonVi, 1) c ON c.MaDonVi = dv.MaDonVi
    LEFT JOIN dbo.vTienDoPhanCongDonVi v ON v.MaDonVi = dv.MaDonVi
    GROUP BY dv.MaDonVi, dv.KyHieu, dv.TenDonVi, dv.CapDonVi
);
GO

/* Trigger: chan ngung hoat dong don vi khi con don vi con hoac con quan nhan dang cong tac. */
CREATE TRIGGER dbo.TR_DonVi_KhongNgungKhiConQuanSo
ON dbo.DonVi
AFTER UPDATE
AS
BEGIN
    SET NOCOUNT ON;


    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN deleted d ON d.MaDonVi = i.MaDonVi
        WHERE d.HoatDong = 1
          AND i.HoatDong = 0
          AND EXISTS (
              SELECT 1
              FROM dbo.DonVi con
              WHERE con.MaDonViCha = i.MaDonVi
                AND con.HoatDong = 1
          )
    )
        THROW 52101, N'Khong the ngung hoat dong don vi khi con don vi cap duoi dang hoat dong.', 1;

    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN deleted d ON d.MaDonVi = i.MaDonVi
        WHERE d.HoatDong = 1
          AND i.HoatDong = 0
          AND EXISTS (
              SELECT 1
              FROM dbo.QuaTrinhDonVi qt
              JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = qt.MaQuanNhan
              WHERE qt.MaDonVi = i.MaDonVi
                AND qt.DenLuc IS NULL
                AND qn.HoatDong = 1
          )
    )
        THROW 52102, N'Khong the ngung hoat dong don vi khi van con quan nhan dang cong tac.', 1;
END;
GO

/* Trigger: chan diem danh ThamGiaThucTe neu quan nhan khong thuoc don vi bao cao tai thoi diem ThucTeLuc. */
CREATE TRIGGER dbo.TR_ThamGiaThucTe_KiemTraDonVi
ON dbo.ThamGiaThucTe
AFTER INSERT, UPDATE
AS
BEGIN
    SET NOCOUNT ON;

    IF EXISTS (
        SELECT 1
        FROM inserted i
        JOIN dbo.BaoCaoTapThe b ON b.MaBaoCao = i.MaBaoCao
        WHERE NOT EXISTS (
            SELECT 1
            FROM dbo.QuaTrinhDonVi qt
            WHERE qt.MaQuanNhan = i.MaQuanNhan
              AND qt.TuLuc <= b.ThucTeLuc
              AND (qt.DenLuc IS NULL OR qt.DenLuc > b.ThucTeLuc)
              AND qt.MaDonVi IN (SELECT MaDonVi FROM dbo.fnDonViCon(b.MaDonVi, 1))
        )
    )
        THROW 52104, N'Quan nhan khong thuoc don vi bao cao (hoac cap duoi) tai thoi diem thuc te.', 1;
END;
GO

/* Trigger: chan xoa PhanCongDonVi neu da phat sinh BaoCaoTapThe, ViecNho hoac TrienKhai. */
CREATE TRIGGER dbo.TR_PCDV_KhongXoaKhiDaPhatSinhNghiepVu
ON dbo.PhanCongDonVi
INSTEAD OF DELETE
AS
BEGIN
    SET NOCOUNT ON;

    IF EXISTS (
        SELECT 1
        FROM deleted d
        WHERE EXISTS (SELECT 1 FROM dbo.BaoCaoTapThe b WHERE b.MaCongViec = d.MaCongViec AND b.MaDonVi = d.MaDonVi)
           OR EXISTS (SELECT 1 FROM dbo.ViecNho vn WHERE vn.MaCongViec = d.MaCongViec AND vn.MaDonVi = d.MaDonVi)
           OR EXISTS (SELECT 1 FROM dbo.TrienKhai tk WHERE tk.MaCongViecGoc = d.MaCongViec AND tk.MaDonViNhan = d.MaDonVi)
    )
        THROW 52105, N'Khong the xoa phan cong don vi da co bao cao tap the, viec nho hoac ke hoach trien khai.', 1;

    DELETE p
    FROM dbo.PhanCongDonVi p
    JOIN deleted d ON d.MaCongViec = p.MaCongViec AND d.MaDonVi = p.MaDonVi;
END;
GO

/* Danh sach cay don vi 3 tang (d1 -> Dai doi -> Lop CN) kem quan so hien tai. */
CREATE PROCEDURE dbo.spCayDonVi
    @TuKhoa nvarchar(150) = N'',
    @CapDonVi varchar(10) = NULL
AS
BEGIN
    SET NOCOUNT ON;

    SET @TuKhoa = NULLIF(LTRIM(RTRIM(@TuKhoa)), N'');

    ;WITH CayDonVi AS (
        SELECT
            d.MaDonVi, d.KyHieu, d.TenDonVi, d.CapDonVi, d.MaDonViCha, d.HoatDong,
            0 AS CapDo,
            CAST(d.KyHieu AS nvarchar(300)) AS DuongDan
        FROM dbo.DonVi d
        WHERE d.MaDonViCha IS NULL
        UNION ALL
        SELECT
            con.MaDonVi, con.KyHieu, con.TenDonVi, con.CapDonVi, con.MaDonViCha, con.HoatDong,
            cha.CapDo + 1,
            CAST(cha.DuongDan + N'/' + con.KyHieu AS nvarchar(300))
        FROM CayDonVi cha
        JOIN dbo.DonVi con ON con.MaDonViCha = cha.MaDonVi
        WHERE cha.CapDo < 16
    )
    SELECT
        c.MaDonVi,
        c.KyHieu,
        c.TenDonVi,
        c.CapDonVi,
        c.MaDonViCha,
        c.HoatDong,
        c.CapDo,
        dbo.fnDemQuanSoDonVi(c.MaDonVi, 1) AS QuanSoHienTai
    FROM CayDonVi c
    WHERE (@CapDonVi IS NULL OR c.CapDonVi = @CapDonVi)
      AND (
            @TuKhoa IS NULL
         OR c.KyHieu LIKE N'%' + @TuKhoa + N'%'
         OR c.TenDonVi LIKE N'%' + @TuKhoa + N'%'
      )
    ORDER BY c.DuongDan;
END;
GO

/* Them don vi moi vao cay to chuc va ghi nhat ky thao tac. */
CREATE PROCEDURE dbo.spThemDonVi
    @KyHieu nvarchar(30),
    @TenDonVi nvarchar(200),
    @CapDonVi varchar(10),
    @MaDonViCha int = NULL,
    @MaTaiKhoan int = NULL,
    @MaDonViOut int = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;
    SET @MaDonViOut = NULL;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF @MaTaiKhoan IS NOT NULL
           AND NOT EXISTS (
               SELECT 1
               FROM dbo.TaiKhoan t
               JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
               WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
           )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        IF @KyHieu IS NULL OR LEN(LTRIM(RTRIM(@KyHieu))) = 0
           OR @TenDonVi IS NULL OR LEN(LTRIM(RTRIM(@TenDonVi))) = 0
            THROW 52001, N'Ky hieu va ten don vi khong duoc de trong.', 1;

        IF @CapDonVi IS NULL OR @CapDonVi NOT IN ('TIEUDOAN', 'DAIDOI', 'TRUNGDOI', 'LOPCN', 'TIEUDOI')
            THROW 52002, N'Cap don vi khong hop le.', 1;

        IF EXISTS (SELECT 1 FROM dbo.DonVi WHERE KyHieu = LTRIM(RTRIM(@KyHieu)))
            THROW 52003, N'Ky hieu don vi da ton tai.', 1;

        IF @MaDonViCha IS NOT NULL
           AND NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonViCha AND HoatDong = 1)
            THROW 52004, N'Don vi cha khong ton tai hoac da ngung hoat dong.', 1;

        INSERT INTO dbo.DonVi (KyHieu, TenDonVi, CapDonVi, MaDonViCha, HoatDong)
        VALUES (LTRIM(RTRIM(@KyHieu)), LTRIM(RTRIM(@TenDonVi)), @CapDonVi, @MaDonViCha, 1);

        SET @MaDonViOut = CONVERT(int, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'THEM_DON_VI', 'DON_VI',
                CONVERT(nvarchar(100), @MaDonViOut), LTRIM(RTRIM(@KyHieu)));

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Cap nhat thong tin don vi; trigger TR_DonVi_ChongChuTrinh se tu dong chan vong lap cha-con. */
CREATE PROCEDURE dbo.spSuaDonVi
    @MaDonVi int,
    @KyHieu nvarchar(30),
    @TenDonVi nvarchar(200),
    @CapDonVi varchar(10),
    @MaDonViCha int = NULL,
    @MaTaiKhoan int = NULL
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF @MaTaiKhoan IS NOT NULL
           AND NOT EXISTS (
               SELECT 1
               FROM dbo.TaiKhoan t
               JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
               WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
           )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonVi)
            THROW 52005, N'Don vi khong ton tai.', 1;

        IF @KyHieu IS NULL OR LEN(LTRIM(RTRIM(@KyHieu))) = 0
           OR @TenDonVi IS NULL OR LEN(LTRIM(RTRIM(@TenDonVi))) = 0
            THROW 52001, N'Ky hieu va ten don vi khong duoc de trong.', 1;

        IF @CapDonVi IS NULL OR @CapDonVi NOT IN ('TIEUDOAN', 'DAIDOI', 'TRUNGDOI', 'LOPCN', 'TIEUDOI')
            THROW 52002, N'Cap don vi khong hop le.', 1;

        IF EXISTS (SELECT 1 FROM dbo.DonVi WHERE KyHieu = LTRIM(RTRIM(@KyHieu)) AND MaDonVi <> @MaDonVi)
            THROW 52003, N'Ky hieu don vi da duoc su dung boi don vi khac.', 1;

        UPDATE dbo.DonVi
        SET KyHieu = LTRIM(RTRIM(@KyHieu)),
            TenDonVi = LTRIM(RTRIM(@TenDonVi)),
            CapDonVi = @CapDonVi,
            MaDonViCha = @MaDonViCha
        WHERE MaDonVi = @MaDonVi;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'SUA_DON_VI', 'DON_VI',
                CONVERT(nvarchar(100), @MaDonVi), LTRIM(RTRIM(@KyHieu)));

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Dao trang thai hoat dong don vi; trigger se chan ngung hoat dong neu con quan so. */
CREATE PROCEDURE dbo.spDaoTrangThaiDonVi
    @MaDonVi int,
    @MaTaiKhoan int = NULL
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF @MaTaiKhoan IS NOT NULL
           AND NOT EXISTS (
               SELECT 1
               FROM dbo.TaiKhoan t
               JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
               WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
           )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        DECLARE @HoatDongHienTai bit;

        SELECT @HoatDongHienTai = HoatDong
        FROM dbo.DonVi
        WHERE MaDonVi = @MaDonVi;

        IF @HoatDongHienTai IS NULL
            THROW 52005, N'Don vi khong ton tai.', 1;

        UPDATE dbo.DonVi
        SET HoatDong = CASE WHEN @HoatDongHienTai = 1 THEN 0 ELSE 1 END
        WHERE MaDonVi = @MaDonVi;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'DAO_TRANG_THAI_DV',
            'DON_VI',
            CONVERT(nvarchar(100), @MaDonVi),
            CASE WHEN @HoatDongHienTai = 1 THEN N'Ngung hoat dong' ELSE N'Kich hoat lai' END
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Danh sach phan cong don vi co loc theo cay don vi va phan trang. */
CREATE PROCEDURE dbo.spDanhSachPhanCongDonVi
    @MaCongViec int = NULL,
    @MaDonVi int = NULL,
    @VaiTro varchar(10) = NULL,
    @Trang int = 1,
    @SoDong int = 20
AS
BEGIN
    SET NOCOUNT ON;

    IF @Trang < 1 OR @SoDong < 1 OR @SoDong > 200
        THROW 52035, N'Tham so phan trang phan cong don vi khong hop le.', 1;

    DECLARE @TuDong int = (@Trang - 1) * @SoDong + 1;
    DECLARE @DenDong int = @Trang * @SoDong;
    WITH DanhSach AS (
        SELECT
            MaCongViec, SoCongViec, TenCongViec, MaDonVi,
            KyHieuDonViNhan, TenDonViNhan, VaiTro,
            MaDonViGiao, TenDonViGiao, MaNguoiPhuTrach, TenNguoiPhuTrach,
            NoiDungPhanViec, GiaoLuc, SoKeHoachTrienKhai,
            COUNT_BIG(1) OVER() AS TongBanGhi,
            ROW_NUMBER() OVER (ORDER BY GiaoLuc DESC, MaCongViec DESC) AS RowNum
        FROM dbo.fnDanhSachPhanCongDonVi(@MaCongViec, @MaDonVi, @VaiTro)
    )
    SELECT MaCongViec, SoCongViec, TenCongViec, MaDonVi,
           KyHieuDonViNhan, TenDonViNhan, VaiTro,
           MaDonViGiao, TenDonViGiao, MaNguoiPhuTrach, TenNguoiPhuTrach,
           NoiDungPhanViec, GiaoLuc, SoKeHoachTrienKhai, TongBanGhi
    FROM DanhSach
    WHERE RowNum BETWEEN @TuDong AND @DenDong
    ORDER BY RowNum;
END;
GO

/* Cap nhat noi dung phan viec va nguoi phu trach cua mot phan cong don vi. */
CREATE PROCEDURE dbo.spSuaPhanCongDonVi
    @MaCongViec int,
    @MaDonVi int,
    @NoiDungPhanViec nvarchar(2000),
    @MaNguoiPhuTrach int = NULL,
    @MaTaiKhoan int = NULL
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF @MaTaiKhoan IS NOT NULL
           AND NOT EXISTS (
               SELECT 1
               FROM dbo.TaiKhoan t
               JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
               WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
           )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.PhanCongDonVi
            WHERE MaCongViec = @MaCongViec AND MaDonVi = @MaDonVi
        )
            THROW 52030, N'Ban ghi phan cong don vi khong ton tai.', 1;

        IF @NoiDungPhanViec IS NULL OR LEN(LTRIM(RTRIM(@NoiDungPhanViec))) = 0
            THROW 51170, N'Phai ghi ro noi dung phan viec cua don vi nhan.', 1;

        IF @MaNguoiPhuTrach IS NOT NULL
           AND NOT EXISTS (SELECT 1 FROM dbo.QuanNhan WHERE MaQuanNhan = @MaNguoiPhuTrach AND HoatDong = 1)
            THROW 51135, N'Quan nhan phu trach khong ton tai hoac da ngung hoat dong.', 1;

        UPDATE dbo.PhanCongDonVi
        SET NoiDungPhanViec = LTRIM(RTRIM(@NoiDungPhanViec)),
            MaNguoiPhuTrach = @MaNguoiPhuTrach
        WHERE MaCongViec = @MaCongViec
          AND MaDonVi = @MaDonVi;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'SUA_PHAN_CONG_DV', 'PHAN_CONG_DON_VI',
                CONVERT(nvarchar(200), @MaCongViec) + N':' + CONVERT(nvarchar(200), @MaDonVi), LTRIM(RTRIM(@NoiDungPhanViec)));

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Go phan cong don vi khi chua phat sinh bao cao, viec nho hay ke hoach trien khai. */
CREATE PROCEDURE dbo.spXoaPhanCongDonVi
    @MaCongViec int,
    @MaDonVi int,
    @MaTaiKhoan int = NULL
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF @MaTaiKhoan IS NOT NULL
           AND NOT EXISTS (
               SELECT 1
               FROM dbo.TaiKhoan t
               JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
               WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
           )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.PhanCongDonVi
            WHERE MaCongViec = @MaCongViec AND MaDonVi = @MaDonVi
        )
            THROW 52030, N'Ban ghi phan cong don vi khong ton tai.', 1;

        DELETE FROM dbo.PhanCongDonVi
        WHERE MaCongViec = @MaCongViec
          AND MaDonVi = @MaDonVi;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'XOA_PHAN_CONG_DV', 'PHAN_CONG_DON_VI',
                CONVERT(nvarchar(200), @MaCongViec) + N':' + CONVERT(nvarchar(200), @MaDonVi), N'Da huy phan cong don vi');

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Lap ke hoach trien khai cap duoi tu mot phan cong don vi trong cung giao dich. */
CREATE PROCEDURE dbo.spLapKeHoachTrienKhai
    @MaCongViecGoc int,
    @MaDonViNhan int,
    @SoKeHoach nvarchar(30),
    @TenKeHoach nvarchar(250),
    @NoiDung nvarchar(max),
    @BatDau datetime,
    @KetThuc datetime,
    @MaNguoiLap int,
    @MaKeHoachOut int = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;
    SET @MaKeHoachOut = NULL;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaNguoiLap AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51201, N'Tai khoan nguoi lap khong hop le hoac da bi khoa.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.PhanCongDonVi
            WHERE MaCongViec = @MaCongViecGoc AND MaDonVi = @MaDonViNhan
        )
            THROW 52031, N'Don vi chua duoc phan cong cong viec goc de lap ke hoach trien khai.', 1;

        IF @SoKeHoach IS NULL OR LEN(LTRIM(RTRIM(@SoKeHoach))) = 0
           OR @TenKeHoach IS NULL OR LEN(LTRIM(RTRIM(@TenKeHoach))) = 0
            THROW 52033, N'So ke hoach va ten ke hoach la bat buoc.', 1;

        IF @BatDau IS NULL OR @KetThuc IS NULL OR @BatDau >= @KetThuc
            THROW 52032, N'Thoi gian bat dau ke hoach phai nho hon thoi gian ket thuc.', 1;

        INSERT INTO dbo.KeHoach (SoKeHoach, TenKeHoach, NoiDung, MaDonViLap, MaNguoiLap, BatDau, KetThuc)
        VALUES (LTRIM(RTRIM(@SoKeHoach)), LTRIM(RTRIM(@TenKeHoach)), @NoiDung, @MaDonViNhan, @MaNguoiLap, @BatDau, @KetThuc);

        SET @MaKeHoachOut = CONVERT(int, SCOPE_IDENTITY());

        INSERT INTO dbo.TrienKhai (MaKeHoach, MaCongViecGoc, MaDonViNhan)
        VALUES (@MaKeHoachOut, @MaCongViecGoc, @MaDonViNhan);

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaNguoiLap,
            'LAP_KH_TRIEN_KHAI',
            'TRIEN_KHAI',
            CONVERT(nvarchar(100), @MaKeHoachOut),
            N'Tu CV=' + CONVERT(nvarchar(200), @MaCongViecGoc) + N'; DV=' + CONVERT(nvarchar(200), @MaDonViNhan)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Danh sach tien do bao cao tap the moi nhat theo phan cong don vi. */
CREATE PROCEDURE dbo.spDanhSachBaoCaoTapThe
    @MaCongViec int = NULL,
    @MaDonVi int = NULL,
    @KetQua varchar(20) = NULL,
    @Trang int = 1,
    @SoDong int = 20
AS
BEGIN
    SET NOCOUNT ON;

    IF @Trang < 1 OR @SoDong < 1 OR @SoDong > 200
        THROW 52040, N'Tham so phan trang bao cao tap the khong hop le.', 1;

    DECLARE @TuDong int = (@Trang - 1) * @SoDong + 1;
    DECLARE @DenDong int = @Trang * @SoDong;
    WITH DanhSach AS (
        SELECT
            v.MaCongViec, v.SoCongViec, v.TenCongViec, v.MaDonVi,
            v.KyHieuDonViNhan AS KyHieuDonVi, v.TenDonViNhan AS TenDonVi, v.VaiTro,
            v.MaBaoCao, v.LanMoiNhat, v.ThucTeLuc,
            v.TrangThaiBaoCao AS KetQuaMoiNhat, v.NoiDungBaoCao AS NoiDung, v.TyLeCoMatPhanTram,
            COUNT_BIG(1) OVER() AS TongBanGhi,
            ROW_NUMBER() OVER (ORDER BY v.BatDauCongViec DESC, v.MaCongViec DESC) AS RowNum
        FROM dbo.vTienDoPhanCongDonVi v
        WHERE (@MaCongViec IS NULL OR v.MaCongViec = @MaCongViec)
          AND (@KetQua IS NULL OR v.TrangThaiBaoCao = @KetQua)
          AND (@MaDonVi IS NULL OR v.MaDonVi IN (SELECT MaDonVi FROM dbo.fnDonViCon(@MaDonVi, 1)))
    )
    SELECT MaCongViec, SoCongViec, TenCongViec, MaDonVi, KyHieuDonVi, TenDonVi, VaiTro,
           MaBaoCao, LanMoiNhat, ThucTeLuc, KetQuaMoiNhat, NoiDung, TyLeCoMatPhanTram, TongBanGhi
    FROM DanhSach
    WHERE RowNum BETWEEN @TuDong AND @DenDong
    ORDER BY RowNum;
END;
GO

/* Lich su cac lan nop bao cao tap the cua mot don vi tren mot cong viec. */
CREATE PROCEDURE dbo.spLichSuBaoCaoTapThe
    @MaCongViec int,
    @MaDonVi int
AS
BEGIN
    SET NOCOUNT ON;

    SELECT
        bc.MaBaoCao,
        bc.LanBaoCao,
        bc.ThucTeLuc,
        bc.KetQua,
        bc.LyDo,
        bc.NoiDung,
        qn.HoTen AS NguoiNhap,
        bc.NhapLuc
    FROM dbo.BaoCaoTapThe bc
    JOIN dbo.TaiKhoan tk ON tk.MaTaiKhoan = bc.MaNguoiNhap
    JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = tk.MaQuanNhan
    WHERE bc.MaCongViec = @MaCongViec
      AND bc.MaDonVi = @MaDonVi
    ORDER BY bc.LanBaoCao DESC;
END;
GO

/* Danh sach diem danh quan so tham gia thuc te cua mot bao cao tap the. */
CREATE PROCEDURE dbo.spDanhSachThamGiaThucTe
    @MaBaoCao bigint
AS
BEGIN
    SET NOCOUNT ON;

    SELECT
        tg.MaBaoCao,
        tg.MaQuanNhan,
        qn.SoHieu,
        qn.HoTen,
        dv.TenDonVi AS DonViHienTai,
        tg.TrangThai,
        tg.LyDo
    FROM dbo.ThamGiaThucTe tg
    JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = tg.MaQuanNhan
    LEFT JOIN dbo.QuaTrinhDonVi qt
           ON qt.MaQuanNhan = qn.MaQuanNhan
          AND qt.DenLuc IS NULL
    LEFT JOIN dbo.DonVi dv ON dv.MaDonVi = qt.MaDonVi
    WHERE tg.MaBaoCao = @MaBaoCao
    ORDER BY qn.SoHieu;
END;
GO

/* Diem danh nhanh quan so thuoc don vi bao cao (ke ca cap duoi) tai thoi diem ThucTeLuc. */
CREATE PROCEDURE dbo.spDiemDanhNhanhTheoDonVi
    @MaBaoCao bigint,
    @MaTaiKhoan int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51100, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        DECLARE @MaDonVi int, @ThucTeLuc datetime;

        SELECT @MaDonVi = MaDonVi, @ThucTeLuc = ThucTeLuc
        FROM dbo.BaoCaoTapThe
        WHERE MaBaoCao = @MaBaoCao;

        IF @MaDonVi IS NULL
            THROW 51109, N'Bao cao tap the khong ton tai.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'NOP_BAO_CAO')
            WHERE MaDonVi = @MaDonVi
        )
            THROW 51102, N'Khong co quyen diem danh trong pham vi don vi nay.', 1;

        ;WITH QuanSoDiemDanh AS (
            SELECT DISTINCT
                qt.MaQuanNhan,
                CASE WHEN EXISTS (
                    SELECT 1
                    FROM dbo.LichBan lb
                    WHERE lb.MaQuanNhan = qt.MaQuanNhan
                      AND lb.LoaiBan = 'CUNG'
                      AND lb.BatDau <= @ThucTeLuc
                      AND @ThucTeLuc < lb.KetThuc
                ) THEN 1 ELSE 0 END AS CoLichBanCung
            FROM dbo.QuaTrinhDonVi qt
            JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = qt.MaQuanNhan
            JOIN dbo.fnDonViCon(@MaDonVi, 1) dv ON dv.MaDonVi = qt.MaDonVi
            WHERE qn.HoatDong = 1
              AND qt.TuLuc <= @ThucTeLuc
              AND (qt.DenLuc IS NULL OR qt.DenLuc > @ThucTeLuc)
              AND NOT EXISTS (
                  SELECT 1
                  FROM dbo.ThamGiaThucTe tg
                  WHERE tg.MaBaoCao = @MaBaoCao
                    AND tg.MaQuanNhan = qt.MaQuanNhan
              )
        )
        INSERT INTO dbo.ThamGiaThucTe (MaBaoCao, MaQuanNhan, TrangThai, LyDo)
        SELECT
            @MaBaoCao,
            MaQuanNhan,
            CASE WHEN CoLichBanCung = 1 THEN 'MIEN' ELSE 'COMAT' END,
            CASE WHEN CoLichBanCung = 1 THEN N'Co lich ban CUNG da ghi nhan' ELSE NULL END
        FROM QuanSoDiemDanh;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'DIEM_DANH_NHANH', 'BAO_CAO_TAP_THE',
                CONVERT(nvarchar(100), @MaBaoCao), N'Diem danh tu dong theo quan so don vi');

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* ----------------------------------------------------------------------------
   7.2. PHAN HE QUAN SO, VIEC NHO, LICH BAN VA BAO CAO CA NHAN
   ---------------------------------------------------------------------------- */

/* Read model: quan nhan kem don vi hien tai, cap bac va chuc vu. */
CREATE VIEW dbo.vQuanNhanDonViHienTai
AS
SELECT
    q.MaQuanNhan,
    q.SoHieu,
    q.HoTen,
    q.MaCapBac,
    cb.TenCapBac,
    q.MaChucVu,
    cv.TenChucVu,
    q.HoatDong,
    qt.MaDonVi AS MaDonViHienTai,
    dv.KyHieu AS KyHieuDonViHienTai,
    dv.TenDonVi AS TenDonViHienTai,
    qt.TuLuc AS TuLucDonViHienTai
FROM dbo.QuanNhan q
LEFT JOIN dbo.CapBac cb ON cb.MaCapBac = q.MaCapBac
LEFT JOIN dbo.ChucVu cv ON cv.MaChucVu = q.MaChucVu
LEFT JOIN dbo.QuaTrinhDonVi qt
       ON qt.MaQuanNhan = q.MaQuanNhan
      AND qt.DenLuc IS NULL
LEFT JOIN dbo.DonVi dv ON dv.MaDonVi = qt.MaDonVi;
GO

/* Read model: moi dong la mot quan he giao viec ca nhan, kem bao cao moi nhat. */
CREATE VIEW dbo.vTienDoPhanCongCaNhan
AS
SELECT
    vn.MaViecNho,
    vn.MaViecNhoCha,
    vn.MaCongViec,
    vn.MaDonVi,
    dv.KyHieu AS KyHieuDonViChiaViec,
    dv.TenDonVi AS TenDonViChiaViec,
    cv.SoCongViec,
    cv.TenCongViec,
    vn.TenViecNho,
    vn.NoiDung AS NoiDungViecNho,
    vn.BatDau,
    vn.KetThuc,
    pc.MaQuanNhan,
    qn.SoHieu,
    qn.HoTen,
    pc.GiaoLuc,
    qh.MaDonViHienTai,
    qh.TenDonViHienTai,
    bc.MaBaoCaoCaNhan,
    bc.LanBaoCao,
    bc.KetQua,
    bc.LyDo,
    bc.NoiDung AS NoiDungBaoCao,
    bc.ThucTeLuc,
    bc.NhapLuc,
    CASE WHEN bc.MaBaoCaoCaNhan IS NULL THEN 'CHUA_BAO_CAO' ELSE bc.KetQua END AS TrangThaiBaoCao
FROM dbo.PhanCongCaNhan pc
JOIN dbo.ViecNho vn ON vn.MaViecNho = pc.MaViecNho
JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = pc.MaQuanNhan
JOIN dbo.DonVi dv ON dv.MaDonVi = vn.MaDonVi
JOIN dbo.CongViec cv ON cv.MaCongViec = vn.MaCongViec
LEFT JOIN dbo.vQuanNhanDonViHienTai qh ON qh.MaQuanNhan = pc.MaQuanNhan
LEFT JOIN dbo.vBaoCaoCaNhanMoiNhat bc
       ON bc.MaViecNho = pc.MaViecNho
      AND bc.MaQuanNhan = pc.MaQuanNhan;
GO

/* Them quan nhan va don vi ban dau trong cung mot giao dich. */
CREATE PROCEDURE dbo.spThemQuanNhan
    @SoHieu nvarchar(30),
    @HoTen nvarchar(150),
    @MaCapBac int,
    @MaChucVu int,
    @MaDonVi int,
    @TuLuc datetime,
    @MaTaiKhoan int,
    @MaQuanNhanOut int OUTPUT
AS
BEGIN
    SET NOCOUNT ON;
    SET @MaQuanNhanOut = NULL;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan
              AND t.Khoa = 0
              AND q.HoatDong = 1
        )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        IF @SoHieu IS NULL OR LEN(LTRIM(RTRIM(@SoHieu))) = 0
           OR @HoTen IS NULL OR LEN(LTRIM(RTRIM(@HoTen))) = 0
           OR @TuLuc IS NULL
            THROW 51202, N'So hieu, ho ten va thoi diem cong tac la bat buoc.', 1;

        IF @TuLuc > GETDATE()
            THROW 51215, N'Ngay bat dau cong tac khong duoc nam trong tuong lai.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.CapBac WHERE MaCapBac = @MaCapBac)
           OR NOT EXISTS (SELECT 1 FROM dbo.ChucVu WHERE MaChucVu = @MaChucVu)
            THROW 51203, N'Cap bac hoac chuc vu khong ton tai.', 1;

        IF NOT EXISTS (
            SELECT 1 FROM dbo.DonVi
            WHERE MaDonVi = @MaDonVi AND HoatDong = 1
        )
            THROW 51204, N'Don vi khong ton tai hoac da ngung hoat dong.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'QUAN_LY_QUAN_SO')
            WHERE MaDonVi = @MaDonVi
        )
            THROW 51205, N'Khong co quyen quan ly quan so trong don vi nay.', 1;

        INSERT INTO dbo.QuanNhan (SoHieu, HoTen, MaCapBac, MaChucVu)
        VALUES (LTRIM(RTRIM(@SoHieu)), LTRIM(RTRIM(@HoTen)), @MaCapBac, @MaChucVu);

        SET @MaQuanNhanOut = CONVERT(int, SCOPE_IDENTITY());

        INSERT INTO dbo.QuaTrinhDonVi (MaQuanNhan, TuLuc, MaDonVi, DenLuc)
        VALUES (@MaQuanNhanOut, @TuLuc, @MaDonVi, NULL);

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'THEM_QUAN_NHAN', 'QUAN_NHAN',
                CONVERT(nvarchar(100), @MaQuanNhanOut), @SoHieu);

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Dieu chuyen: dong don vi cu, them don vi moi, trigger se chan khoang chong cheo. */
CREATE PROCEDURE dbo.spDieuChuyenQuanNhan
    @MaQuanNhan int,
    @MaDonViMoi int,
    @ThoiDiem datetime,
    @MaTaiKhoan int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan
              AND t.Khoa = 0
              AND q.HoatDong = 1
        )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.QuanNhan WHERE MaQuanNhan = @MaQuanNhan AND HoatDong = 1)
            THROW 51139, N'Quan nhan khong ton tai hoac da ngung hoat dong.', 1;

        IF @ThoiDiem IS NULL
            THROW 51206, N'Thoi diem dieu chuyen la bat buoc.', 1;
        IF @ThoiDiem > GETDATE()
            THROW 51216, N'Thoi diem dieu chuyen khong duoc nam trong tuong lai.', 1;

        IF NOT EXISTS (
            SELECT 1 FROM dbo.DonVi
            WHERE MaDonVi = @MaDonViMoi AND HoatDong = 1
        )
            THROW 51204, N'Don vi moi khong ton tai hoac da ngung hoat dong.', 1;

        DECLARE @MaDonViCu int, @TuLucCu datetime;

        SELECT @MaDonViCu = MaDonVi, @TuLucCu = TuLuc
        FROM dbo.QuaTrinhDonVi
        WHERE MaQuanNhan = @MaQuanNhan
          AND DenLuc IS NULL;

        IF @MaDonViCu IS NULL
            THROW 51207, N'Quan nhan chua co don vi cong tac hien tai.', 1;

        IF @MaDonViCu = @MaDonViMoi
            THROW 51208, N'Quan nhan dang thuoc don vi duoc chon.', 1;

        IF @ThoiDiem <= @TuLucCu
            THROW 51209, N'Thoi diem dieu chuyen phai sau thoi diem bat dau tai don vi hien tai.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'QUAN_LY_QUAN_SO')
            WHERE MaDonVi = @MaDonViCu
        )
        OR NOT EXISTS (
            SELECT 1
            FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'QUAN_LY_QUAN_SO')
            WHERE MaDonVi = @MaDonViMoi
        )
            THROW 51205, N'Khong co quyen dieu chuyen trong pham vi don vi cu va don vi moi.', 1;

        UPDATE dbo.QuaTrinhDonVi
        SET DenLuc = @ThoiDiem
        WHERE MaQuanNhan = @MaQuanNhan
          AND TuLuc = @TuLucCu
          AND DenLuc IS NULL;

        IF @@ROWCOUNT <> 1
            THROW 51210, N'Qua trinh cong tac vua thay doi; hay tai lai du lieu.', 1;

        INSERT INTO dbo.QuaTrinhDonVi (MaQuanNhan, TuLuc, MaDonVi, DenLuc)
        VALUES (@MaQuanNhan, @ThoiDiem, @MaDonViMoi, NULL);

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'DIEU_CHUYEN_DV', 'QUAN_NHAN',
                CONVERT(nvarchar(100), @MaQuanNhan),
                N'DV cu=' + CONVERT(nvarchar(200), @MaDonViCu) + N'; DV moi=' + CONVERT(nvarchar(200), @MaDonViMoi));

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Danh sach quan nhan theo quyen QUAN_LY_QUAN_SO. */
CREATE PROCEDURE dbo.spLayQuanNhanTrongPhamVi
    @MaTaiKhoan int,
    @MaDonVi int = NULL,
    @TuKhoa nvarchar(150) = NULL,
    @HoatDong bit = NULL,
    @PageNumber int = 1,
    @PageSize int = 50
AS
BEGIN
    SET NOCOUNT ON;

    IF NOT EXISTS (
        SELECT 1
        FROM dbo.TaiKhoan t
        JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
        WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
    )
        THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

    IF NOT EXISTS (
        SELECT 1
        FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'QUAN_LY_QUAN_SO')
    )
        THROW 51205, N'Tai khoan khong co quyen xem quan so.', 1;

    IF @PageNumber < 1 OR @PageSize < 1 OR @PageSize > 200
        THROW 51214, N'Tham so phan trang quan so khong hop le.', 1;

    SET @TuKhoa = NULLIF(LTRIM(RTRIM(@TuKhoa)), N'');

    ;WITH KetQua AS (
        SELECT
            q.MaQuanNhan, q.SoHieu, q.HoTen, q.MaCapBac, q.TenCapBac,
            q.MaChucVu, q.TenChucVu, q.HoatDong, q.MaDonViHienTai,
            q.KyHieuDonViHienTai, q.TenDonViHienTai, q.TuLucDonViHienTai
        FROM dbo.vQuanNhanDonViHienTai q
        JOIN dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'QUAN_LY_QUAN_SO') p
          ON p.MaDonVi = q.MaDonViHienTai
        WHERE (@MaDonVi IS NULL OR q.MaDonViHienTai = @MaDonVi)
          AND (@HoatDong IS NULL OR q.HoatDong = @HoatDong)
          AND (
                @TuKhoa IS NULL
             OR q.SoHieu LIKE @TuKhoa + N'%'
             OR q.HoTen LIKE @TuKhoa + N'%'
          )
    )
, PhanTrang AS (
        SELECT *, COUNT_BIG(1) OVER() AS TongSoDong,
               ROW_NUMBER() OVER (ORDER BY TenDonViHienTai, SoHieu) AS RowNum
        FROM KetQua
    )
    SELECT MaQuanNhan, SoHieu, HoTen, MaCapBac, TenCapBac, MaChucVu, TenChucVu,
           HoatDong, MaDonViHienTai, KyHieuDonViHienTai, TenDonViHienTai, TuLucDonViHienTai, TongSoDong
    FROM PhanTrang
    WHERE RowNum BETWEEN ((@PageNumber - 1) * @PageSize + 1) AND (@PageNumber * @PageSize)
    ORDER BY RowNum;
END;
GO

/* Danh sach viec nho theo don vi duoc phep phan cong; mot dong moi viec nho. */
CREATE PROCEDURE dbo.spLayViecNhoTrongPhamVi
    @MaTaiKhoan int,
    @MaDonVi int = NULL,
    @MaCongViec int = NULL,
    @PageNumber int = 1,
    @PageSize int = 50
AS
BEGIN
    SET NOCOUNT ON;

    IF NOT EXISTS (
        SELECT 1
        FROM dbo.TaiKhoan t
        JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
        WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
    )
        THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

    IF NOT EXISTS (
        SELECT 1 FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'PHAN_CONG')
    )
        THROW 51136, N'Tai khoan khong co quyen xem phan cong.', 1;

    IF @PageNumber < 1 OR @PageSize < 1 OR @PageSize > 200
        THROW 51217, N'Tham so phan trang viec nho khong hop le.', 1;

    WITH DanhSach AS (
        SELECT
            vn.MaViecNho, vn.MaViecNhoCha, vn.MaCongViec, vn.MaDonVi,
            dv.KyHieu AS KyHieuDonVi, dv.TenDonVi,
            cv.SoCongViec, cv.TenCongViec,
            vn.TenViecNho, vn.NoiDung, vn.BatDau, vn.KetThuc,
            COUNT(pc.MaQuanNhan) AS SoQuanNhanDuocGiao,
            COUNT_BIG(1) OVER() AS TongSoDong,
            ROW_NUMBER() OVER (ORDER BY vn.BatDau, vn.MaViecNho) AS RowNum
        FROM dbo.ViecNho vn
        JOIN dbo.DonVi dv ON dv.MaDonVi = vn.MaDonVi
        JOIN dbo.CongViec cv ON cv.MaCongViec = vn.MaCongViec
        JOIN dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'PHAN_CONG') p ON p.MaDonVi = vn.MaDonVi
        LEFT JOIN dbo.PhanCongCaNhan pc ON pc.MaViecNho = vn.MaViecNho
        WHERE (@MaDonVi IS NULL OR vn.MaDonVi = @MaDonVi)
          AND (@MaCongViec IS NULL OR vn.MaCongViec = @MaCongViec)
        GROUP BY
            vn.MaViecNho, vn.MaViecNhoCha, vn.MaCongViec, vn.MaDonVi,
            dv.KyHieu, dv.TenDonVi, cv.SoCongViec, cv.TenCongViec,
            vn.TenViecNho, vn.NoiDung, vn.BatDau, vn.KetThuc
    )
    SELECT MaViecNho, MaViecNhoCha, MaCongViec, MaDonVi, KyHieuDonVi, TenDonVi,
           SoCongViec, TenCongViec, TenViecNho, NoiDung, BatDau, KetThuc,
           SoQuanNhanDuocGiao, TongSoDong
    FROM DanhSach
    WHERE RowNum BETWEEN ((@PageNumber - 1) * @PageSize + 1) AND (@PageNumber * @PageSize)
    ORDER BY RowNum;
END;
GO

/* Danh sach viec nho cua chinh quan nhan gan voi tai khoan dang nhap. */
CREATE PROCEDURE dbo.spLayViecNhoCuaToi
    @MaTaiKhoan int,
    @ChiChuaBaoCao bit = 0,
    @PageNumber int = 1,
    @PageSize int = 50
AS
BEGIN
    SET NOCOUNT ON;

    DECLARE @MaQuanNhan int;

    SELECT @MaQuanNhan = q.MaQuanNhan
    FROM dbo.TaiKhoan t
    JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
    WHERE t.MaTaiKhoan = @MaTaiKhoan
      AND t.Khoa = 0
      AND q.HoatDong = 1;

    IF @MaQuanNhan IS NULL
        THROW 51201, N'Tai khoan khong hop le hoac quan nhan da ngung hoat dong.', 1;

    IF @PageNumber < 1 OR @PageSize < 1 OR @PageSize > 200
        THROW 51218, N'Tham so phan trang viec cua toi khong hop le.', 1;

    WITH DanhSach AS (
        SELECT
            MaViecNho, MaViecNhoCha, MaCongViec, MaDonVi,
            KyHieuDonViChiaViec, TenDonViChiaViec,
            SoCongViec, TenCongViec, TenViecNho, NoiDungViecNho,
            BatDau, KetThuc, MaQuanNhan, SoHieu, HoTen, GiaoLuc,
            MaDonViHienTai, TenDonViHienTai, MaBaoCaoCaNhan, LanBaoCao,
            KetQua, LyDo, NoiDungBaoCao, ThucTeLuc, NhapLuc, TrangThaiBaoCao,
            COUNT_BIG(1) OVER() AS TongSoDong,
            ROW_NUMBER() OVER (ORDER BY BatDau, MaViecNho) AS RowNum
        FROM dbo.vTienDoPhanCongCaNhan
        WHERE MaQuanNhan = @MaQuanNhan
          AND (@ChiChuaBaoCao = 0 OR MaBaoCaoCaNhan IS NULL)
    )
    SELECT MaViecNho, MaViecNhoCha, MaCongViec, MaDonVi,
           KyHieuDonViChiaViec, TenDonViChiaViec,
           SoCongViec, TenCongViec, TenViecNho, NoiDungViecNho,
           BatDau, KetThuc, MaQuanNhan, SoHieu, HoTen, GiaoLuc,
           MaDonViHienTai, TenDonViHienTai, MaBaoCaoCaNhan, LanBaoCao,
           KetQua, LyDo, NoiDungBaoCao, ThucTeLuc, NhapLuc, TrangThaiBaoCao, TongSoDong
    FROM DanhSach
    WHERE RowNum BETWEEN ((@PageNumber - 1) * @PageSize + 1) AND (@PageNumber * @PageSize)
    ORDER BY RowNum;
END;
GO

/* Lich ban trong pham vi don vi ma tai khoan duoc phep phan cong. */
CREATE PROCEDURE dbo.spLayLichBanTrongPhamVi
    @MaTaiKhoan int,
    @MaQuanNhan int = NULL,
    @Tu datetime = NULL,
    @Den datetime = NULL,
    @PageNumber int = 1,
    @PageSize int = 50
AS
BEGIN
    SET NOCOUNT ON;

    IF NOT EXISTS (
        SELECT 1
        FROM dbo.TaiKhoan t
        JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
        WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
    )
        THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

    IF NOT EXISTS (SELECT 1 FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'PHAN_CONG'))
        THROW 51136, N'Tai khoan khong co quyen xem lich ban trong pham vi don vi.', 1;

    IF @PageNumber < 1 OR @PageSize < 1 OR @PageSize > 200
        THROW 51219, N'Tham so phan trang lich ban khong hop le.', 1;

    IF @Tu IS NOT NULL AND @Den IS NOT NULL AND @Tu >= @Den
        THROW 51220, N'Tu ngay phai nho hon den ngay.', 1;

    WITH DanhSach AS (
        SELECT
            lb.MaLichBan, lb.MaQuanNhan, q.SoHieu, q.HoTen,
            q.MaDonViHienTai, q.TenDonViHienTai,
            lb.BatDau, lb.KetThuc, lb.LoaiBan, lb.LyDo,
            lb.MaNguoiNhap, lb.NhapLuc,
            COUNT_BIG(1) OVER() AS TongSoDong,
            ROW_NUMBER() OVER (ORDER BY lb.BatDau, q.SoHieu) AS RowNum
        FROM dbo.LichBan lb
        JOIN dbo.vQuanNhanDonViHienTai q ON q.MaQuanNhan = lb.MaQuanNhan
        JOIN dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'PHAN_CONG') p ON p.MaDonVi = q.MaDonViHienTai
        WHERE (@MaQuanNhan IS NULL OR lb.MaQuanNhan = @MaQuanNhan)
          AND (@Tu IS NULL OR lb.KetThuc > @Tu)
          AND (@Den IS NULL OR lb.BatDau < @Den)
    )
    SELECT MaLichBan, MaQuanNhan, SoHieu, HoTen, MaDonViHienTai, TenDonViHienTai,
           BatDau, KetThuc, LoaiBan, LyDo, MaNguoiNhap, NhapLuc, TongSoDong
    FROM DanhSach
    WHERE RowNum BETWEEN ((@PageNumber - 1) * @PageSize + 1) AND (@PageNumber * @PageSize)
    ORDER BY RowNum;
END;
GO

/* Bao cao va lich su trong pham vi NOP_BAO_CAO. */
CREATE PROCEDURE dbo.spLayBaoCaoCaNhanTrongPhamVi
    @MaTaiKhoan int,
    @MaViecNho int = NULL,
    @MaQuanNhan int = NULL,
    @PageNumber int = 1,
    @PageSize int = 50,
    @ChiLayMoiNhat bit = 0
AS
BEGIN
    SET NOCOUNT ON;

    IF NOT EXISTS (
        SELECT 1
        FROM dbo.TaiKhoan t
        JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
        WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
    )
        THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

    IF NOT EXISTS (
        SELECT 1 FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'NOP_BAO_CAO')
    )
        THROW 51102, N'Tai khoan khong co quyen xem bao cao ca nhan.', 1;

    IF @PageNumber < 1 OR @PageSize < 1 OR @PageSize > 200
        THROW 51221, N'Tham so phan trang bao cao ca nhan khong hop le.', 1;

    ;WITH BaoCaoTrongPhamVi AS (
        SELECT b.MaBaoCaoCaNhan, b.MaViecNho, vn.TenViecNho, vn.MaCongViec,
               vn.MaDonVi AS MaDonViViecNho, b.MaQuanNhan, q.SoHieu, q.HoTen,
               b.LanBaoCao, b.KetQua, b.LyDo, b.NoiDung, b.ThucTeLuc, b.MaNguoiNhap, b.NhapLuc,
               ROW_NUMBER() OVER (PARTITION BY b.MaViecNho, b.MaQuanNhan ORDER BY b.LanBaoCao DESC, b.MaBaoCaoCaNhan DESC) AS ThuTuMoi
        FROM dbo.BaoCaoCaNhan b
        JOIN dbo.ViecNho vn ON vn.MaViecNho = b.MaViecNho
        JOIN dbo.vQuanNhanDonViHienTai q ON q.MaQuanNhan = b.MaQuanNhan
        WHERE (EXISTS (SELECT 1 FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'NOP_BAO_CAO') p WHERE p.MaDonVi = vn.MaDonVi)
            OR EXISTS (SELECT 1 FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'NOP_BAO_CAO') p WHERE p.MaDonVi = q.MaDonViHienTai))
          AND (@MaViecNho IS NULL OR b.MaViecNho = @MaViecNho)
          AND (@MaQuanNhan IS NULL OR b.MaQuanNhan = @MaQuanNhan)
    ), DaLoc AS (
        SELECT * FROM BaoCaoTrongPhamVi WHERE @ChiLayMoiNhat = 0 OR ThuTuMoi = 1
    )
, PhanTrang AS (
        SELECT MaBaoCaoCaNhan, MaViecNho, TenViecNho, MaCongViec, MaDonViViecNho, MaQuanNhan, SoHieu, HoTen,
               LanBaoCao, KetQua, LyDo, NoiDung, ThucTeLuc, MaNguoiNhap, NhapLuc,
               COUNT_BIG(1) OVER() AS TongSoDong,
               ROW_NUMBER() OVER (ORDER BY MaViecNho, MaQuanNhan, LanBaoCao DESC) AS RowNum
        FROM DaLoc
    )
    SELECT MaBaoCaoCaNhan, MaViecNho, TenViecNho, MaCongViec, MaDonViViecNho, MaQuanNhan, SoHieu, HoTen,
           LanBaoCao, KetQua, LyDo, NoiDung, ThucTeLuc, MaNguoiNhap, NhapLuc, TongSoDong
    FROM PhanTrang
    WHERE RowNum BETWEEN ((@PageNumber - 1) * @PageSize + 1) AND (@PageNumber * @PageSize)
    ORDER BY RowNum;
END;
GO

CREATE PROCEDURE dbo.spLayPhanCongCaNhanTrongPhamVi
    @MaTaiKhoan int,
    @MaViecNho int,
    @PageNumber int = 1,
    @PageSize int = 100
AS
BEGIN
    SET NOCOUNT ON;

    IF NOT EXISTS (
        SELECT 1 FROM dbo.TaiKhoan t
        JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
        WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
    )
        THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

    IF @PageNumber < 1 OR @PageSize < 1 OR @PageSize > 200
        THROW 51222, N'Tham so phan trang danh sach phan cong khong hop le.', 1;

    IF NOT EXISTS (
        SELECT 1 FROM dbo.ViecNho vn
        JOIN dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'PHAN_CONG') p ON p.MaDonVi = vn.MaDonVi
        WHERE vn.MaViecNho = @MaViecNho
    )
        THROW 51136, N'Viec nho khong ton tai trong pham vi phan cong cua tai khoan.', 1;

    WITH DanhSach AS (
        SELECT *, COUNT_BIG(1) OVER() AS TongSoDong,
               ROW_NUMBER() OVER (ORDER BY SoHieu, MaQuanNhan) AS RowNum
        FROM dbo.vTienDoPhanCongCaNhan
        WHERE MaViecNho = @MaViecNho
    )
    SELECT MaViecNho, MaViecNhoCha, MaCongViec, MaDonVi,
           KyHieuDonViChiaViec, TenDonViChiaViec,
           SoCongViec, TenCongViec, TenViecNho, NoiDungViecNho,
           BatDau, KetThuc, MaQuanNhan, SoHieu, HoTen, GiaoLuc,
           MaDonViHienTai, TenDonViHienTai, MaBaoCaoCaNhan, LanBaoCao,
           KetQua, LyDo, NoiDungBaoCao, ThucTeLuc, NhapLuc, TrangThaiBaoCao, TongSoDong
    FROM DanhSach
    WHERE RowNum BETWEEN ((@PageNumber - 1) * @PageSize + 1) AND (@PageNumber * @PageSize)
    ORDER BY RowNum;
END;
GO

/* Huy lich ban co kiem tra pham vi va ghi nhat ky truoc khi xoa. */
CREATE PROCEDURE dbo.spHuyLichBan
    @MaLichBan bigint,
    @MaTaiKhoan int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        DECLARE @MaQuanNhan int, @MaDonVi int, @LyDo nvarchar(500);

        SELECT @MaQuanNhan = lb.MaQuanNhan, @LyDo = lb.LyDo
        FROM dbo.LichBan lb
        WHERE lb.MaLichBan = @MaLichBan;

        IF @MaQuanNhan IS NULL
            THROW 51211, N'Khong tim thay lich ban.', 1;

        SELECT @MaDonVi = MaDonViHienTai
        FROM dbo.vQuanNhanDonViHienTai
        WHERE MaQuanNhan = @MaQuanNhan;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'PHAN_CONG')
            WHERE MaDonVi = @MaDonVi
        )
            THROW 51136, N'Khong co quyen huy lich ban trong pham vi don vi nay.', 1;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'HUY_LICH_BAN', 'LICH_BAN',
                CONVERT(nvarchar(100), @MaLichBan), @LyDo);

        DELETE FROM dbo.LichBan WHERE MaLichBan = @MaLichBan;

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Go phan cong chi khi chua co bao cao; neu da bao cao thi giu nguyen lich su. */
CREATE PROCEDURE dbo.spHuyPhanCongCaNhan
    @MaViecNho int,
    @MaQuanNhan int,
    @MaTaiKhoan int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoan AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51201, N'Tai khoan khong hop le hoac da bi khoa.', 1;

        DECLARE @MaDonVi int;

        SELECT @MaDonVi = vn.MaDonVi
        FROM dbo.ViecNho vn
        JOIN dbo.PhanCongCaNhan pc
          ON pc.MaViecNho = vn.MaViecNho
         AND pc.MaQuanNhan = @MaQuanNhan
        WHERE vn.MaViecNho = @MaViecNho;

        IF @MaDonVi IS NULL
            THROW 51212, N'Khong tim thay phan cong ca nhan.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.fnDonViTrongPhamVi(@MaTaiKhoan, 'PHAN_CONG')
            WHERE MaDonVi = @MaDonVi
        )
            THROW 51136, N'Khong co quyen go phan cong trong pham vi don vi nay.', 1;

        IF EXISTS (
            SELECT 1 FROM dbo.BaoCaoCaNhan
            WHERE MaViecNho = @MaViecNho AND MaQuanNhan = @MaQuanNhan
        )
            THROW 51213, N'Khong the go phan cong vi quan nhan da co bao cao; hay giu lich su.', 1;

        DELETE FROM dbo.PhanCongCaNhan
        WHERE MaViecNho = @MaViecNho
          AND MaQuanNhan = @MaQuanNhan;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'HUY_PHAN_CONG_CN', 'PHAN_CONG_CA_NHAN',
                CONVERT(nvarchar(200), @MaViecNho) + N':' + CONVERT(nvarchar(200), @MaQuanNhan), N'Go phan cong');

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Bao cao tu tai khoan ca nhan: MaQuanNhan duoc lay tu TaiKhoan, khong nhan tu form. */
CREATE PROCEDURE dbo.spNopBaoCaoCuaToi
    @MaTaiKhoan int,
    @MaViecNho int,
    @ThucTeLuc datetime,
    @KetQua varchar(20),
    @LyDo nvarchar(1000) = NULL,
    @NoiDung nvarchar(2000) = NULL,
    @MaBaoCaoCaNhanOut bigint OUTPUT
AS
BEGIN
    SET NOCOUNT ON;
    SET @MaBaoCaoCaNhanOut = NULL;

    BEGIN TRY
        BEGIN TRANSACTION;

        DECLARE @MaQuanNhan int;

        SELECT @MaQuanNhan = q.MaQuanNhan
        FROM dbo.TaiKhoan t
        JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
        WHERE t.MaTaiKhoan = @MaTaiKhoan
          AND t.Khoa = 0
          AND q.HoatDong = 1;

        IF @MaQuanNhan IS NULL
            THROW 51201, N'Tai khoan khong hop le hoac quan nhan da ngung hoat dong.', 1;

        IF @ThucTeLuc IS NULL
            THROW 51104, N'Phai nhap thoi diem thuc te.', 1;

        IF @KetQua IS NULL OR @KetQua NOT IN ('DANG_LAM', 'HOAN_THANH', 'KHONG_HOAN_THANH')
            THROW 51105, N'Ket qua bao cao khong hop le.', 1;

        IF @KetQua = 'KHONG_HOAN_THANH'
           AND (@LyDo IS NULL OR LEN(LTRIM(RTRIM(@LyDo))) = 0)
            THROW 51106, N'Bao cao KHONG_HOAN_THANH phai co ly do.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.PhanCongCaNhan
            WHERE MaViecNho = @MaViecNho
              AND MaQuanNhan = @MaQuanNhan
        )
            THROW 51101, N'Ban chua duoc phan cong viec nho nay.', 1;

        DECLARE @MaCongViec int;
        SELECT @MaCongViec = vn.MaCongViec
        FROM dbo.ViecNho vn
        WHERE vn.MaViecNho = @MaViecNho;

        IF @MaCongViec IS NULL
            THROW 51172, N'Viec nho khong ton tai.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CongViec c
            WHERE c.MaCongViec = @MaCongViec
              AND (
                    (c.Loai = 'THUONGXUYEN' AND EXISTS (
                        SELECT 1
                        FROM dbo.LichDinhKy l
                        WHERE l.MaLich = c.MaLich
                          AND l.HoatDong = 1
                          AND c.NgayLich >= l.TuNgay
                          AND (l.DenNgay IS NULL OR c.NgayLich <= l.DenNgay)
                    ))
                 OR (c.Loai <> 'THUONGXUYEN' AND EXISTS (
                        SELECT 1
                        FROM dbo.HoSoDeXuat h
                        JOIN dbo.vTrangThaiHoSo v ON v.MaHoSo = h.MaHoSo
                        WHERE v.HanhDongCuoi = 'DUYET'
                          AND (h.MaCongViec = c.MaCongViec OR h.MaKeHoach = c.MaKeHoach)
                    ))
              )
        )
            THROW 51103, N'Cong viec chua duoc phe duyet hoac lich khong con hieu luc.', 1;

        DECLARE @Lan int;
        SELECT @Lan = (CASE WHEN MAX(LanBaoCao) IS NOT NULL THEN MAX(LanBaoCao) ELSE 0 END) + 1
        FROM dbo.BaoCaoCaNhan
        WHERE MaViecNho = @MaViecNho
          AND MaQuanNhan = @MaQuanNhan;

        INSERT INTO dbo.BaoCaoCaNhan
            (MaViecNho, MaQuanNhan, LanBaoCao, KetQua, LyDo, NoiDung, ThucTeLuc, MaNguoiNhap)
        VALUES
            (@MaViecNho, @MaQuanNhan, @Lan, @KetQua,
             CASE WHEN @KetQua = 'KHONG_HOAN_THANH' THEN LTRIM(RTRIM(@LyDo)) ELSE NULL END,
             @NoiDung, @ThucTeLuc, @MaTaiKhoan);

        SET @MaBaoCaoCaNhanOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (@MaTaiKhoan, 'NOP_BAO_CAO_CN', 'PHAN_CONG_CA_NHAN',
                CONVERT(nvarchar(200), @MaViecNho) + N':' + CONVERT(nvarchar(200), @MaQuanNhan),
                N'Lan ' + CONVERT(nvarchar(200), @Lan) + N' - ' + CONVERT(nvarchar(200), @KetQua));

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

/* Quyen chay procedure cho ung dung (gop ca 2 phan he); khong cap INSERT/UPDATE/DELETE tren bang. */
IF DATABASE_PRINCIPAL_ID(N'QLCT_ApplicationRole') IS NULL
    CREATE ROLE [QLCT_ApplicationRole] AUTHORIZATION dbo;
GO
GRANT EXECUTE ON OBJECT::dbo.spCayDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spThemDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spSuaDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spDaoTrangThaiDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spPhanCongDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spDanhSachPhanCongDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spSuaPhanCongDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spXoaPhanCongDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spLapKeHoachTrienKhai TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spNopBaoCaoTapThe TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spGhiNhanThamGiaThucTe TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spDanhSachBaoCaoTapThe TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spLichSuBaoCaoTapThe TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spDanhSachThamGiaThucTe TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spDiemDanhNhanhTheoDonVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spThemQuanNhan TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spDieuChuyenQuanNhan TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spLayQuanNhanTrongPhamVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spLayViecNhoTrongPhamVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spLayViecNhoCuaToi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spLayPhanCongCaNhanTrongPhamVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spLayLichBanTrongPhamVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spLayBaoCaoCaNhanTrongPhamVi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spHuyLichBan TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spHuyPhanCongCaNhan TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spNopBaoCaoCuaToi TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spChiaViecNho TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spPhanCongCaNhan TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spThemLichBan TO [QLCT_ApplicationRole];
GRANT EXECUTE ON OBJECT::dbo.spNopBaoCaoCaNhan TO [QLCT_ApplicationRole];
GO

/* ============================================================================
   PHAN 8. CON TRO TONG HOP VA KIEM TRA NGHIEP VU
   ============================================================================ */
GO

/* Con tro 1: Duyet tung Dai doi de tong hop quan so va khoi luong phan cong cong tac. */
DECLARE @MaDaiDoi int, @KyHieu nvarchar(30), @TenDaiDoi nvarchar(200);
DECLARE @QuanSo int, @ViecChuTri int, @ViecPhoiHop int, @DaHoanThanh int, @ChuaBaoCao int;

DECLARE @TongHopDaiDoi TABLE (
    MaDonVi int,
    KyHieu nvarchar(30),
    TenDonVi nvarchar(200),
    QuanSo int,
    ViecChuTri int,
    ViecPhoiHop int,
    DaHoanThanh int,
    ChuaBaoCao int
);

DECLARE cur_TongHopPhanCongDonVi CURSOR LOCAL FAST_FORWARD FOR
    SELECT MaDonVi, KyHieu, TenDonVi
    FROM dbo.DonVi
    WHERE CapDonVi = 'DAIDOI' AND HoatDong = 1
    ORDER BY MaDonVi;

OPEN cur_TongHopPhanCongDonVi;
FETCH NEXT FROM cur_TongHopPhanCongDonVi INTO @MaDaiDoi, @KyHieu, @TenDaiDoi;

WHILE @@FETCH_STATUS = 0
BEGIN
    SET @QuanSo = dbo.fnDemQuanSoDonVi(@MaDaiDoi, 1);

    SELECT
        @ViecChuTri = SUM(CASE WHEN v.VaiTro = 'CHUTRI' THEN 1 ELSE 0 END),
        @ViecPhoiHop = SUM(CASE WHEN v.VaiTro = 'PHOIHOP' THEN 1 ELSE 0 END),
        @DaHoanThanh = SUM(CASE WHEN v.TrangThaiBaoCao = 'HOAN_THANH' THEN 1 ELSE 0 END),
        @ChuaBaoCao = SUM(CASE WHEN v.TrangThaiBaoCao = 'CHUA_BAO_CAO' THEN 1 ELSE 0 END)
    FROM dbo.vTienDoPhanCongDonVi v
    JOIN dbo.fnDonViCon(@MaDaiDoi, 1) dv ON dv.MaDonVi = v.MaDonVi;

    INSERT INTO @TongHopDaiDoi (MaDonVi, KyHieu, TenDonVi, QuanSo, ViecChuTri, ViecPhoiHop, DaHoanThanh, ChuaBaoCao)
    VALUES (
        @MaDaiDoi, @KyHieu, @TenDaiDoi,
        (CASE WHEN @QuanSo IS NOT NULL THEN @QuanSo ELSE 0 END),
        (CASE WHEN @ViecChuTri IS NOT NULL THEN @ViecChuTri ELSE 0 END),
        (CASE WHEN @ViecPhoiHop IS NOT NULL THEN @ViecPhoiHop ELSE 0 END),
        (CASE WHEN @DaHoanThanh IS NOT NULL THEN @DaHoanThanh ELSE 0 END),
        (CASE WHEN @ChuaBaoCao IS NOT NULL THEN @ChuaBaoCao ELSE 0 END)
    );

    FETCH NEXT FROM cur_TongHopPhanCongDonVi INTO @MaDaiDoi, @KyHieu, @TenDaiDoi;
END;

CLOSE cur_TongHopPhanCongDonVi;
DEALLOCATE cur_TongHopPhanCongDonVi;

SELECT MaDonVi, KyHieu, TenDonVi, QuanSo, ViecChuTri, ViecPhoiHop, DaHoanThanh, ChuaBaoCao
FROM @TongHopDaiDoi
ORDER BY MaDonVi;
GO

/* Con tro 2: Ra soat cac phan cong don vi da qua han nhung chua bao cao HOAN_THANH. */
DECLARE @SoCV nvarchar(30), @TenCV nvarchar(250), @TenDV nvarchar(200);
DECLARE @VaiTro varchar(10), @HanKetThuc datetime, @TrangThaiBC varchar(20);

DECLARE @DanhSachDonDoc TABLE (
    SoCongViec nvarchar(30),
    TenCongViec nvarchar(250),
    TenDonVi nvarchar(200),
    VaiTro varchar(10),
    HanKetThuc datetime,
    TrangThaiBC varchar(20),
    SoNgayTre int
);

DECLARE cur_KiemTraTienDoBaoCaoTapThe CURSOR LOCAL FAST_FORWARD FOR
    SELECT
        SoCongViec, TenCongViec, TenDonViNhan,
        VaiTro, KetThucCongViec, TrangThaiBaoCao
    FROM dbo.vTienDoPhanCongDonVi
    WHERE KetThucCongViec < GETDATE()
      AND TrangThaiBaoCao <> 'HOAN_THANH'
    ORDER BY KetThucCongViec ASC;

OPEN cur_KiemTraTienDoBaoCaoTapThe;
FETCH NEXT FROM cur_KiemTraTienDoBaoCaoTapThe
    INTO @SoCV, @TenCV, @TenDV, @VaiTro, @HanKetThuc, @TrangThaiBC;

WHILE @@FETCH_STATUS = 0
BEGIN
    INSERT INTO @DanhSachDonDoc (SoCongViec, TenCongViec, TenDonVi, VaiTro, HanKetThuc, TrangThaiBC, SoNgayTre)
    VALUES (
        @SoCV, @TenCV, @TenDV, @VaiTro, @HanKetThuc, @TrangThaiBC,
        DATEDIFF(DAY, @HanKetThuc, GETDATE())
    );

    FETCH NEXT FROM cur_KiemTraTienDoBaoCaoTapThe
        INTO @SoCV, @TenCV, @TenDV, @VaiTro, @HanKetThuc, @TrangThaiBC;
END;

CLOSE cur_KiemTraTienDoBaoCaoTapThe;
DEALLOCATE cur_KiemTraTienDoBaoCaoTapThe;

SELECT SoCongViec, TenCongViec, TenDonVi, VaiTro, HanKetThuc, TrangThaiBC, SoNgayTre
FROM @DanhSachDonDoc
ORDER BY HanKetThuc ASC;
GO

/* Kiem tra thong ke khoi luong cong tac toan cay don vi qua ham doc bang. */
SELECT
    MaDonVi, KyHieu, TenDonVi, CapDonVi, QuanSo,
    TongViecDuocGiao, ViecChuTri, ViecPhoiHop, DaBaoCaoHoanThanh, ChuaBaoCao
FROM dbo.fnThongKeCongTacDonVi(NULL)
ORDER BY CapDonVi, KyHieu;
GO

/* ============================================================================
   PHAN 9. MO RONG NGHIEP VU HO SO DUYET & QUAN TRI TAI KHOAN, PHAN QUYEN,
           NHAT KY THAO TAC, LICH SU SAO LUU (GOP KHONG XUNG DOT)
   ============================================================================ */

/* 9.1. Bo sung 2 ma chuc nang quan tri tai khoan & phan quyen */
IF NOT EXISTS (SELECT 1 FROM dbo.ChucNang WHERE MaChucNang = 'QUAN_TRI_TAI_KHOAN')
    INSERT INTO dbo.ChucNang (MaChucNang, TenChucNang)
    VALUES ('QUAN_TRI_TAI_KHOAN', N'Tao, khoa/mo khoa va dat lai mat khau tai khoan');

IF NOT EXISTS (SELECT 1 FROM dbo.ChucNang WHERE MaChucNang = 'QUAN_TRI_PHAN_QUYEN')
    INSERT INTO dbo.ChucNang (MaChucNang, TenChucNang)
    VALUES ('QUAN_TRI_PHAN_QUYEN', N'Cap va thu hoi quyen chuc nang theo pham vi don vi');
GO

/* 9.2. Cac thu tuc tra cuu & dieu phoi Ho so de xuat phe duyet */
CREATE PROCEDURE dbo.spLayMaTaiKhoanHoSo
    @TenDangNhap nvarchar(100)
AS
BEGIN
    SET NOCOUNT ON;

    SELECT t.MaTaiKhoan
    FROM dbo.TaiKhoan t
    JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = t.MaQuanNhan
    WHERE t.TenDangNhap = @TenDangNhap
      AND t.Khoa = 0
      AND qn.HoatDong = 1;
END;
GO

CREATE PROCEDURE dbo.spLayDanhSachHoSoDeXuat
    @TrangThai          varchar(10)   = 'ALL', -- 'ALL' | 'MOI' | 'DUYET' | 'TUCHOI'
    @TenDangNhapHienTai nvarchar(100) = NULL,
    @Trang              int           = 1,
    @KichThuoc          int           = 20
AS
BEGIN
    SET NOCOUNT ON;

    IF @Trang IS NULL OR @Trang < 1 SET @Trang = 1;
    IF @KichThuoc IS NULL OR @KichThuoc < 1 SET @KichThuoc = 20;
    IF @TrangThai IS NULL OR @TrangThai = '' SET @TrangThai = 'ALL';

    DECLARE @TuDong int = (@Trang - 1) * @KichThuoc + 1;
    DECLARE @DenDong int = @Trang * @KichThuoc;

    WITH TrangThaiHoSo AS (
        SELECT
            h.MaHoSo,
            h.MaKeHoach,
            h.MaCongViec,
            h.TrinhLuc,
            CASE WHEN cuoi.HanhDong IS NOT NULL THEN cuoi.HanhDong ELSE 'MOI' END AS HanhDongCuoi,
            CASE
                WHEN cuoi.HanhDong IN ('DUYET', 'TUCHOI') THEN cuoi.HanhDong
                ELSE 'MOI'
            END AS TrangThaiChuan,
            CASE
                WHEN cuoi.HanhDong IN ('DUYET', 'TUCHOI') THEN NULL
                WHEN chuyen.MaDonViNhan IS NOT NULL THEN chuyen.MaDonViNhan
                ELSE h.MaDonViNhanDau
            END AS MaDonViDangCho,
            cuoi.MaDonViXuLy,
            CASE
                WHEN cuoi.HanhDong NOT IN ('DUYET', 'TUCHOI') OR cuoi.HanhDong IS NULL THEN
                    CASE WHEN chuyen.MaDonViNhan IS NOT NULL THEN chuyen.MaDonViNhan ELSE h.MaDonViNhanDau END
                WHEN cuoi.MaDonViXuLy IS NOT NULL THEN cuoi.MaDonViXuLy
                ELSE h.MaDonViNhanDau
            END AS MaDonViHienThi,
            cuoi.TenDangNhap AS TenDangNhapXuLyCuoi,
            cuoi.YKien AS YKienXuLy
        FROM dbo.HoSoDeXuat h
        LEFT JOIN (
            SELECT
                l.MaHoSo,
                l.HanhDong,
                l.MaDonViXuLy,
                l.YKien,
                tk.TenDangNhap,
                ROW_NUMBER() OVER (PARTITION BY l.MaHoSo ORDER BY l.SoBuoc DESC) AS rn
            FROM dbo.LichSuDuyet l
            JOIN dbo.TaiKhoan tk ON tk.MaTaiKhoan = l.MaNguoiXuLy
        ) cuoi ON cuoi.MaHoSo = h.MaHoSo AND cuoi.rn = 1
        LEFT JOIN (
            SELECT
                l.MaHoSo,
                l.MaDonViNhan,
                ROW_NUMBER() OVER (PARTITION BY l.MaHoSo ORDER BY l.SoBuoc DESC) AS rn
            FROM dbo.LichSuDuyet l
            WHERE l.HanhDong = 'CHUYEN'
        ) chuyen ON chuyen.MaHoSo = h.MaHoSo AND chuyen.rn = 1
    ),
    DanhSachLoc AS (
        SELECT
            t.MaHoSo,
            t.MaKeHoach,
            t.MaCongViec,
            CASE WHEN t.MaKeHoach IS NOT NULL THEN N'Kế hoạch' ELSE N'CV đột xuất' END AS LoaiHoSo,
            CASE WHEN kh.TenKeHoach IS NOT NULL THEN kh.TenKeHoach ELSE cv.TenCongViec END AS TenDoiTuong,
            CASE
                WHEN kh.NoiDung IS NOT NULL THEN kh.NoiDung
                WHEN cv.NoiDung IS NOT NULL THEN cv.NoiDung
                ELSE N''
            END AS YKienDeXuat,
            CASE WHEN dvNguon.KyHieu IS NOT NULL THEN dvNguon.KyHieu ELSE N'' END AS DonViDeXuat,
            CASE
                WHEN qnTiepNhan.HoTen + N' (' + cvu.TenChucVu + N')' IS NOT NULL THEN qnTiepNhan.HoTen + N' (' + cvu.TenChucVu + N')'
                WHEN tkTiepNhan.TenDangNhap IS NOT NULL THEN tkTiepNhan.TenDangNhap
                WHEN dvNhan.TenDonVi IS NOT NULL THEN dvNhan.TenDonVi
                ELSE N''
            END AS NguoiTiepNhan,
            t.TrinhLuc,
            CONVERT(varchar(10), t.TrinhLuc, 103) + ' ' + CONVERT(varchar(5), t.TrinhLuc, 108) AS ThoiDiemDeXuatHienThi,
            t.HanhDongCuoi,
            t.TrangThaiChuan,
            t.MaDonViDangCho,
            t.MaDonViXuLy,
            CASE WHEN t.TenDangNhapXuLyCuoi IS NOT NULL THEN t.TenDangNhapXuLyCuoi ELSE N'' END AS TenDangNhapXuLyCuoi,
            CASE
                WHEN t.TenDangNhapXuLyCuoi IS NULL OR t.TenDangNhapXuLyCuoi = N''
                  OR @TenDangNhapHienTai IS NULL
                  OR UPPER(t.TenDangNhapXuLyCuoi) = UPPER(@TenDangNhapHienTai)
                THEN CASE WHEN t.YKienXuLy IS NOT NULL THEN t.YKienXuLy ELSE N'' END
                ELSE N''
            END AS YKienXuLy,
            COUNT(*) OVER() AS TongBanGhi,
            ROW_NUMBER() OVER (ORDER BY t.TrinhLuc DESC, t.MaHoSo DESC) AS RowNum
        FROM TrangThaiHoSo t
        LEFT JOIN dbo.KeHoach kh ON kh.MaKeHoach = t.MaKeHoach
        LEFT JOIN dbo.CongViec cv ON cv.MaCongViec = t.MaCongViec
        LEFT JOIN dbo.DonVi dvNguon ON dvNguon.MaDonVi = CASE WHEN kh.MaDonViLap IS NOT NULL THEN kh.MaDonViLap ELSE cv.MaDonViQuanLy END
        LEFT JOIN dbo.DonVi dvNhan ON dvNhan.MaDonVi = t.MaDonViHienThi
        LEFT JOIN (
            SELECT
                cq.MaDonViPhamVi,
                tk.MaTaiKhoan,
                ROW_NUMBER() OVER (PARTITION BY cq.MaDonViPhamVi ORDER BY tk.MaTaiKhoan) AS rn
            FROM dbo.TaiKhoan tk
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = tk.MaQuanNhan AND q.HoatDong = 1
            JOIN dbo.CapQuyen cq ON cq.MaTaiKhoan = tk.MaTaiKhoan AND cq.MaChucNang = 'XU_LY_HO_SO'
            WHERE tk.Khoa = 0
        ) taiKhoanNhan ON taiKhoanNhan.MaDonViPhamVi = t.MaDonViHienThi AND taiKhoanNhan.rn = 1
        LEFT JOIN dbo.TaiKhoan tkTiepNhan ON tkTiepNhan.MaTaiKhoan = taiKhoanNhan.MaTaiKhoan
        LEFT JOIN dbo.QuanNhan qnTiepNhan ON qnTiepNhan.MaQuanNhan = tkTiepNhan.MaQuanNhan
        LEFT JOIN dbo.ChucVu cvu ON cvu.MaChucVu = qnTiepNhan.MaChucVu
        WHERE UPPER(dvNguon.KyHieu) <> N'D1'
          AND (@TrangThai = 'ALL' OR t.TrangThaiChuan = @TrangThai)
    )
    SELECT
        MaHoSo,
        MaKeHoach,
        MaCongViec,
        LoaiHoSo,
        TenDoiTuong,
        YKienDeXuat,
        DonViDeXuat,
        NguoiTiepNhan,
        TrinhLuc,
        ThoiDiemDeXuatHienThi,
        HanhDongCuoi,
        TrangThaiChuan,
        MaDonViDangCho,
        MaDonViXuLy,
        TenDangNhapXuLyCuoi,
        YKienXuLy,
        TongBanGhi
    FROM DanhSachLoc
    WHERE RowNum BETWEEN @TuDong AND @DenDong
    ORDER BY RowNum ASC;
END;
GO

CREATE PROCEDURE dbo.spLayLichSuDuyetChiTiet
    @MaHoSo bigint
AS
BEGIN
    SET NOCOUNT ON;

    SELECT
        l.SoBuoc,
        dvNguon.KyHieu AS DonViDeXuat,
        CASE WHEN kh.NoiDung IS NOT NULL THEN kh.NoiDung WHEN cv.NoiDung IS NOT NULL THEN cv.NoiDung ELSE N'' END AS YKienDeXuat,
        CASE WHEN qn.HoTen + N' (' + cvu.TenChucVu + N')' IS NOT NULL THEN qn.HoTen + N' (' + cvu.TenChucVu + N')' WHEN tk.TenDangNhap IS NOT NULL THEN tk.TenDangNhap ELSE N'' END AS NguoiXuLy,
        l.HanhDong,
        l.ThoiDiem,
        CASE WHEN l.YKien IS NOT NULL THEN l.YKien ELSE N'' END AS YKienXuLy,
        dvNguon.CapDonVi AS CapDonViNguon,
        dvXuLy.CapDonVi AS CapDonViXuLy,
        dvNhan.CapDonVi AS CapDonViNhan,
        dvXuLy.KyHieu AS KyHieuDonViXuLy,
        dvNhan.KyHieu AS KyHieuDonViNhan
    FROM dbo.LichSuDuyet l
    JOIN dbo.HoSoDeXuat h ON h.MaHoSo = l.MaHoSo
    JOIN dbo.TaiKhoan tk ON tk.MaTaiKhoan = l.MaNguoiXuLy
    LEFT JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = tk.MaQuanNhan
    LEFT JOIN dbo.ChucVu cvu ON cvu.MaChucVu = qn.MaChucVu
    LEFT JOIN dbo.KeHoach kh ON kh.MaKeHoach = h.MaKeHoach
    LEFT JOIN dbo.CongViec cv ON cv.MaCongViec = h.MaCongViec
    LEFT JOIN dbo.DonVi dvNguon ON dvNguon.MaDonVi = CASE WHEN kh.MaDonViLap IS NOT NULL THEN kh.MaDonViLap ELSE cv.MaDonViQuanLy END
    LEFT JOIN dbo.DonVi dvXuLy ON dvXuLy.MaDonVi = l.MaDonViXuLy
    LEFT JOIN dbo.DonVi dvNhan ON dvNhan.MaDonVi = l.MaDonViNhan
    WHERE l.MaHoSo = @MaHoSo
    ORDER BY l.SoBuoc;
END;
GO

CREATE PROCEDURE dbo.spLayToanBoLichSuKetQua
AS
BEGIN
    SET NOCOUNT ON;

    SELECT
        l.MaHoSo, l.SoBuoc,
        dvNguon.KyHieu AS DonViDeXuat,
        CASE WHEN kh.NoiDung IS NOT NULL THEN kh.NoiDung WHEN cv.NoiDung IS NOT NULL THEN cv.NoiDung ELSE N'' END AS YKienDeXuat,
        CASE WHEN qn.HoTen + N' (' + cvu.TenChucVu + N')' IS NOT NULL THEN qn.HoTen + N' (' + cvu.TenChucVu + N')' WHEN tk.TenDangNhap IS NOT NULL THEN tk.TenDangNhap ELSE N'' END AS NguoiXuLy,
        l.HanhDong, l.ThoiDiem, CASE WHEN l.YKien IS NOT NULL THEN l.YKien ELSE N'' END AS YKienXuLy,
        dvNguon.CapDonVi AS CapDonViNguon,
        dvXuLy.CapDonVi AS CapDonViXuLy,
        dvNhan.CapDonVi AS CapDonViNhan,
        dvXuLy.KyHieu AS KyHieuDonViXuLy,
        dvNhan.KyHieu AS KyHieuDonViNhan
    FROM dbo.LichSuDuyet l
    JOIN dbo.HoSoDeXuat h ON h.MaHoSo = l.MaHoSo
    JOIN dbo.TaiKhoan tk ON tk.MaTaiKhoan = l.MaNguoiXuLy
    LEFT JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = tk.MaQuanNhan
    LEFT JOIN dbo.ChucVu cvu ON cvu.MaChucVu = qn.MaChucVu
    LEFT JOIN dbo.KeHoach kh ON kh.MaKeHoach = h.MaKeHoach
    LEFT JOIN dbo.CongViec cv ON cv.MaCongViec = h.MaCongViec
    LEFT JOIN dbo.DonVi dvNguon ON dvNguon.MaDonVi = CASE WHEN kh.MaDonViLap IS NOT NULL THEN kh.MaDonViLap ELSE cv.MaDonViQuanLy END
    LEFT JOIN dbo.DonVi dvXuLy ON dvXuLy.MaDonVi = l.MaDonViXuLy
    LEFT JOIN dbo.DonVi dvNhan ON dvNhan.MaDonVi = l.MaDonViNhan
    WHERE l.HanhDong IN ('DUYET', 'TUCHOI')
    ORDER BY l.ThoiDiem DESC, l.MaHoSo DESC, l.SoBuoc DESC;
END;
GO

CREATE PROCEDURE dbo.spLayLichSuDuyetTheoMa
    @MaHoSoIds nvarchar(4000)
AS
BEGIN
    SET NOCOUNT ON;

    SELECT
        l.MaHoSo, l.SoBuoc,
        dvNguon.KyHieu AS DonViDeXuat,
        CASE WHEN kh.NoiDung IS NOT NULL THEN kh.NoiDung WHEN cv.NoiDung IS NOT NULL THEN cv.NoiDung ELSE N'' END AS YKienDeXuat,
        CASE WHEN qn.HoTen + N' (' + cvu.TenChucVu + N')' IS NOT NULL THEN qn.HoTen + N' (' + cvu.TenChucVu + N')' WHEN tk.TenDangNhap IS NOT NULL THEN tk.TenDangNhap ELSE N'' END AS NguoiXuLy,
        l.HanhDong, l.ThoiDiem, CASE WHEN l.YKien IS NOT NULL THEN l.YKien ELSE N'' END AS YKienXuLy,
        dvNguon.CapDonVi AS CapDonViNguon,
        dvXuLy.CapDonVi AS CapDonViXuLy,
        dvNhan.CapDonVi AS CapDonViNhan,
        dvXuLy.KyHieu AS KyHieuDonViXuLy,
        dvNhan.KyHieu AS KyHieuDonViNhan
    FROM dbo.LichSuDuyet l
    JOIN dbo.HoSoDeXuat h ON h.MaHoSo = l.MaHoSo
    JOIN dbo.TaiKhoan tk ON tk.MaTaiKhoan = l.MaNguoiXuLy
    LEFT JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = tk.MaQuanNhan
    LEFT JOIN dbo.ChucVu cvu ON cvu.MaChucVu = qn.MaChucVu
    LEFT JOIN dbo.KeHoach kh ON kh.MaKeHoach = h.MaKeHoach
    LEFT JOIN dbo.CongViec cv ON cv.MaCongViec = h.MaCongViec
    LEFT JOIN dbo.DonVi dvNguon ON dvNguon.MaDonVi = CASE WHEN kh.MaDonViLap IS NOT NULL THEN kh.MaDonViLap ELSE cv.MaDonViQuanLy END
    LEFT JOIN dbo.DonVi dvXuLy ON dvXuLy.MaDonVi = l.MaDonViXuLy
    LEFT JOIN dbo.DonVi dvNhan ON dvNhan.MaDonVi = l.MaDonViNhan
    WHERE CHARINDEX(',' + CONVERT(varchar(20), l.MaHoSo) + ',', ',' + @MaHoSoIds + ',') > 0
      AND l.HanhDong IN ('DUYET', 'TUCHOI')
    ORDER BY l.ThoiDiem DESC, l.MaHoSo DESC, l.SoBuoc DESC;
END;
GO

CREATE PROCEDURE dbo.spLayDonViHoSo
AS
BEGIN
    SET NOCOUNT ON;

    SELECT MaDonVi, KyHieu, TenDonVi, MaDonViCha, CapDonVi
    FROM dbo.DonVi
    WHERE HoatDong = 1
    ORDER BY TenDonVi;
END;
GO

CREATE PROCEDURE dbo.spTimKeHoachTrinhHoSo
    @SoKeHoach nvarchar(30) = NULL,
    @MaKeHoach int = NULL
AS
BEGIN
    SET NOCOUNT ON;

    SELECT MaKeHoach, SoKeHoach, TenKeHoach, MaDonViLap
    FROM dbo.KeHoach
    WHERE (@SoKeHoach IS NOT NULL AND SoKeHoach = @SoKeHoach)
       OR (@MaKeHoach IS NOT NULL AND MaKeHoach = @MaKeHoach);
END;
GO

CREATE PROCEDURE dbo.spTimCongViecTrinhHoSo
    @SoCongViec nvarchar(30) = NULL,
    @MaCongViec int = NULL
AS
BEGIN
    SET NOCOUNT ON;

    SELECT MaCongViec, SoCongViec, TenCongViec, MaDonViQuanLy
    FROM dbo.CongViec
    WHERE (@SoCongViec IS NOT NULL AND SoCongViec = @SoCongViec)
       OR (@MaCongViec IS NOT NULL AND MaCongViec = @MaCongViec);
END;
GO

/* 9.3. Cac thu tuc Quan tri tai khoan, phan quyen, nhat ky thao tac va sao luu */
CREATE PROCEDURE dbo.spTaoTaiKhoan
    @MaQuanNhan        int,
    @TenDangNhap       nvarchar(100),
    @MatKhauBam        nvarchar(255),
    @MaTaiKhoanThucHien int,
    @MaTaiKhoanOut     int = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoanThucHien AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51180, N'Tai khoan thuc hien khong hop le hoac da bi khoa.', 1;

        IF @TenDangNhap IS NULL OR LEN(LTRIM(RTRIM(@TenDangNhap))) = 0
           OR @MatKhauBam IS NULL OR LEN(LTRIM(RTRIM(@MatKhauBam))) = 0
            THROW 51181, N'Ten dang nhap va mat khau bam khong duoc de trong.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.QuanNhan
            WHERE MaQuanNhan = @MaQuanNhan AND HoatDong = 1
        )
            THROW 51182, N'Quan nhan khong ton tai hoac da ngung hoat dong.', 1;

        DECLARE @DonViQuanNhan int;
        SELECT @DonViQuanNhan = MaDonVi
        FROM dbo.QuaTrinhDonVi
        WHERE MaQuanNhan = @MaQuanNhan AND DenLuc IS NULL;

        IF @DonViQuanNhan IS NULL
            THROW 51183, N'Quan nhan chua co don vi cong tac hien tai.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @DonViQuanNhan
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoanThucHien
          AND cq.MaChucNang = 'QUAN_TRI_TAI_KHOAN'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51184, N'Khong co quyen quan tri tai khoan trong pham vi don vi nay.', 1;

        IF EXISTS (SELECT 1 FROM dbo.TaiKhoan WHERE MaQuanNhan = @MaQuanNhan)
            THROW 51185, N'Quan nhan nay da co tai khoan.', 1;

        IF EXISTS (SELECT 1 FROM dbo.TaiKhoan WHERE TenDangNhap = LTRIM(RTRIM(@TenDangNhap)))
            THROW 51186, N'Ten dang nhap da ton tai.', 1;

        INSERT INTO dbo.TaiKhoan (MaQuanNhan, TenDangNhap, MatKhauBam, Khoa)
        VALUES (@MaQuanNhan, LTRIM(RTRIM(@TenDangNhap)), @MatKhauBam, 0);

        SET @MaTaiKhoanOut = CONVERT(int, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoanThucHien,
            'TAO_TAI_KHOAN',
            'TAI_KHOAN',
            CONVERT(nvarchar(100), @MaTaiKhoanOut),
            N'QN=' + CONVERT(nvarchar(20), @MaQuanNhan) + N' | User=' + LTRIM(RTRIM(@TenDangNhap))
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

CREATE PROCEDURE dbo.spCapNhatTrangThaiTaiKhoan
    @MaTaiKhoanDich     int,
    @Khoa               bit,
    @MaTaiKhoanThucHien int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoanThucHien AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51180, N'Tai khoan thuc hien khong hop le hoac da bi khoa.', 1;

        IF @Khoa IS NULL
            THROW 51187, N'Phai chi ro trang thai khoa (0 hoac 1).', 1;

        IF @MaTaiKhoanDich = @MaTaiKhoanThucHien AND @Khoa = 1
            THROW 51188, N'Khong duoc tu khoa tai khoan cua chinh minh.', 1;

        DECLARE @MaQuanNhanDich int;
        SELECT @MaQuanNhanDich = MaQuanNhan
        FROM dbo.TaiKhoan
        WHERE MaTaiKhoan = @MaTaiKhoanDich;

        IF @MaQuanNhanDich IS NULL
            THROW 51189, N'Tai khoan dich khong ton tai.', 1;

        DECLARE @DonViDich int;
        SELECT @DonViDich = MaDonVi
        FROM dbo.QuaTrinhDonVi
        WHERE MaQuanNhan = @MaQuanNhanDich AND DenLuc IS NULL;

        DECLARE @CoQuyen bit = 0;
        IF @DonViDich IS NOT NULL
        BEGIN
            ;WITH ToTien AS (
                SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @DonViDich
                UNION ALL
                SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
                FROM ToTien t
                JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
                WHERE t.DoSau < 16
            )
            SELECT @CoQuyen = 1
            FROM ToTien tt
            JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
            WHERE cq.MaTaiKhoan = @MaTaiKhoanThucHien
              AND cq.MaChucNang = 'QUAN_TRI_TAI_KHOAN'
              AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);
        END
        ELSE IF EXISTS (
            SELECT 1 FROM dbo.CapQuyen
            WHERE MaTaiKhoan = @MaTaiKhoanThucHien AND MaChucNang = 'QUAN_TRI_TAI_KHOAN'
        )
            SET @CoQuyen = 1;

        IF @CoQuyen = 0
            THROW 51184, N'Khong co quyen khoa/mo khoa tai khoan trong pham vi don vi nay.', 1;

        UPDATE dbo.TaiKhoan
        SET Khoa = @Khoa
        WHERE MaTaiKhoan = @MaTaiKhoanDich;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoanThucHien,
            CASE WHEN @Khoa = 1 THEN 'KHOA_TAI_KHOAN' ELSE 'MO_KHOA_TAI_KHOAN' END,
            'TAI_KHOAN',
            CONVERT(nvarchar(100), @MaTaiKhoanDich),
            N'Khoa=' + CONVERT(nvarchar(10), @Khoa)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

CREATE PROCEDURE dbo.spDoiMatKhauTaiKhoan
    @MaTaiKhoanDich     int,
    @MatKhauBamMoi      nvarchar(255),
    @MaTaiKhoanThucHien int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoanThucHien AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51180, N'Tai khoan thuc hien khong hop le hoac da bi khoa.', 1;

        IF @MatKhauBamMoi IS NULL OR LEN(LTRIM(RTRIM(@MatKhauBamMoi))) = 0
            THROW 51181, N'Mat khau bam moi khong duoc de trong.', 1;

        DECLARE @MaQuanNhanDich int;
        SELECT @MaQuanNhanDich = MaQuanNhan
        FROM dbo.TaiKhoan
        WHERE MaTaiKhoan = @MaTaiKhoanDich;

        IF @MaQuanNhanDich IS NULL
            THROW 51189, N'Tai khoan dich khong ton tai.', 1;

        IF @MaTaiKhoanDich <> @MaTaiKhoanThucHien
        BEGIN
            DECLARE @DonViDich int;
            SELECT @DonViDich = MaDonVi
            FROM dbo.QuaTrinhDonVi
            WHERE MaQuanNhan = @MaQuanNhanDich AND DenLuc IS NULL;

            DECLARE @CoQuyen bit = 0;
            IF @DonViDich IS NOT NULL
            BEGIN
                ;WITH ToTien AS (
                    SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @DonViDich
                    UNION ALL
                    SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
                    FROM ToTien t
                    JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
                    WHERE t.DoSau < 16
                )
                SELECT @CoQuyen = 1
                FROM ToTien tt
                JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
                WHERE cq.MaTaiKhoan = @MaTaiKhoanThucHien
                  AND cq.MaChucNang = 'QUAN_TRI_TAI_KHOAN'
                  AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);
            END
            ELSE IF EXISTS (
                SELECT 1 FROM dbo.CapQuyen
                WHERE MaTaiKhoan = @MaTaiKhoanThucHien AND MaChucNang = 'QUAN_TRI_TAI_KHOAN'
            )
                SET @CoQuyen = 1;

            IF @CoQuyen = 0
                THROW 51184, N'Khong co quyen dat lai mat khau cho tai khoan nay.', 1;
        END;

        UPDATE dbo.TaiKhoan
        SET MatKhauBam = @MatKhauBamMoi
        WHERE MaTaiKhoan = @MaTaiKhoanDich;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoanThucHien,
            CASE WHEN @MaTaiKhoanDich = @MaTaiKhoanThucHien THEN 'DOI_MAT_KHAU' ELSE 'DAT_LAI_MAT_KHAU' END,
            'TAI_KHOAN',
            CONVERT(nvarchar(100), @MaTaiKhoanDich),
            NULL
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

CREATE PROCEDURE dbo.spCapQuyen
    @MaTaiKhoanDich     int,
    @MaChucNang         varchar(30),
    @MaDonViPhamVi      int,
    @BaoGomCapDuoi      bit = 0,
    @MaTaiKhoanThucHien int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoanThucHien AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51180, N'Tai khoan thuc hien khong hop le hoac da bi khoa.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoanDich AND q.HoatDong = 1
        )
            THROW 51189, N'Tai khoan duoc cap quyen khong ton tai hoac quan nhan da ngung hoat dong.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.ChucNang WHERE MaChucNang = @MaChucNang)
            THROW 51190, N'Ma chuc nang khong ton tai.', 1;

        IF NOT EXISTS (SELECT 1 FROM dbo.DonVi WHERE MaDonVi = @MaDonViPhamVi AND HoatDong = 1)
            THROW 51191, N'Don vi pham vi khong ton tai hoac da ngung hoat dong.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonViPhamVi
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoanThucHien
          AND cq.MaChucNang = 'QUAN_TRI_PHAN_QUYEN'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51192, N'Khong co quyen phan quyen trong pham vi don vi nay.', 1;

        IF EXISTS (
            SELECT 1
            FROM dbo.CapQuyen
            WHERE MaTaiKhoan = @MaTaiKhoanDich
              AND MaChucNang = @MaChucNang
              AND MaDonViPhamVi = @MaDonViPhamVi
        )
            UPDATE dbo.CapQuyen
            SET BaoGomCapDuoi = CASE WHEN @BaoGomCapDuoi IS NOT NULL THEN @BaoGomCapDuoi ELSE 0 END
            WHERE MaTaiKhoan = @MaTaiKhoanDich
              AND MaChucNang = @MaChucNang
              AND MaDonViPhamVi = @MaDonViPhamVi;
        ELSE
            INSERT INTO dbo.CapQuyen (MaTaiKhoan, MaChucNang, MaDonViPhamVi, BaoGomCapDuoi)
            VALUES (@MaTaiKhoanDich, @MaChucNang, @MaDonViPhamVi, CASE WHEN @BaoGomCapDuoi IS NOT NULL THEN @BaoGomCapDuoi ELSE 0 END);

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoanThucHien,
            'CAP_QUYEN',
            'CAP_QUYEN',
            CONVERT(nvarchar(20), @MaTaiKhoanDich) + N':' + @MaChucNang + N':' + CASE WHEN @MaDonViPhamVi IS NOT NULL THEN CONVERT(nvarchar(20), @MaDonViPhamVi) ELSE N'' END,
            N'BaoGomCapDuoi=' + CONVERT(nvarchar(10), CASE WHEN @BaoGomCapDuoi IS NOT NULL THEN @BaoGomCapDuoi ELSE 0 END)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

CREATE PROCEDURE dbo.spThuHoiQuyen
    @MaTaiKhoanDich     int,
    @MaChucNang         varchar(30),
    @MaDonViPhamVi      int,
    @MaTaiKhoanThucHien int
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.TaiKhoan t
            JOIN dbo.QuanNhan q ON q.MaQuanNhan = t.MaQuanNhan
            WHERE t.MaTaiKhoan = @MaTaiKhoanThucHien AND t.Khoa = 0 AND q.HoatDong = 1
        )
            THROW 51180, N'Tai khoan thuc hien khong hop le hoac da bi khoa.', 1;

        DECLARE @CoQuyen bit = 0;
        ;WITH ToTien AS (
            SELECT MaDonVi, MaDonViCha, 0 AS DoSau FROM dbo.DonVi WHERE MaDonVi = @MaDonViPhamVi
            UNION ALL
            SELECT d.MaDonVi, d.MaDonViCha, t.DoSau + 1
            FROM ToTien t
            JOIN dbo.DonVi d ON d.MaDonVi = t.MaDonViCha
            WHERE t.DoSau < 16
        )
        SELECT @CoQuyen = 1
        FROM ToTien tt
        JOIN dbo.CapQuyen cq ON cq.MaDonViPhamVi = tt.MaDonVi
        WHERE cq.MaTaiKhoan = @MaTaiKhoanThucHien
          AND cq.MaChucNang = 'QUAN_TRI_PHAN_QUYEN'
          AND (tt.DoSau = 0 OR cq.BaoGomCapDuoi = 1);

        IF @CoQuyen = 0
            THROW 51192, N'Khong co quyen thu hoi phan quyen trong pham vi don vi nay.', 1;

        IF NOT EXISTS (
            SELECT 1
            FROM dbo.CapQuyen
            WHERE MaTaiKhoan = @MaTaiKhoanDich
              AND MaChucNang = @MaChucNang
              AND MaDonViPhamVi = @MaDonViPhamVi
        )
            THROW 51193, N'Ban ghi cap quyen khong ton tai.', 1;

        IF @MaTaiKhoanDich = @MaTaiKhoanThucHien
           AND @MaChucNang = 'QUAN_TRI_PHAN_QUYEN'
           AND (
               SELECT COUNT(*)
               FROM dbo.CapQuyen
               WHERE MaTaiKhoan = @MaTaiKhoanThucHien
                 AND MaChucNang = 'QUAN_TRI_PHAN_QUYEN'
           ) <= 1
            THROW 51194, N'Khong duoc tu thu hoi quyen QUAN_TRI_PHAN_QUYEN cuoi cung cua chinh minh.', 1;

        DELETE FROM dbo.CapQuyen
        WHERE MaTaiKhoan = @MaTaiKhoanDich
          AND MaChucNang = @MaChucNang
          AND MaDonViPhamVi = @MaDonViPhamVi;

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoanThucHien,
            'THU_HOI_QUYEN',
            'CAP_QUYEN',
            CONVERT(nvarchar(20), @MaTaiKhoanDich) + N':' + @MaChucNang + N':' + CASE WHEN @MaDonViPhamVi IS NOT NULL THEN CONVERT(nvarchar(20), @MaDonViPhamVi) ELSE N'' END,
            NULL
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

CREATE PROCEDURE dbo.spTraCuuTaiKhoan
    @TuKhoa      nvarchar(150) = NULL,
    @Trang       int = 1,
    @KichThuoc   int = 20
AS
BEGIN
    SET NOCOUNT ON;
    IF @Trang IS NULL OR @Trang < 1 SET @Trang = 1;
    IF @KichThuoc IS NULL OR @KichThuoc < 1 SET @KichThuoc = 20;

    DECLARE @TuDong int = (@Trang - 1) * @KichThuoc + 1;
    DECLARE @DenDong int = @Trang * @KichThuoc;
    DECLARE @Key nvarchar(160) = CASE WHEN @TuKhoa IS NULL OR LEN(LTRIM(RTRIM(@TuKhoa))) = 0 THEN NULL ELSE N'%' + LTRIM(RTRIM(@TuKhoa)) + N'%' END;

    WITH DanhSach AS (
        SELECT
            tk.MaTaiKhoan,
            tk.TenDangNhap,
            tk.Khoa,
            qn.MaQuanNhan,
            qn.SoHieu,
            qn.HoTen,
            cb.TenCapBac,
            cv.TenChucVu,
            dv.MaDonVi AS MaDonViHienTai,
            dv.KyHieu AS KyHieuDonViHienTai,
            dv.TenDonVi AS TenDonViHienTai,
            (
                SELECT COUNT(*)
                FROM dbo.CapQuyen cq
                WHERE cq.MaTaiKhoan = tk.MaTaiKhoan
            ) AS SoQuyenDuocCap,
            COUNT(*) OVER() AS TongBanGhi,
            ROW_NUMBER() OVER (ORDER BY tk.MaTaiKhoan ASC) AS RowNum
        FROM dbo.TaiKhoan tk
        JOIN dbo.QuanNhan qn           ON qn.MaQuanNhan = tk.MaQuanNhan
        JOIN dbo.CapBac cb             ON cb.MaCapBac = qn.MaCapBac
        JOIN dbo.ChucVu cv             ON cv.MaChucVu = qn.MaChucVu
        LEFT JOIN dbo.QuaTrinhDonVi qt ON qt.MaQuanNhan = qn.MaQuanNhan AND qt.DenLuc IS NULL
        LEFT JOIN dbo.DonVi dv         ON dv.MaDonVi = qt.MaDonVi
        WHERE @Key IS NULL
           OR tk.TenDangNhap LIKE @Key
           OR qn.HoTen LIKE @Key
           OR qn.SoHieu LIKE @Key
    )
    SELECT
        MaTaiKhoan,
        TenDangNhap,
        Khoa,
        MaQuanNhan,
        SoHieu,
        HoTen,
        TenCapBac,
        TenChucVu,
        MaDonViHienTai,
        KyHieuDonViHienTai,
        TenDonViHienTai,
        SoQuyenDuocCap,
        TongBanGhi
    FROM DanhSach
    WHERE RowNum BETWEEN @TuDong AND @DenDong
    ORDER BY RowNum ASC;
END;
GO

CREATE PROCEDURE dbo.spLayMaTranPhanQuyenTaiKhoan
    @MaTaiKhoan int
AS
BEGIN
    SET NOCOUNT ON;

    SELECT
        cn.MaChucNang,
        cn.TenChucNang,
        CAST(CASE WHEN cq.MaTaiKhoan IS NOT NULL THEN 1 ELSE 0 END AS bit) AS DuocCap,
        cq.MaDonViPhamVi,
        dv.TenDonVi       AS TenDonViPhamVi,
        dv.KyHieu         AS KyHieuDonViPhamVi,
        CASE WHEN cq.BaoGomCapDuoi IS NOT NULL THEN cq.BaoGomCapDuoi ELSE 0 END AS BaoGomCapDuoi
    FROM dbo.ChucNang cn
    LEFT JOIN dbo.CapQuyen cq
        ON cq.MaChucNang = cn.MaChucNang
       AND cq.MaTaiKhoan = @MaTaiKhoan
    LEFT JOIN dbo.DonVi dv
        ON dv.MaDonVi = cq.MaDonViPhamVi
    ORDER BY cn.MaChucNang, cq.MaDonViPhamVi;
END;
GO

CREATE PROCEDURE dbo.spLayDanhSachQuanNhanChuaCoTaiKhoan
    @TuKhoa nvarchar(150) = NULL
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @Key nvarchar(160) = CASE WHEN @TuKhoa IS NULL OR LEN(LTRIM(RTRIM(@TuKhoa))) = 0 THEN NULL ELSE N'%' + LTRIM(RTRIM(@TuKhoa)) + N'%' END;

    SELECT
        qn.MaQuanNhan,
        qn.SoHieu,
        qn.HoTen,
        dv.MaDonVi,
        dv.TenDonVi,
        dv.KyHieu
    FROM dbo.QuanNhan qn
    JOIN dbo.QuaTrinhDonVi qt ON qt.MaQuanNhan = qn.MaQuanNhan AND qt.DenLuc IS NULL
    JOIN dbo.DonVi dv ON dv.MaDonVi = qt.MaDonVi
    WHERE qn.HoatDong = 1
      AND NOT EXISTS (SELECT 1 FROM dbo.TaiKhoan tk WHERE tk.MaQuanNhan = qn.MaQuanNhan)
      AND (@Key IS NULL OR qn.SoHieu LIKE @Key OR qn.HoTen LIKE @Key)
    ORDER BY qn.SoHieu;
END;
GO

CREATE PROCEDURE dbo.spTraCuuNhatKyThaoTac
    @TuKhoa      nvarchar(150) = NULL,
    @NhomThaoTac varchar(30)   = NULL, -- ALL | KE_HOACH | HO_SO | PHAN_CONG | BAO_CAO | QUAN_TRI
    @Trang       int = 1,
    @KichThuoc   int = 20
AS
BEGIN
    SET NOCOUNT ON;
    IF @Trang IS NULL OR @Trang < 1 SET @Trang = 1;
    IF @KichThuoc IS NULL OR @KichThuoc < 1 SET @KichThuoc = 20;

    DECLARE @TuDong int = (@Trang - 1) * @KichThuoc + 1;
    DECLARE @DenDong int = @Trang * @KichThuoc;
    DECLARE @Key nvarchar(160) = CASE WHEN @TuKhoa IS NULL OR LEN(LTRIM(RTRIM(@TuKhoa))) = 0 THEN NULL ELSE N'%' + LTRIM(RTRIM(@TuKhoa)) + N'%' END;

    WITH DanhSach AS (
        SELECT
            nk.MaNhatKy,
            nk.ThoiDiem,
            nk.MaTaiKhoan,
            tk.TenDangNhap,
            CASE WHEN qn.HoTen + N' (' + cv.TenChucVu + N')' IS NOT NULL THEN qn.HoTen + N' (' + cv.TenChucVu + N')' ELSE N'Hệ thống' END AS NguoiThucHien,
            nk.LoaiThaoTac,
            nk.DoiTuong,
            nk.MaDoiTuong,
            nk.ChiTiet,
            COUNT(*) OVER() AS TongBanGhi,
            ROW_NUMBER() OVER (ORDER BY nk.ThoiDiem DESC, nk.MaNhatKy DESC) AS RowNum
        FROM dbo.NhatKyThaoTac nk
        LEFT JOIN dbo.TaiKhoan tk ON tk.MaTaiKhoan = nk.MaTaiKhoan
        LEFT JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = tk.MaQuanNhan
        LEFT JOIN dbo.ChucVu cv   ON cv.MaChucVu   = qn.MaChucVu
        WHERE (
            @Key IS NULL
            OR nk.DoiTuong LIKE @Key
            OR nk.ChiTiet LIKE @Key
            OR (CASE WHEN qn.HoTen + N' (' + cv.TenChucVu + N')' IS NOT NULL THEN qn.HoTen + N' (' + cv.TenChucVu + N')' ELSE N'Hệ thống' END) LIKE @Key
            OR nk.LoaiThaoTac LIKE @Key
        )
          AND (
              @NhomThaoTac IS NULL OR @NhomThaoTac = '' OR @NhomThaoTac = 'ALL'
              OR (@NhomThaoTac = 'KE_HOACH'  AND nk.DoiTuong IN ('KE_HOACH', 'CONG_VIEC', 'LICH_DINH_KY'))
              OR (@NhomThaoTac = 'HO_SO'     AND nk.DoiTuong IN ('HO_SO', 'HO_SO_DE_XUAT'))
              OR (@NhomThaoTac = 'PHAN_CONG' AND nk.DoiTuong IN ('PHAN_CONG', 'PHAN_CONG_DON_VI', 'PHAN_CONG_CA_NHAN', 'VIEC_NHO', 'LICH_BAN'))
              OR (@NhomThaoTac = 'BAO_CAO'   AND nk.DoiTuong IN ('BAO_CAO', 'BAO_CAO_TAP_THE', 'BAO_CAO_CA_NHAN', 'DANH_GIA', 'THAM_GIA', 'THAM_GIA_THUC_TE'))
              OR (@NhomThaoTac = 'QUAN_TRI'  AND nk.DoiTuong IN ('TAI_KHOAN', 'CAP_QUYEN', 'SAO_LUU'))
          )
    )
    SELECT
        MaNhatKy,
        ThoiDiem,
        MaTaiKhoan,
        TenDangNhap,
        NguoiThucHien,
        LoaiThaoTac,
        DoiTuong,
        MaDoiTuong,
        ChiTiet,
        TongBanGhi
    FROM DanhSach
    WHERE RowNum BETWEEN @TuDong AND @DenDong
    ORDER BY RowNum ASC;
END;
GO

CREATE PROCEDURE dbo.spXuatCsvNhatKyThaoTac
    @TuKhoa      nvarchar(150) = NULL,
    @NhomThaoTac varchar(30)   = NULL
AS
BEGIN
    SET NOCOUNT ON;
    EXEC dbo.spTraCuuNhatKyThaoTac
        @TuKhoa = @TuKhoa,
        @NhomThaoTac = @NhomThaoTac,
        @Trang = 1,
        @KichThuoc = 10000;
END;
GO

CREATE PROCEDURE dbo.spTraCuuLichSuSaoLuu
    @Loai      varchar(7) = NULL, -- NULL/ALL | FULL | DIFF | LOG | RESTORE
    @Trang     int = 1,
    @KichThuoc int = 20
AS
BEGIN
    SET NOCOUNT ON;
    IF @Trang IS NULL OR @Trang < 1 SET @Trang = 1;
    IF @KichThuoc IS NULL OR @KichThuoc < 1 SET @KichThuoc = 20;

    DECLARE @TuDong int = (@Trang - 1) * @KichThuoc + 1;
    DECLARE @DenDong int = @Trang * @KichThuoc;

    WITH DanhSach AS (
        SELECT
            sl.MaLan,
            sl.Loai,
            sl.MaTaiKhoan,
            tk.TenDangNhap,
            CASE WHEN qn.HoTen + N' (' + cv.TenChucVu + N')' IS NOT NULL THEN qn.HoTen + N' (' + cv.TenChucVu + N')' ELSE N'Hệ thống' END AS NguoiThucHien,
            sl.BatDau,
            sl.KetThuc,
            sl.ThanhCong,
            sl.ViTriTep,
            sl.MaKiemTra,
            COUNT(*) OVER() AS TongBanGhi,
            ROW_NUMBER() OVER (ORDER BY sl.BatDau DESC, sl.MaLan DESC) AS RowNum
        FROM dbo.LichSuSaoLuu sl
        LEFT JOIN dbo.TaiKhoan tk ON tk.MaTaiKhoan = sl.MaTaiKhoan
        LEFT JOIN dbo.QuanNhan qn ON qn.MaQuanNhan = tk.MaQuanNhan
        LEFT JOIN dbo.ChucVu cv   ON cv.MaChucVu   = qn.MaChucVu
        WHERE (@Loai IS NULL OR @Loai = '' OR @Loai = 'ALL' OR sl.Loai = @Loai)
    )
    SELECT
        MaLan,
        Loai,
        MaTaiKhoan,
        TenDangNhap,
        NguoiThucHien,
        BatDau,
        KetThuc,
        ThanhCong,
        ViTriTep,
        MaKiemTra,
        TongBanGhi
    FROM DanhSach
    WHERE RowNum BETWEEN @TuDong AND @DenDong
    ORDER BY RowNum ASC;
END;
GO


/* ============================================================================
   PHAN 9.4. THU TUC QUAN LY DE XUAT KIEN NGHI (schema dexuat)
   ============================================================================ */

CREATE PROCEDURE dexuat.spLayThongTinTaiKhoanHienTai
    @TenDangNhap nvarchar(100)
AS
BEGIN
    SET NOCOUNT ON;

    SELECT TOP (1)
        tk.MaTaiKhoan,
        tk.TenDangNhap,
        qn.HoTen,
        dv.MaDonVi,
        dv.KyHieu,
        dv.TenDonVi,
        dv.CapDonVi,
        dv.MaDonViCha,
        CASE WHEN dvCha.TenDonVi IS NOT NULL THEN dvCha.TenDonVi ELSE N'' END AS TenDonViCha
    FROM dbo.TaiKhoan tk
    JOIN dbo.QuanNhan qn           ON qn.MaQuanNhan = tk.MaQuanNhan
    LEFT JOIN dbo.QuaTrinhDonVi qt ON qt.MaQuanNhan = qn.MaQuanNhan AND qt.DenLuc IS NULL
    LEFT JOIN dbo.DonVi dv         ON dv.MaDonVi = qt.MaDonVi
    LEFT JOIN dbo.DonVi dvCha      ON dvCha.MaDonVi = dv.MaDonViCha
    WHERE tk.TenDangNhap = @TenDangNhap
      AND tk.Khoa = 0
      AND qn.HoatDong = 1;
END;
GO

CREATE PROCEDURE dexuat.spGuiDeXuatKienNghi
    @TenDangNhap   nvarchar(100),
    @NoiDungDeXuat nvarchar(2000),
    @MaDeXuatOut   bigint = NULL OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        DECLARE @MaTaiKhoan int;
        DECLARE @MaDonVi int;
        DECLARE @CapDonVi varchar(10);
        DECLARE @MaDonViCha int;

        SELECT TOP (1)
            @MaTaiKhoan = tk.MaTaiKhoan,
            @MaDonVi    = dv.MaDonVi,
            @CapDonVi   = dv.CapDonVi,
            @MaDonViCha = dv.MaDonViCha
        FROM dbo.TaiKhoan tk
        JOIN dbo.QuanNhan qn      ON qn.MaQuanNhan = tk.MaQuanNhan
        JOIN dbo.QuaTrinhDonVi qt ON qt.MaQuanNhan = qn.MaQuanNhan AND qt.DenLuc IS NULL
        JOIN dbo.DonVi dv         ON dv.MaDonVi = qt.MaDonVi
        WHERE tk.TenDangNhap = @TenDangNhap
          AND tk.Khoa = 0
          AND qn.HoatDong = 1;

        IF @MaTaiKhoan IS NULL
            THROW 51200, N'Tai khoan dang nhap khong hop le hoac da bi khoa.', 1;

        IF @CapDonVi = 'TIEUDOAN' OR @MaDonViCha IS NULL
            THROW 51201, N'Tai khoan cap Tieu doan khong su dung chuc nang De xuat kien nghi.', 1;

        IF @NoiDungDeXuat IS NULL OR LEN(LTRIM(RTRIM(@NoiDungDeXuat))) = 0
            THROW 51202, N'Vui long nhap noi dung y kien de xuat.', 1;

        INSERT INTO dexuat.DeXuatKienNghi (MaDonViDeXuat, MaNguoiDeXuat, MaDonViNhan, NoiDungDeXuat, TrangThai)
        VALUES (@MaDonVi, @MaTaiKhoan, @MaDonViCha, LTRIM(RTRIM(@NoiDungDeXuat)), 'MOI');

        SET @MaDeXuatOut = CONVERT(bigint, SCOPE_IDENTITY());

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            'DE_XUAT',
            'DE_XUAT_KIEN_NGHI',
            CONVERT(nvarchar(100), @MaDeXuatOut),
            LEFT(LTRIM(RTRIM(@NoiDungDeXuat)), 200)
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

CREATE PROCEDURE dexuat.spLayDanhSachDeXuatKienNghi
    @TrangThai          varchar(10)   = 'ALL',
    @TenDangNhapHienTai nvarchar(100) = NULL,
    @Trang              int           = 1,
    @KichThuoc          int           = 20
AS
BEGIN
    SET NOCOUNT ON;

    IF @Trang IS NULL OR @Trang < 1 SET @Trang = 1;
    IF @KichThuoc IS NULL OR @KichThuoc < 1 SET @KichThuoc = 20;
    IF @TrangThai IS NULL OR @TrangThai = '' SET @TrangThai = 'ALL';

    DECLARE @TuDong int = (@Trang - 1) * @KichThuoc + 1;
    DECLARE @DenDong int = @Trang * @KichThuoc;

    DECLARE @MaDonViNguoiXem int = NULL;
    DECLARE @CapDonViNguoiXem varchar(10) = NULL;
    IF @TenDangNhapHienTai IS NOT NULL
    BEGIN
        SELECT TOP (1)
            @MaDonViNguoiXem  = dv.MaDonVi,
            @CapDonViNguoiXem = dv.CapDonVi
        FROM dbo.TaiKhoan tk
        JOIN dbo.QuanNhan qn      ON qn.MaQuanNhan = tk.MaQuanNhan
        JOIN dbo.QuaTrinhDonVi qt ON qt.MaQuanNhan = qn.MaQuanNhan AND qt.DenLuc IS NULL
        JOIN dbo.DonVi dv         ON dv.MaDonVi = qt.MaDonVi
        WHERE tk.TenDangNhap = @TenDangNhapHienTai
          AND tk.Khoa = 0
          AND qn.HoatDong = 1;
    END;

    WITH DanhSachLoc AS (
        SELECT
            d.MaDeXuat,
            dvNguon.KyHieu AS DonViDeXuat,
            dvNguon.CapDonVi AS CapDonViDeXuat,
            d.NoiDungDeXuat,
            d.ThoiDiemDeXuat,
            CONVERT(varchar(10), d.ThoiDiemDeXuat, 103) + ' ' + CONVERT(varchar(5), d.ThoiDiemDeXuat, 108) AS ThoiDiemDeXuatHienThi,
            CASE
                WHEN qnNhan.HoTen + N' (' + cvNhan.TenChucVu + N')' IS NOT NULL THEN qnNhan.HoTen + N' (' + cvNhan.TenChucVu + N')'
                WHEN tkNhan.TenDangNhap IS NOT NULL THEN tkNhan.TenDangNhap
                WHEN dvNhan.TenDonVi IS NOT NULL THEN dvNhan.TenDonVi
                ELSE N''
            END AS NguoiTiepNhan,
            d.TrangThai,
            CASE WHEN d.YKienXuLy IS NOT NULL THEN d.YKienXuLy ELSE N'' END AS YKienXuLy,
            CAST(
                CASE
                    WHEN @CapDonViNguoiXem = 'TIEUDOAN' THEN 1
                    WHEN @CapDonViNguoiXem = 'DAIDOI' AND dvNguon.CapDonVi = 'LOPCN' AND dvNguon.MaDonViCha = @MaDonViNguoiXem THEN 1
                    ELSE 0
                END
            AS bit) AS CoQuyenXuLy,
            COUNT(*) OVER() AS TongBanGhi,
            ROW_NUMBER() OVER (ORDER BY d.ThoiDiemDeXuat DESC, d.MaDeXuat DESC) AS RowNum
        FROM dexuat.DeXuatKienNghi d
        JOIN dbo.DonVi dvNguon ON dvNguon.MaDonVi = d.MaDonViDeXuat
        JOIN dbo.DonVi dvNhan  ON dvNhan.MaDonVi  = d.MaDonViNhan
        LEFT JOIN (
            SELECT
                qt.MaDonVi,
                tk.MaTaiKhoan,
                ROW_NUMBER() OVER (PARTITION BY qt.MaDonVi ORDER BY tk.MaTaiKhoan) AS rn
            FROM dbo.TaiKhoan tk
            JOIN dbo.QuanNhan q       ON q.MaQuanNhan = tk.MaQuanNhan AND q.HoatDong = 1
            JOIN dbo.QuaTrinhDonVi qt ON qt.MaQuanNhan = q.MaQuanNhan AND qt.DenLuc IS NULL
            WHERE tk.Khoa = 0
        ) nguoiNhan ON nguoiNhan.MaDonVi = d.MaDonViNhan AND nguoiNhan.rn = 1
        LEFT JOIN dbo.TaiKhoan tkNhan ON tkNhan.MaTaiKhoan = nguoiNhan.MaTaiKhoan
        LEFT JOIN dbo.QuanNhan qnNhan ON qnNhan.MaQuanNhan = tkNhan.MaQuanNhan
        LEFT JOIN dbo.ChucVu cvNhan   ON cvNhan.MaChucVu   = qnNhan.MaChucVu
        WHERE (@TrangThai = 'ALL' OR d.TrangThai = @TrangThai)
    )
    SELECT
        MaDeXuat,
        DonViDeXuat,
        CapDonViDeXuat,
        NoiDungDeXuat,
        ThoiDiemDeXuat,
        ThoiDiemDeXuatHienThi,
        NguoiTiepNhan,
        TrangThai,
        YKienXuLy,
        CoQuyenXuLy,
        TongBanGhi
    FROM DanhSachLoc
    WHERE RowNum BETWEEN @TuDong AND @DenDong
    ORDER BY RowNum ASC;
END;
GO

CREATE PROCEDURE dexuat.spXuLyDeXuatKienNghi
    @MaDeXuat    bigint,
    @TenDangNhap nvarchar(100),
    @HanhDong    varchar(10),
    @YKien       nvarchar(2000) = NULL
AS
BEGIN
    SET NOCOUNT ON;

    BEGIN TRY
        BEGIN TRANSACTION;

        IF @HanhDong NOT IN ('DUYET', 'TUCHOI')
            THROW 51205, N'Hanh dong xu ly chi duoc la DUYET hoac TUCHOI.', 1;

        DECLARE @MaTaiKhoan int;
        DECLARE @MaDonViXuLy int;
        DECLARE @CapDonViXuLy varchar(10);

        SELECT TOP (1)
            @MaTaiKhoan   = tk.MaTaiKhoan,
            @MaDonViXuLy  = dv.MaDonVi,
            @CapDonViXuLy = dv.CapDonVi
        FROM dbo.TaiKhoan tk
        JOIN dbo.QuanNhan qn      ON qn.MaQuanNhan = tk.MaQuanNhan
        JOIN dbo.QuaTrinhDonVi qt ON qt.MaQuanNhan = qn.MaQuanNhan AND qt.DenLuc IS NULL
        JOIN dbo.DonVi dv         ON dv.MaDonVi = qt.MaDonVi
        WHERE tk.TenDangNhap = @TenDangNhap
          AND tk.Khoa = 0
          AND qn.HoatDong = 1;

        IF @MaTaiKhoan IS NULL
            THROW 51200, N'Tai khoan xu ly khong hop le hoac da bi khoa.', 1;

        DECLARE @CapDonViDeXuat varchar(10);
        DECLARE @MaDonViChaDeXuat int;
        SELECT
            @CapDonViDeXuat   = dv.CapDonVi,
            @MaDonViChaDeXuat = dv.MaDonViCha
        FROM dexuat.DeXuatKienNghi d
        JOIN dbo.DonVi dv ON dv.MaDonVi = d.MaDonViDeXuat
        WHERE d.MaDeXuat = @MaDeXuat;

        IF @CapDonViDeXuat IS NULL
            THROW 51206, N'De xuat kien nghi khong ton tai.', 1;

        IF @CapDonViXuLy = 'LOPCN'
            THROW 51203, N'Tai khoan cap Lop khong co quyen phe duyet hoac thay doi trang thai.', 1;

        IF @CapDonViXuLy = 'DAIDOI' AND (@CapDonViDeXuat <> 'LOPCN' OR @MaDonViChaDeXuat <> @MaDonViXuLy)
            THROW 51204, N'Tai khoan cap Dai doi chi duoc phep phe duyet/tu choi de xuat cua cap Lop truc thuoc Dai doi minh.', 1;

        UPDATE dexuat.DeXuatKienNghi
        SET TrangThai    = @HanhDong,
            MaNguoiXuLy  = @MaTaiKhoan,
            ThoiDiemXuLy = GETDATE(),
            YKienXuLy    = CASE WHEN @YKien IS NOT NULL THEN LTRIM(RTRIM(@YKien)) ELSE N'' END
        WHERE MaDeXuat = @MaDeXuat;

        DECLARE @SoBuoc int;
        SELECT @SoBuoc = CASE WHEN MAX(SoBuoc) IS NOT NULL THEN MAX(SoBuoc) ELSE 0 END + 1
        FROM dexuat.LichSuXuLyDeXuat
        WHERE MaDeXuat = @MaDeXuat;

        INSERT INTO dexuat.LichSuXuLyDeXuat (MaDeXuat, SoBuoc, MaDonViXuLy, MaNguoiXuLy, HanhDong, ThoiDiem, YKien)
        VALUES (
            @MaDeXuat,
            @SoBuoc,
            @MaDonViXuLy,
            @MaTaiKhoan,
            @HanhDong,
            GETDATE(),
            CASE WHEN @YKien IS NOT NULL THEN LTRIM(RTRIM(@YKien)) ELSE N'' END
        );

        INSERT INTO dbo.NhatKyThaoTac (MaTaiKhoan, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet)
        VALUES (
            @MaTaiKhoan,
            @HanhDong,
            'DE_XUAT_KIEN_NGHI',
            CONVERT(nvarchar(100), @MaDeXuat),
            CASE WHEN @YKien IS NOT NULL THEN LEFT(LTRIM(RTRIM(@YKien)), 200) ELSE N'' END
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END;
GO

CREATE PROCEDURE dexuat.spLayLichSuDeXuatKienNghi
    @TrangThai varchar(10) = 'ALL',
    @MaDeXuat  bigint      = NULL
AS
BEGIN
    SET NOCOUNT ON;

    IF @TrangThai IS NULL OR @TrangThai = '' SET @TrangThai = 'ALL';

    SELECT
        l.SoBuoc,
        dvNguon.KyHieu AS DonViDeXuat,
        CASE
            WHEN qn.HoTen + N' (' + cv.TenChucVu + N')' IS NOT NULL THEN qn.HoTen + N' (' + cv.TenChucVu + N')'
            ELSE tk.TenDangNhap
        END AS NguoiXuLy,
        d.NoiDungDeXuat AS YKienDeXuat,
        l.HanhDong,
        l.ThoiDiem,
        CASE WHEN l.YKien IS NOT NULL THEN l.YKien ELSE N'' END AS YKienXuLy
    FROM dexuat.LichSuXuLyDeXuat l
    JOIN dexuat.DeXuatKienNghi d ON d.MaDeXuat = l.MaDeXuat
    JOIN dbo.DonVi dvNguon       ON dvNguon.MaDonVi = d.MaDonViDeXuat
    JOIN dbo.TaiKhoan tk         ON tk.MaTaiKhoan = l.MaNguoiXuLy
    LEFT JOIN dbo.QuanNhan qn    ON qn.MaQuanNhan = tk.MaQuanNhan
    LEFT JOIN dbo.ChucVu cv      ON cv.MaChucVu   = qn.MaChucVu
    WHERE (@MaDeXuat IS NULL OR l.MaDeXuat = @MaDeXuat)
      AND (@TrangThai = 'ALL' OR l.HanhDong = @TrangThai)
    ORDER BY l.ThoiDiem DESC, l.MaLichSu DESC;
END;
GO

/* Bo sung tai khoan dai dien cho 31 lop chuyen nganh (LOPCN) bang Cursor (BG11) */
DECLARE @maDV_Lop int, @khLop nvarchar(30), @uLop nvarchar(100), @maQN_Lop int;
DECLARE curAllLop CURSOR FOR
    SELECT MaDonVi, KyHieu FROM dbo.DonVi WHERE CapDonVi = 'LOPCN' AND HoatDong = 1 ORDER BY MaDonVi;
OPEN curAllLop;
FETCH NEXT FROM curAllLop INTO @maDV_Lop, @khLop;
WHILE @@FETCH_STATUS = 0
BEGIN
    SET @uLop = N'lop.' + LOWER(@khLop);
    IF NOT EXISTS (SELECT 1 FROM dbo.TaiKhoan WHERE TenDangNhap = @uLop)
    BEGIN
        SET @maQN_Lop = NULL;
        SELECT TOP (1) @maQN_Lop = qn.MaQuanNhan
        FROM dbo.QuanNhan qn
        JOIN dbo.QuaTrinhDonVi qt ON qt.MaQuanNhan = qn.MaQuanNhan AND qt.DenLuc IS NULL
        WHERE qt.MaDonVi = @maDV_Lop AND qn.HoatDong = 1
          AND NOT EXISTS (SELECT 1 FROM dbo.TaiKhoan t WHERE t.MaQuanNhan = qn.MaQuanNhan)
        ORDER BY qn.MaQuanNhan;

        IF @maQN_Lop IS NOT NULL
            INSERT INTO dbo.TaiKhoan (MaQuanNhan, TenDangNhap, MatKhauBam, Khoa)
            VALUES (@maQN_Lop, @uLop, N'123456', 0);
    END;
    FETCH NEXT FROM curAllLop INTO @maDV_Lop, @khLop;
END;
CLOSE curAllLop;
DEALLOCATE curAllLop;
GO

/* Du lieu mau ban dau cho bang dexuat.DeXuatKienNghi */
IF NOT EXISTS (SELECT 1 FROM dexuat.DeXuatKienNghi)
BEGIN
    DECLARE @dx1 bigint, @dx2 bigint, @dx3 bigint, @dx4 bigint, @dx5 bigint, @dx6 bigint, @dx7 bigint, @dx8 bigint;

    EXEC dexuat.spGuiDeXuatKienNghi N'lop.c157-ktpm',  N'Đề xuất cấp thêm thiết bị thực hành mô phỏng mạng cho lớp c157-KTPM.', @dx1 OUTPUT;
    EXEC dexuat.spGuiDeXuatKienNghi N'lop.c158-cntt',  N'Đề xuất bố trí thêm 02 giờ tự học buổi tối tại phòng máy tính phục vụ ôn thi kết thúc học phần Cơ sở dữ liệu.', @dx2 OUTPUT;
    EXEC dexuat.spGuiDeXuatKienNghi N'lop.c158-cntt',  N'Kiến nghị bổ sung thêm bảng trắng và bút viết bảng cho phòng sinh hoạt chung của lớp c158-CNTT.', @dx3 OUTPUT;
    EXEC dexuat.spXuLyDeXuatKienNghi @dx3, N'daidoi158', 'DUYET', N'Nhất trí đề xuất, Đại đội 158 sẽ cấp phát trong tuần này.';
    EXEC dexuat.spGuiDeXuatKienNghi N'lop.c159-cntt1', N'Kiến nghị sửa chữa quạt trần và bóng đèn tại phòng học tự quản của lớp c159-CNTT1.', @dx4 OUTPUT;
    EXEC dexuat.spGuiDeXuatKienNghi N'lop.c160-cntt1', N'Đề xuất tổ chức buổi trao đổi kinh nghiệm ôn thi giữa các học viên lớp c160-CNTT1.', @dx5 OUTPUT;
    EXEC dexuat.spGuiDeXuatKienNghi N'lop.c160-cntt2', N'Đề xuất mượn phòng máy tính ngoài giờ để nhóm lớp c160-CNTT2 hoàn thiện đồ án môn Cơ sở dữ liệu.', @dx6 OUTPUT;
    EXEC dexuat.spGuiDeXuatKienNghi N'daidoi158',      N'Đề nghị phê duyệt kế hoạch tổ chức giao lưu bóng chuyền giữa Đại đội 158 và Đại đội 159 vào chiều thứ Bảy.', @dx7 OUTPUT;
    EXEC dexuat.spGuiDeXuatKienNghi N'daidoi159',      N'Đề xuất thay thế hệ thống đèn chiếu sáng hành lang tầng 2 khu nhà ở Đại đội 159.', @dx8 OUTPUT;
    EXEC dexuat.spXuLyDeXuatKienNghi @dx8, N'tieudoan1', 'DUYET', N'Đồng ý phương án, giao ban hậu cần Tiểu đoàn 1 triển khai ngay.';
END;
GO

IF DATABASE_PRINCIPAL_ID(N'app_TruyCapHoSo') IS NULL
    EXEC(N'CREATE ROLE app_TruyCapHoSo AUTHORIZATION dbo;');
GO
GRANT EXECUTE ON OBJECT::dbo.spLayMaTaiKhoanHoSo TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spLayDanhSachHoSoDeXuat TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spLayLichSuDuyetChiTiet TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spLayToanBoLichSuKetQua TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spLayLichSuDuyetTheoMa TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spLayDonViHoSo TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spTimKeHoachTrinhHoSo TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spTimCongViecTrinhHoSo TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spTrinhHoSo TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dbo.spXuLyHoSo TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dexuat.spLayThongTinTaiKhoanHienTai TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dexuat.spGuiDeXuatKienNghi TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dexuat.spLayDanhSachDeXuatKienNghi TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dexuat.spXuLyDeXuatKienNghi TO app_TruyCapHoSo;
GRANT EXECUTE ON OBJECT::dexuat.spLayLichSuDeXuatKienNghi TO app_TruyCapHoSo;
GO

/* Tong hop so luong doi tuong sau khi gop day du ca 3 phan he. */
SELECT
    (SELECT COUNT(*) FROM sys.tables WHERE schema_id IN (SCHEMA_ID('dbo'), SCHEMA_ID('dexuat'))) AS SoBang,
    (SELECT COUNT(*) FROM sys.triggers WHERE parent_class = 1) AS SoTrigger,
    (SELECT COUNT(*) FROM sys.views WHERE schema_id = SCHEMA_ID('dbo')) AS SoView,
    (SELECT COUNT(*) FROM sys.procedures WHERE schema_id IN (SCHEMA_ID('dbo'), SCHEMA_ID('dexuat'))) AS SoThuTuc,
    (SELECT COUNT(*) FROM sys.objects WHERE schema_id = SCHEMA_ID('dbo') AND type IN ('FN','IF','TF','FS','FT')) AS SoHam,
    (SELECT COUNT(*) FROM dbo.DonVi) AS TongDonVi,
    (SELECT COUNT(*) FROM dbo.QuanNhan) AS TongQuanNhan;
GO

-- ==========================================================
-- PHAN 2: DU LIEU MAU WORKFLOW (SeedWorkflow.sql)
-- ==========================================================
SET NOCOUNT ON;
GO

USE QLKeHoachCongTac;
GO

IF NOT EXISTS (SELECT 1 FROM dbo.TaiKhoan WHERE TenDangNhap = N'tieudoan1')
BEGIN
BEGIN TRY
    BEGIN TRANSACTION;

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

    COMMIT TRANSACTION;
END TRY
BEGIN CATCH
    ROLLBACK TRANSACTION;
    THROW;
END CATCH;
END;
GO
