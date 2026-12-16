#pragma once

#include "models/DomainModels.h"

#include <QList>
#include <QObject>
#include <QStringList>

namespace Data {

class MockRepository : public QObject {
    Q_OBJECT
public:
    static MockRepository &instance();

    // Session & authentication
    int currentTaiKhoanId() const { return m_currentTaiKhoanId; }
    const Domain::TaiKhoan *currentTaiKhoan() const;
    const Domain::QuanNhan *currentQuanNhan() const;
    int currentDonViId() const;
    QString currentDisplayName() const;
    QDate currentSystemDate() const { return m_systemDate; }

    Domain::OpResult dangNhap(const QString &tenDangNhap, const QString &matKhau);
    Domain::OpResult chuyenTaiKhoan(int maTaiKhoan);
    Domain::OpResult doiMatKhau(const QString &matKhauCu, const QString &matKhauMoi);

    bool coQuyen(int maTaiKhoan, const QString &maChucNang, int maDonViTarget) const;
    QList<int> layToTienDonVi(int maDonVi) const;
    QList<int> layConChauDonVi(int maDonVi, bool baoGomChinhNo = true) const;
    int demQuanSoDonVi(int maDonVi, bool baoGomCapDuoi = true) const;

    // Lookup getters
    const QList<Domain::CapBac> &capBacs() const { return m_capBacs; }
    const QList<Domain::ChucVu> &chucVus() const { return m_chucVus; }
    const QList<Domain::MucDanhGia> &mucDanhGias() const { return m_mucDanhGias; }
    const QList<Domain::ChucNang> &chucNangs() const { return m_chucNangs; }
    const QList<Domain::DonVi> &donVis() const { return m_donVis; }
    const QList<Domain::QuanNhan> &quanNhans() const { return m_quanNhans; }
    const QList<Domain::QuaTrinhDonVi> &quaTrinhDonVis() const { return m_quaTrinhDonVis; }
    const QList<Domain::TaiKhoan> &taiKhoans() const { return m_taiKhoans; }
    const QList<Domain::CapQuyen> &capQuyens() const { return m_capQuyens; }

    const QList<Domain::KeHoach> &keHoachs() const { return m_keHoachs; }
    const QList<Domain::MauCongViec> &mauCongViecs() const { return m_mauCongViecs; }
    const QList<Domain::LichDinhKy> &lichDinhKys() const { return m_lichDinhKys; }
    const QList<Domain::CongViec> &congViecs() const { return m_congViecs; }
    const QList<Domain::PhanCongDonVi> &phanCongDonVis() const { return m_phanCongDonVis; }
    const QList<Domain::TrienKhai> &trienKhais() const { return m_trienKhais; }
    const QList<Domain::ViecNho> &viecNhos() const { return m_viecNhos; }
    const QList<Domain::PhanCongCaNhan> &phanCongCaNhans() const { return m_phanCongCaNhans; }
    const QList<Domain::LichBan> &lichBans() const { return m_lichBans; }
    const QList<Domain::HoSoDeXuat> &hoSoDeXuats() const { return m_hoSoDeXuats; }
    const QList<Domain::LichSuDuyet> &lichSuDuyets() const { return m_lichSuDuyets; }
    const QList<Domain::BaoCaoTapThe> &baoCaoTapThes() const { return m_baoCaoTapThes; }
    const QList<Domain::ThamGiaThucTe> &thamGiaThucTes() const { return m_thamGiaThucTes; }
    const QList<Domain::DanhGiaTapThe> &danhGiaTapThes() const { return m_danhGiaTapThes; }
    const QList<Domain::NhanXetCaNhan> &nhanXetCaNhans() const { return m_nhanXetCaNhans; }
    const QList<Domain::BaoCaoCaNhan> &baoCaoCaNhans() const { return m_baoCaoCaNhan; }
    const QList<Domain::DanhGiaCaNhan> &danhGiaCaNhans() const { return m_danhGiaCaNhan; }
    const QList<Domain::NhatKyThaoTac> &nhatKys() const { return m_nhatKys; }
    const QList<Domain::LichSuSaoLuu> &lichSuSaoLuus() const { return m_lichSuSaoLuus; }

    // Find helpers
    const Domain::DonVi *findDonVi(int maDonVi) const;
    const Domain::DonVi *findDonViByKyHieu(const QString &kyHieu) const;
    const Domain::QuanNhan *findQuanNhan(int maQuanNhan) const;
    const Domain::TaiKhoan *findTaiKhoan(int maTaiKhoan) const;
    const Domain::CapBac *findCapBac(int maCapBac) const;
    const Domain::ChucVu *findChucVu(int maChucVu) const;
    const Domain::MucDanhGia *findMucDanhGia(int maMuc) const;
    const Domain::KeHoach *findKeHoach(int maKeHoach) const;
    const Domain::MauCongViec *findMauCongViec(int maMau) const;
    const Domain::LichDinhKy *findLichDinhKy(int maLich) const;
    const Domain::CongViec *findCongViec(int maCongViec) const;
    const Domain::ViecNho *findViecNho(int maViecNho) const;
    const Domain::HoSoDeXuat *findHoSoById(qint64 maHoSo) const;
    const Domain::HoSoDeXuat *findHoSoForKeHoach(int maKeHoach) const;
    const Domain::HoSoDeXuat *findHoSoForCongViec(int maCongViec) const;
    const Domain::HoSoDeXuat *findEffectiveHoSoForCongViec(int maCongViec) const;
    const Domain::BaoCaoTapThe *findBaoCaoTapThe(qint64 maBaoCao) const;
    const Domain::BaoCaoCaNhan *findBaoCaoCaNhan(qint64 maBaoCaoCaNhan) const;

    int donViHienTaiCuaQuanNhan(int maQuanNhan) const;
    QString tenDonViDayDu(int maDonVi) const;
    QString tenNguoiDungTaiKhoan(int maTaiKhoan) const;

    // Status & rule checks
    Domain::TrangThaiHoSo trangThaiHoSoCuaHoSo(qint64 maHoSo) const;
    Domain::TrangThaiHoSo trangThaiHoSoCuaKeHoach(int maKeHoach) const;
    Domain::TrangThaiHoSo trangThaiHoSoCuaCongViec(int maCongViec) const;

    bool isKeHoachFrozen(int maKeHoach) const;
    bool isCongViecFrozen(int maCongViec) const;
    bool isCongViecDuocPhanCong(int maCongViec) const;

    QList<Domain::CongViec> congViecsCuaKeHoach(int maKeHoach) const;
    QList<Domain::PhanCongDonVi> phanCongCuaCongViec(int maCongViec) const;
    QList<Domain::ViecNho> viecNhoCuaCongViec(int maCongViec) const;
    QList<Domain::PhanCongCaNhan> caNhanCuaViecNho(int maViecNho) const;
    QList<Domain::LichSuDuyet> lichSuCuaHoSo(qint64 maHoSo) const;
    QList<Domain::BaoCaoTapThe> baoCaoCuaCongViec(int maCongViec, int maDonVi = 0) const;
    const Domain::BaoCaoTapThe *baoCaoTapTheMoiNhat(int maCongViec, int maDonVi) const;
    const Domain::DanhGiaTapThe *danhGiaTapTheMoiNhat(qint64 maBaoCao) const;
    const Domain::BaoCaoCaNhan *baoCaoCaNhanMoiNhat(int maViecNho, int maQuanNhan) const;
    const Domain::DanhGiaCaNhan *danhGiaCaNhanMoiNhat(qint64 maBaoCaoCaNhan) const;

    Domain::XungDotResult kiemTraXungDot(int maQuanNhan, const QDateTime &tu, const QDateTime &den, int excludeViecNhoId = 0) const;

    // ------------------------------------------------------------------------
    // Mutations - Group 1: Ke hoach
    // ------------------------------------------------------------------------
    QString nextSoKeHoach() const;
    QString nextSoCongViec() const;

    Domain::OpResult themKeHoach(const Domain::KeHoach &kh, std::optional<QPair<int, int>> trienKhaiTu = std::nullopt);
    Domain::OpResult suaKeHoach(const Domain::KeHoach &kh);
    Domain::OpResult xoaKeHoach(int maKeHoach);

    Domain::OpResult themCongViec(const Domain::CongViec &cv);
    Domain::OpResult suaCongViec(const Domain::CongViec &cv);
    Domain::OpResult xoaCongViec(int maCongViec);

    Domain::OpResult themMauCongViec(const Domain::MauCongViec &mau);
    Domain::OpResult suaMauCongViec(const Domain::MauCongViec &mau);
    Domain::OpResult xoaMauCongViec(int maMau);

    Domain::OpResult themLichDinhKy(const Domain::LichDinhKy &lich);
    Domain::OpResult suaLichDinhKy(const Domain::LichDinhKy &lich);
    Domain::OpResult daoTrangThaiLichDinhKy(int maLich);
    Domain::OpResult sinhCongViecDinhKy(const QDate &tuNgay, const QDate &denNgay, std::optional<int> maDonVi, bool tuDongGiaoDonVi, int &soViecTaoRaOut);

    // ------------------------------------------------------------------------
    // Mutations - Group 2 & 3: Phan cong & Ho so duyet
    // ------------------------------------------------------------------------
    Domain::OpResult phanCongDonVi(int maCongViec, int maDonVi, const QString &vaiTro, const QString &noiDungPhanViec, std::optional<int> maNguoiPhuTrach, std::optional<int> maDonViGiao = std::nullopt);
    Domain::OpResult suaPhanCongDonVi(int maCongViec, int maDonVi, const QString &noiDungPhanViec, std::optional<int> maNguoiPhuTrach);
    Domain::OpResult xoaPhanCongDonVi(int maCongViec, int maDonVi);

    Domain::OpResult chiaViecNho(const Domain::ViecNho &vn);
    Domain::OpResult phanCongCaNhan(int maViecNho, int maQuanNhan, bool choPhepXungDotMem);
    Domain::OpResult xoaPhanCongCaNhan(int maViecNho, int maQuanNhan);

    Domain::OpResult themLichBan(const Domain::LichBan &lb);
    Domain::OpResult xoaLichBan(qint64 maLichBan);

    Domain::OpResult trinhHoSo(std::optional<int> maKeHoach, std::optional<int> maCongViec, int maDonViNhanDau);
    Domain::OpResult xuLyHoSo(qint64 maHoSo, int maDonViXuLy, const QString &hanhDong, std::optional<int> maDonViNhan, const QString &yKien);

    // ------------------------------------------------------------------------
    // Mutations - Group 4 & 5: Bao cao & Danh gia
    // ------------------------------------------------------------------------
    Domain::OpResult nopBaoCaoTapThe(int maCongViec, int maDonVi, const QDateTime &thucTeLuc, const QString &ketQua, const QString &lyDo, const QString &noiDung);
    Domain::OpResult ghiNhanThamGiaThucTe(qint64 maBaoCao, int maQuanNhan, const QString &trangThai, const QString &lyDo);
    Domain::OpResult themNhanXetCaNhan(qint64 maBaoCao, int maQuanNhan, const QString &loai, const QString &noiDung);
    Domain::OpResult danhGiaTapThe(qint64 maBaoCao, int maDonViDanhGia, bool hoanThanh, std::optional<int> maMuc, const QString &lyDo, const QString &nhanXet);

    Domain::OpResult nopBaoCaoCaNhan(int maViecNho, int maQuanNhan, const QDateTime &thucTeLuc, const QString &ketQua, const QString &lyDo, const QString &noiDung);
    Domain::OpResult danhGiaCaNhan(qint64 maBaoCaoCaNhan, int maDonViDanhGia, bool hoanThanh, std::optional<int> maMuc, const QString &lyDo, const QString &nhanXet);

    // ------------------------------------------------------------------------
    // Mutations - Group 6 & 7: To chuc & Quan tri
    // ------------------------------------------------------------------------
    Domain::OpResult themDonVi(const Domain::DonVi &dv);
    Domain::OpResult suaDonVi(const Domain::DonVi &dv);
    Domain::OpResult daoTrangThaiDonVi(int maDonVi);

    Domain::OpResult themQuanNhan(const Domain::QuanNhan &qn, int maDonViBanDau, const QDateTime &tuLuc);
    Domain::OpResult dieuChuyenQuanNhan(int maQuanNhan, int maDonViMoi, const QDateTime &thoiDiem);

    Domain::OpResult themCapBac(const QString &ten);
    Domain::OpResult themChucVu(const QString &ten);
    Domain::OpResult themMucDanhGia(const QString &ten);

    Domain::OpResult themTaiKhoan(int maQuanNhan, const QString &tenDangNhap, const QString &matKhau);
    Domain::OpResult daoKhoaTaiKhoan(int maTaiKhoan);
    Domain::OpResult capQuyen(const Domain::CapQuyen &cq);
    Domain::OpResult thuHoiQuyen(int maTaiKhoan, const QString &maChucNang, int maDonViPhamVi);

    Domain::OpResult ghiNhanSaoLuu(const QString &loai, const QDateTime &batDau, const QDateTime &ketThuc, bool thanhCong, const QString &viTriTep, const QString &maKiemTra);

signals:
    void dataChanged();
    void sessionChanged();

private:
    explicit MockRepository(QObject *parent = nullptr);
    void initSeedData();
    void seedUnitsAndPersonnel(); // Defined in SeedPersonnel.cpp
    void seedWorkflowData();
    void appendLog(const QString &loaiThaoTac, const QString &doiTuong, const QString &maDoiTuong, const QString &chiTiet);

    QDate m_systemDate{2026, 12, 10};
    int m_currentTaiKhoanId = 1;

    // Sequences
    int m_nextCapBacId = 1;
    int m_nextChucVuId = 1;
    int m_nextDonViId = 1;
    int m_nextQuanNhanId = 1;
    int m_nextTaiKhoanId = 1;
    int m_nextKeHoachId = 1;
    int m_nextMauId = 1;
    int m_nextLichId = 1;
    int m_nextCongViecId = 1;
    int m_nextViecNhoId = 1;
    qint64 m_nextLichBanId = 1;
    qint64 m_nextHoSoId = 1;
    qint64 m_nextBaoCaoTTId = 1;
    int m_nextMucDanhGiaId = 1;
    qint64 m_nextDanhGiaTTId = 1;
    qint64 m_nextNhanXetCNId = 1;
    qint64 m_nextBaoCaoCNId = 1;
    qint64 m_nextDanhGiaCNId = 1;
    qint64 m_nextNhatKyId = 1;
    qint64 m_nextSaoLuuId = 1;

    // Tables
    QList<Domain::CapBac> m_capBacs;
    QList<Domain::ChucVu> m_chucVus;
    QList<Domain::DonVi> m_donVis;
    QList<Domain::QuanNhan> m_quanNhans;
    QList<Domain::QuaTrinhDonVi> m_quaTrinhDonVis;
    QList<Domain::TaiKhoan> m_taiKhoans;
    QList<Domain::ChucNang> m_chucNangs;
    QList<Domain::CapQuyen> m_capQuyens;

    QList<Domain::KeHoach> m_keHoachs;
    QList<Domain::MauCongViec> m_mauCongViecs;
    QList<Domain::LichDinhKy> m_lichDinhKys;
    QList<Domain::CongViec> m_congViecs;
    QList<Domain::PhanCongDonVi> m_phanCongDonVis;
    QList<Domain::TrienKhai> m_trienKhais;
    QList<Domain::ViecNho> m_viecNhos;
    QList<Domain::PhanCongCaNhan> m_phanCongCaNhans;
    QList<Domain::LichBan> m_lichBans;
    QList<Domain::HoSoDeXuat> m_hoSoDeXuats;
    QList<Domain::LichSuDuyet> m_lichSuDuyets;
    QList<Domain::BaoCaoTapThe> m_baoCaoTapThes;
    QList<Domain::ThamGiaThucTe> m_thamGiaThucTes;
    QList<Domain::MucDanhGia> m_mucDanhGias;
    QList<Domain::DanhGiaTapThe> m_danhGiaTapThes;
    QList<Domain::NhanXetCaNhan> m_nhanXetCaNhans;
    QList<Domain::BaoCaoCaNhan> m_baoCaoCaNhan;
    QList<Domain::DanhGiaCaNhan> m_danhGiaCaNhan;
    QList<Domain::NhatKyThaoTac> m_nhatKys;
    QList<Domain::LichSuSaoLuu> m_lichSuSaoLuus;
};

} // namespace Data
