#include "data/MockRepository.h"

#include <algorithm>

namespace Data {

MockRepository &MockRepository::instance() {
    static MockRepository repo;
    return repo;
}

MockRepository::MockRepository(QObject *parent)
    : QObject(parent) {
    initSeedData();
}

void MockRepository::initSeedData() {
    seedUnitsAndPersonnel();
    seedWorkflowData();
}

void MockRepository::seedWorkflowData() {
    const int dvD1 = findDonViByKyHieu(QStringLiteral("d1"))->maDonVi;
    const int dvC157 = findDonViByKyHieu(QStringLiteral("c157"))->maDonVi;
    const int dvC158 = findDonViByKyHieu(QStringLiteral("c158"))->maDonVi;
    const int dvC159 = findDonViByKyHieu(QStringLiteral("c159"))->maDonVi;
    const int dvC160 = findDonViByKyHieu(QStringLiteral("c160"))->maDonVi;
    const int dvCCLC = findDonViByKyHieu(QStringLiteral("cCLC"))->maDonVi;

    const int tkD1 = 1;
    const int tkKH = 2;
    const int tkC157 = 3;

    // 1. MauCongViec (7 mau, moi mau dung 1 che do XACNHAN hoac CHATLUONG)
    auto addMau = [this](const QString &ten, const QString &noiDung, const QString &cheDo) -> int {
        Domain::MauCongViec m;
        m.maMau = m_nextMauId++;
        m.tenMau = ten;
        m.noiDungMau = noiDung;
        m.cheDoDanhGia = cheDo;
        m_mauCongViecs.push_back(m);
        return m.maMau;
    };

    const int m1 = addMau(QStringLiteral("Sinh hoạt tuần"),
                          QStringLiteral("Tổ chức sinh hoạt, đánh giá kết quả tuần, triển khai nhiệm vụ tuần tới."),
                          QStringLiteral("CHATLUONG"));
    const int m2 = addMau(QStringLiteral("Vệ sinh doanh trại"),
                          QStringLiteral("Tổng dọn vệ sinh khu vực ở, khuôn viên, hành lang, nhà ăn."),
                          QStringLiteral("XACNHAN"));
    const int m3 = addMau(QStringLiteral("Kiểm tra nội vụ"),
                          QStringLiteral("Kiểm tra trật tự nội vụ, vệ sinh, sắp xếp quân tư trang."),
                          QStringLiteral("CHATLUONG"));
    const int m4 = addMau(QStringLiteral("Trực ban, trực nhật"),
                          QStringLiteral("Tổ chức lực lượng trực ban, trực nhật theo phân công."),
                          QStringLiteral("XACNHAN"));
    const int m5 = addMau(QStringLiteral("Kiểm tra quản trị trang bị"),
                          QStringLiteral("Kiểm tra, thống kê, bảo quản quân trang, quân dụng."),
                          QStringLiteral("CHATLUONG"));
    addMau(QStringLiteral("Sinh hoạt chính trị"),
           QStringLiteral("Tổ chức sinh hoạt chính trị, quán triệt chỉ thị, nghị quyết."),
           QStringLiteral("CHATLUONG"));
    const int m7 = addMau(QStringLiteral("Vệ sinh khu vực"),
                          QStringLiteral("Vệ sinh khu vực giảng đường, sân bãi và khu sinh hoạt chung."),
                          QStringLiteral("XACNHAN"));

    // 2. LichDinhKy (6 lich, sua het loi ngay va ten don vi/mau tu anh mau)
    auto addLich = [this](int maMau, int maDonVi, int thu, QTime gb, QTime gk, QDate tu, std::optional<QDate> den, bool hd) -> int {
        Domain::LichDinhKy l;
        l.maLich = m_nextLichId++;
        l.maMau = maMau;
        l.maDonVi = maDonVi;
        l.thuTrongTuan = thu;
        l.gioBatDau = gb;
        l.gioKetThuc = gk;
        l.tuNgay = tu;
        l.denNgay = den;
        l.hoatDong = hd;
        m_lichDinhKys.push_back(l);
        return l.maLich;
    };

    const int l1 = addLich(m1, dvD1,   1, QTime(19, 0), QTime(20, 30), QDate(2026, 12, 1), QDate(2026, 12, 31), true);
    const int l2 = addLich(m2, dvC157, 2, QTime(16, 30), QTime(17, 30), QDate(2026, 12, 1), QDate(2026, 12, 31), true);
    const int l3 = addLich(m3, dvC158, 4, QTime(20, 0), QTime(21, 0),  QDate(2026, 12, 3), QDate(2026, 12, 31), true);
    const int l4 = addLich(m7, dvC159, 5, QTime(16, 30), QTime(17, 30), QDate(2026, 12, 4), QDate(2026, 12, 25), true);
    const int l5 = addLich(m4, dvC160, 6, QTime(8, 0),  QTime(10, 0),  QDate(2026, 12, 6), QDate(2026, 12, 27), true);
    const int l6 = addLich(m5, dvCCLC, 3, QTime(20, 0), QTime(21, 0),  QDate(2026, 12, 2), QDate(2026, 12, 30), true);
    Q_UNUSED(l5);
    Q_UNUSED(l6);

    // 3. KeHoach (7 ke hoach khop voi anh mau)
    auto addKH = [this](const QString &so, const QString &ten, const QString &nd, int dvLap, int nguoiLap,
                        QDateTime bd, QDateTime kt, QDateTime nhap) -> int {
        Domain::KeHoach k;
        k.maKeHoach = m_nextKeHoachId++;
        k.soKeHoach = so;
        k.tenKeHoach = ten;
        k.noiDung = nd;
        k.maDonViLap = dvLap;
        k.maNguoiLap = nguoiLap;
        k.batDau = bd;
        k.ketThuc = kt;
        k.nhapLuc = nhap;
        m_keHoachs.push_back(k);
        return k.maKeHoach;
    };

    const int kh1 = addKH(QStringLiteral("KH-12/001"), QStringLiteral("Kế hoạch công tác tháng 12/2026"),
                          QStringLiteral("Triển khai toàn diện nhiệm vụ quản lý, học tập, rèn luyện tháng 12/2026 của Tiểu đoàn 1."),
                          dvD1, tkKH,
                          QDateTime(QDate(2026, 12, 1), QTime(7, 0)), QDateTime(QDate(2026, 12, 31), QTime(17, 30)),
                          QDateTime(QDate(2026, 12, 1), QTime(8, 0)));
    const int kh2 = addKH(QStringLiteral("KH-12/002"), QStringLiteral("Kế hoạch sinh hoạt tuần 1 (30/11 - 06/12/2026)"),
                          QStringLiteral("Tổ chức sinh hoạt rút kinh nghiệm tuần đầu tháng 12 và phổ biến lịch công tác tuần tới."),
                          dvD1, tkKH,
                          QDateTime(QDate(2026, 11, 30), QTime(19, 0)), QDateTime(QDate(2026, 12, 6), QTime(21, 0)),
                          QDateTime(QDate(2026, 12, 1), QTime(8, 30)));
    const int kh3 = addKH(QStringLiteral("KH-12/003"), QStringLiteral("Kế hoạch vệ sinh doanh trại tháng 12/2026"),
                          QStringLiteral("Phân công các đại đội tổng dọn vệ sinh doanh trại, cảnh quan môi trường."),
                          dvD1, tkD1,
                          QDateTime(QDate(2026, 12, 1), QTime(7, 0)), QDateTime(QDate(2026, 12, 31), QTime(17, 0)),
                          QDateTime(QDate(2026, 12, 3), QTime(9, 0)));
    const int kh4 = addKH(QStringLiteral("KH-12/004"), QStringLiteral("Kế hoạch kiểm tra nội vụ tháng 12/2026"),
                          QStringLiteral("Kiểm tra trật tự nội vụ vệ sinh tại các phòng ở và giảng đường."),
                          dvD1, tkD1,
                          QDateTime(QDate(2026, 12, 1), QTime(7, 0)), QDateTime(QDate(2026, 12, 31), QTime(21, 0)),
                          QDateTime(QDate(2026, 12, 3), QTime(14, 0)));
    const int kh5 = addKH(QStringLiteral("KH-12/005"), QStringLiteral("Kế hoạch huấn luyện điều lệnh tuần 2"),
                          QStringLiteral("Huấn luyện điều lệnh đội ngũ cho các lớp chuyên ngành thuộc Đại đội 157."),
                          dvC157, tkC157,
                          QDateTime(QDate(2026, 12, 7), QTime(14, 0)), QDateTime(QDate(2026, 12, 13), QTime(17, 0)),
                          QDateTime(QDate(2026, 12, 5), QTime(10, 0)));
    const int kh6 = addKH(QStringLiteral("KH-12/006"), QStringLiteral("Kế hoạch trực ban, trực nhật tháng 12/2026"),
                          QStringLiteral("Bố trí lịch trực ban nội vụ Tiểu đoàn và trực nhật các Đại đội."),
                          dvD1, tkKH,
                          QDateTime(QDate(2026, 12, 1), QTime(6, 0)), QDateTime(QDate(2026, 12, 31), QTime(22, 0)),
                          QDateTime(QDate(2026, 12, 5), QTime(15, 0)));
    const int kh7 = addKH(QStringLiteral("KH-12/007"), QStringLiteral("Kế hoạch công tác thi đua, khen thưởng"),
                          QStringLiteral("Bình xét thi đua, khen thưởng tổng kết cuối học kỳ I năm học 2026-2027."),
                          dvD1, tkD1,
                          QDateTime(QDate(2026, 12, 10), QTime(8, 0)), QDateTime(QDate(2026, 12, 31), QTime(17, 0)),
                          QDateTime(QDate(2026, 12, 8), QTime(9, 0)));

    // 4. CongViec (bao gom ca 3 loai: KEHOACH, THUONGXUYEN, DOTXUAT)
    auto addCV = [this](const QString &so, std::optional<int> maKH, int dvQL, const QString &ten, const QString &nd,
                        const QString &loai, std::optional<int> maLich, std::optional<QDate> ngayLich,
                        const QString &cheDo, QDateTime bd, QDateTime kt, std::optional<QDateTime> phatSinh,
                        int nguoiNhap, QDateTime nhapLuc) -> int {
        Domain::CongViec c;
        c.maCongViec = m_nextCongViecId++;
        c.soCongViec = so;
        c.maKeHoach = maKH;
        c.maDonViQuanLy = dvQL;
        c.tenCongViec = ten;
        c.noiDung = nd;
        c.loai = loai;
        c.maLich = maLich;
        c.ngayLich = ngayLich;
        c.cheDoDanhGia = cheDo;
        c.batDau = bd;
        c.ketThuc = kt;
        c.phatSinhLuc = phatSinh;
        c.maNguoiNhap = nguoiNhap;
        c.nhapLuc = nhapLuc;
        m_congViecs.push_back(c);
        return c.maCongViec;
    };

    const int cv1 = addCV(QStringLiteral("CV-12/001"), kh2, dvD1,
                          QStringLiteral("Sinh hoạt tuần"),
                          QStringLiteral("Sinh hoạt giao ban đánh giá kết quả thực hiện nhiệm vụ tuần 1 tháng 12."),
                          QStringLiteral("KEHOACH"), std::nullopt, std::nullopt, QStringLiteral("CHATLUONG"),
                          QDateTime(QDate(2026, 11, 30), QTime(19, 0)), QDateTime(QDate(2026, 12, 6), QTime(20, 30)),
                          std::nullopt, tkKH, QDateTime(QDate(2026, 12, 1), QTime(8, 30)));

    const int cv2 = addCV(QStringLiteral("CV-12/002"), std::nullopt, dvC157,
                          QStringLiteral("Vệ sinh doanh trại (01/12/2026)"),
                          QStringLiteral("Tổng dọn vệ sinh khu vực ở, khuôn viên, hành lang, nhà ăn."),
                          QStringLiteral("THUONGXUYEN"), l2, QDate(2026, 12, 1), QStringLiteral("XACNHAN"),
                          QDateTime(QDate(2026, 12, 1), QTime(16, 30)), QDateTime(QDate(2026, 12, 1), QTime(17, 30)),
                          std::nullopt, tkD1, QDateTime(QDate(2026, 12, 1), QTime(9, 0)));

    addCV(QStringLiteral("CV-12/003"), kh3, dvC158,
          QStringLiteral("Kiểm tra nội vụ"),
          QStringLiteral("Kiểm tra nền nếp chính quy, sắp xếp nội vụ tại khu nhà ở Đại đội 158."),
          QStringLiteral("KEHOACH"), std::nullopt, std::nullopt, QStringLiteral("CHATLUONG"),
          QDateTime(QDate(2026, 12, 5), QTime(8, 0)), QDateTime(QDate(2026, 12, 5), QTime(11, 30)),
          std::nullopt, tkD1, QDateTime(QDate(2026, 12, 3), QTime(9, 15)));

    addCV(QStringLiteral("CV-12/004"), std::nullopt, dvC159,
          QStringLiteral("Vệ sinh khu vực (04/12/2026)"),
          QStringLiteral("Vệ sinh khu vực giảng đường, sân bãi và khu sinh hoạt chung."),
          QStringLiteral("THUONGXUYEN"), l4, QDate(2026, 12, 4), QStringLiteral("XACNHAN"),
          QDateTime(QDate(2026, 12, 4), QTime(16, 30)), QDateTime(QDate(2026, 12, 4), QTime(17, 30)),
          std::nullopt, tkD1, QDateTime(QDate(2026, 12, 4), QTime(8, 0)));

    const int cv5 = addCV(QStringLiteral("CV-12/005"), kh6, dvC160,
                          QStringLiteral("Trực ban, trực nhật tháng 12"),
                          QStringLiteral("Duy trì nghiêm chế độ trực ban, trực nhật bảo đảm an toàn đơn vị."),
                          QStringLiteral("KEHOACH"), std::nullopt, std::nullopt, QStringLiteral("XACNHAN"),
                          QDateTime(QDate(2026, 12, 6), QTime(7, 0)), QDateTime(QDate(2026, 12, 6), QTime(21, 0)),
                          std::nullopt, tkKH, QDateTime(QDate(2026, 12, 5), QTime(15, 20)));

    const int cv6 = addCV(QStringLiteral("CV-12/006"), kh1, dvCCLC,
                          QStringLiteral("Kiểm tra quản trị trang bị"),
                          QStringLiteral("Kiểm tra, rà soát sổ sách, quân trang, trang bị học tập Đại đội Chất lượng cao."),
                          QStringLiteral("KEHOACH"), std::nullopt, std::nullopt, QStringLiteral("CHATLUONG"),
                          QDateTime(QDate(2026, 12, 4), QTime(14, 0)), QDateTime(QDate(2026, 12, 4), QTime(17, 0)),
                          std::nullopt, tkKH, QDateTime(QDate(2026, 12, 1), QTime(10, 0)));

    addCV(QStringLiteral("CV-12/007"), kh7, dvD1,
          QStringLiteral("Sinh hoạt chính trị, tư tưởng"),
          QStringLiteral("Tổ chức sinh hoạt chính trị, tổng kết phong trào thi đua quyết thắng."),
          QStringLiteral("KEHOACH"), std::nullopt, std::nullopt, QStringLiteral("CHATLUONG"),
          QDateTime(QDate(2026, 12, 12), QTime(19, 0)), QDateTime(QDate(2026, 12, 12), QTime(21, 0)),
          std::nullopt, tkD1, QDateTime(QDate(2026, 12, 8), QTime(9, 30)));

    const int cv8 = addCV(QStringLiteral("CV-12/008"), std::nullopt, dvD1,
                          QStringLiteral("Bảo đảm phục vụ đoàn kiểm tra Học viện"),
                          QStringLiteral("Nhiệm vụ đột xuất đón và phục vụ đoàn công tác Học viện kiểm tra Tiểu đoàn."),
                          QStringLiteral("DOTXUAT"), std::nullopt, std::nullopt, QStringLiteral("CHATLUONG"),
                          QDateTime(QDate(2026, 12, 11), QTime(8, 0)), QDateTime(QDate(2026, 12, 11), QTime(11, 30)),
                          QDateTime(QDate(2026, 12, 9), QTime(15, 0)), tkD1, QDateTime(QDate(2026, 12, 9), QTime(15, 5)));

    const int cv9 = addCV(QStringLiteral("CV-12/009"), kh5, dvC157,
                          QStringLiteral("Luyện tập điều lệnh đội ngũ từng người"),
                          QStringLiteral("Tổ chức luyện tập điều lệnh đội ngũ theo phân đội."),
                          QStringLiteral("KEHOACH"), std::nullopt, std::nullopt, QStringLiteral("CHATLUONG"),
                          QDateTime(QDate(2026, 12, 8), QTime(14, 0)), QDateTime(QDate(2026, 12, 10), QTime(17, 0)),
                          std::nullopt, tkC157, QDateTime(QDate(2026, 12, 5), QTime(10, 30)));

    const int cv10 = addCV(QStringLiteral("CV-12/010"), std::nullopt, dvC160,
                           QStringLiteral("Khắc phục sự cố đường truyền phòng máy"),
                           QStringLiteral("Phối hợp kiểm tra, khôi phục đường truyền mạng học tập tại giảng đường."),
                           QStringLiteral("DOTXUAT"), std::nullopt, std::nullopt, QStringLiteral("XACNHAN"),
                           QDateTime(QDate(2026, 12, 10), QTime(13, 30)), QDateTime(QDate(2026, 12, 10), QTime(17, 0)),
                           QDateTime(QDate(2026, 12, 10), QTime(7, 15)), tkD1, QDateTime(QDate(2026, 12, 10), QTime(7, 20)));

    Q_UNUSED(l1);
    Q_UNUSED(l3);
    Q_UNUSED(kh4);
    Q_UNUSED(cv9);
    Q_UNUSED(cv10);

    // 5. HoSoDeXuat & LichSuDuyet (de co Du lieu Duyet / Dang trinh cho KH & CV DOTXUAT)
    auto addHoSo = [this](std::optional<int> kh, std::optional<int> cv, int nguoiTrinh, int dvNhanDau, QDateTime trinhLuc) -> qint64 {
        Domain::HoSoDeXuat hs;
        hs.maHoSo = m_nextHoSoId++;
        hs.maKeHoach = kh;
        hs.maCongViec = cv;
        hs.maNguoiTrinh = nguoiTrinh;
        hs.maDonViNhanDau = dvNhanDau;
        hs.trinhLuc = trinhLuc;
        m_hoSoDeXuats.push_back(hs);
        return hs.maHoSo;
    };

    auto addBuoc = [this](qint64 hs, int buoc, int nguoi, int dvXuLy, const QString &hd,
                          std::optional<int> dvNhan, QDateTime td, const QString &yk) {
        m_lichSuDuyets.push_back({hs, buoc, nguoi, dvXuLy, hd, dvNhan, td, yk});
    };

    // KH-12/001 -> Da phe duyet
    const qint64 hs1 = addHoSo(kh1, std::nullopt, tkKH, dvD1, QDateTime(QDate(2026, 12, 1), QTime(8, 15)));
    addBuoc(hs1, 1, tkD1, dvD1, QStringLiteral("TIEPNHAN"), std::nullopt, QDateTime(QDate(2026, 12, 1), QTime(8, 30)), QStringLiteral("Tiếp nhận kế hoạch công tác tháng 12/2026."));
    addBuoc(hs1, 2, tkD1, dvD1, QStringLiteral("DUYET"), std::nullopt, QDateTime(QDate(2026, 12, 1), QTime(9, 0)), QStringLiteral("Phê duyệt triển khai thực hiện trong toàn Tiểu đoàn."));

    // KH-12/002 -> Da phe duyet
    const qint64 hs2 = addHoSo(kh2, std::nullopt, tkKH, dvD1, QDateTime(QDate(2026, 12, 1), QTime(8, 45)));
    addBuoc(hs2, 1, tkD1, dvD1, QStringLiteral("TIEPNHAN"), std::nullopt, QDateTime(QDate(2026, 12, 1), QTime(8, 50)), QStringLiteral("Tiếp nhận hồ sơ."));
    addBuoc(hs2, 2, tkD1, dvD1, QStringLiteral("DUYET"), std::nullopt, QDateTime(QDate(2026, 12, 1), QTime(9, 10)), QStringLiteral("Đồng ý tổ chức sinh hoạt tuần."));

    // KH-12/003 -> Dang trinh (cho Tieu doan 1 xu ly)
    const qint64 hs3 = addHoSo(kh3, std::nullopt, tkD1, dvD1, QDateTime(QDate(2026, 12, 3), QTime(9, 30)));
    addBuoc(hs3, 1, tkD1, dvD1, QStringLiteral("TIEPNHAN"), std::nullopt, QDateTime(QDate(2026, 12, 3), QTime(10, 0)), QStringLiteral("Đang rà soát chỉ tiêu phân công các đại đội."));

    // KH-12/006 -> Da phe duyet
    const qint64 hs4 = addHoSo(kh6, std::nullopt, tkKH, dvD1, QDateTime(QDate(2026, 12, 5), QTime(15, 30)));
    addBuoc(hs4, 1, tkD1, dvD1, QStringLiteral("DUYET"), std::nullopt, QDateTime(QDate(2026, 12, 5), QTime(16, 0)), QStringLiteral("Phê duyệt lịch trực ban, trực nhật."));

    // KH-12/007 -> Dang trinh
    const qint64 hs5 = addHoSo(kh7, std::nullopt, tkD1, dvD1, QDateTime(QDate(2026, 12, 8), QTime(10, 0)));
    Q_UNUSED(hs5);

    // CV-12/008 (DOTXUAT) -> Da phe duyet
    const qint64 hs6 = addHoSo(std::nullopt, cv8, tkD1, dvD1, QDateTime(QDate(2026, 12, 9), QTime(15, 15)));
    addBuoc(hs6, 1, tkD1, dvD1, QStringLiteral("TIEPNHAN"), std::nullopt, QDateTime(QDate(2026, 12, 9), QTime(15, 20)), QStringLiteral("Tiếp nhận nhiệm vụ đột xuất."));
    addBuoc(hs6, 2, tkD1, dvD1, QStringLiteral("DUYET"), std::nullopt, QDateTime(QDate(2026, 12, 9), QTime(15, 30)), QStringLiteral("Phê duyệt triển khai khẩn."));

    // 6. PhanCongDonVi (cho cac cong viec da duyet / thuong xuyen)
    // CV-12/001 (kh2 da duyet)
    m_phanCongDonVis.push_back({cv1, dvD1, QStringLiteral("CHUTRI"), dvD1,
                                QStringLiteral("Chủ trì tổ chức sinh hoạt tuần chung toàn Tiểu đoàn."), 1,
                                QDateTime(QDate(2026, 12, 1), QTime(9, 15))});
    m_phanCongDonVis.push_back({cv1, dvC160, QStringLiteral("PHOIHOP"), dvD1,
                                QStringLiteral("Chuẩn bị hội trường, âm thanh và báo cáo sĩ số đại đội."), 6,
                                QDateTime(QDate(2026, 12, 1), QTime(9, 20))});

    // CV-12/002 (THUONGXUYEN)
    m_phanCongDonVis.push_back({cv2, dvC157, QStringLiteral("CHUTRI"), dvC157,
                                QStringLiteral("Tổ chức tổng dọn vệ sinh khu nhà ở và sân Đại đội 157."), 3,
                                QDateTime(QDate(2026, 12, 1), QTime(9, 10))});

    // CV-12/006 (kh1 da duyet)
    m_phanCongDonVis.push_back({cv6, dvCCLC, QStringLiteral("CHUTRI"), dvD1,
                                QStringLiteral("Chủ trì kiểm kê quân trang, trang bị học tập tại Đại đội Chất lượng cao."), 7,
                                QDateTime(QDate(2026, 12, 1), QTime(10, 30))});

    // CV-12/005 (kh6 da duyet)
    m_phanCongDonVis.push_back({cv5, dvC160, QStringLiteral("CHUTRI"), dvD1,
                                QStringLiteral("Tổ chức trực ban nội vụ theo ca trực quy định."), 6,
                                QDateTime(QDate(2026, 12, 5), QTime(16, 15))});

    // CV-12/008 (DOTXUAT da duyet)
    m_phanCongDonVis.push_back({cv8, dvC160, QStringLiteral("CHUTRI"), dvD1,
                                QStringLiteral("Chuẩn bị phòng họp, tài liệu và lực lượng đón đoàn kiểm tra."), 6,
                                QDateTime(QDate(2026, 12, 9), QTime(15, 45))});
    m_phanCongDonVis.push_back({cv8, dvC159, QStringLiteral("PHOIHOP"), dvC160,
                                QStringLiteral("Bảo đảm vệ sinh cảnh quan tuyến đường trục chính."), 5,
                                QDateTime(QDate(2026, 12, 9), QTime(16, 0))});

    // 7. ViecNho & PhanCongCaNhan & LichBan
    const auto *hv253 = findQuanNhan(8); // first cadet or lookup by SoHieu
    auto findQnId = [this](const QString &soHieu) -> int {
        for (const auto &q : m_quanNhans) {
            if (q.soHieu == soHieu) return q.maQuanNhan;
        }
        return 1;
    };
    const int qnHV001 = findQnId(QStringLiteral("HV-001"));
    const int qnHV002 = findQnId(QStringLiteral("HV-002"));
    const int qnHV253 = findQnId(QStringLiteral("HV-253"));
    const int qnHV254 = findQnId(QStringLiteral("HV-254"));
    const int qnHV255 = findQnId(QStringLiteral("HV-255"));
    const int qnHV271 = findQnId(QStringLiteral("HV-271"));
    Q_UNUSED(hv253);

    auto addVN = [this](int maCV, int maDV, std::optional<int> cha, const QString &ten, const QString &nd,
                        QDateTime bd, QDateTime kt, int nguoi) -> int {
        Domain::ViecNho v;
        v.maViecNho = m_nextViecNhoId++;
        v.maCongViec = maCV;
        v.maDonVi = maDV;
        v.maViecNhoCha = cha;
        v.tenViecNho = ten;
        v.noiDung = nd;
        v.batDau = bd;
        v.ketThuc = kt;
        v.maNguoiTao = nguoi;
        v.taoLuc = QDateTime(QDate(2026, 12, 9), QTime(16, 15));
        m_viecNhos.push_back(v);
        return v.maViecNho;
    };

    const int vn1 = addVN(cv8, dvC160, std::nullopt,
                          QStringLiteral("Chuẩn bị hội trường và trình chiếu"),
                          QStringLiteral("Kiểm tra máy chiếu, âm thanh, sắp xếp bàn ghế phòng họp Tiểu đoàn."),
                          QDateTime(QDate(2026, 12, 11), QTime(8, 0)), QDateTime(QDate(2026, 12, 11), QTime(9, 30)), tkD1);
    const int vn2 = addVN(cv8, dvC160, vn1,
                          QStringLiteral("Kiểm tra hệ thống âm thanh, micro"),
                          QStringLiteral("Thử mic không dây và chuẩn bị slide báo cáo Tiểu đoàn."),
                          QDateTime(QDate(2026, 12, 11), QTime(8, 0)), QDateTime(QDate(2026, 12, 11), QTime(8, 45)), tkD1);
    const int vn3 = addVN(cv2, dvC157, std::nullopt,
                          QStringLiteral("Tổng vệ sinh hành lang tầng 2"),
                          QStringLiteral("Quét dọn, lau chùi hành lang, cầu thang và khu vực sinh hoạt chung."),
                          QDateTime(QDate(2026, 12, 1), QTime(16, 30)), QDateTime(QDate(2026, 12, 1), QTime(17, 30)), tkC157);

    m_phanCongCaNhans.push_back({vn1, qnHV253, QDateTime(QDate(2026, 12, 9), QTime(16, 20))});
    m_phanCongCaNhans.push_back({vn2, qnHV254, QDateTime(QDate(2026, 12, 9), QTime(16, 25))});
    m_phanCongCaNhans.push_back({vn3, qnHV001, QDateTime(QDate(2026, 12, 1), QTime(14, 0))});
    m_phanCongCaNhans.push_back({vn3, qnHV002, QDateTime(QDate(2026, 12, 1), QTime(14, 0))});

    // LichBan mau de kiem thu canh bao CUNG / MEM
    m_lichBans.push_back({m_nextLichBanId++, qnHV255,
                          QDateTime(QDate(2026, 12, 11), QTime(8, 0)), QDateTime(QDate(2026, 12, 11), QTime(10, 0)),
                          QStringLiteral("CUNG"), QStringLiteral("Thi kết thúc học phần Xác suất thống kê tại giảng đường H1."),
                          tkD1, QDateTime(QDate(2026, 12, 8), QTime(10, 0))});
    m_lichBans.push_back({m_nextLichBanId++, qnHV271,
                          QDateTime(QDate(2026, 12, 11), QTime(8, 30)), QDateTime(QDate(2026, 12, 11), QTime(10, 30)),
                          QStringLiteral("MEM"), QStringLiteral("Tham gia tập huấn đội văn nghệ xung kích."),
                          tkD1, QDateTime(QDate(2026, 12, 9), QTime(11, 0))});

    // 8. BaoCaoTapThe, ThamGiaThucTe, DanhGiaTapThe, NhanXetCaNhan
    const qint64 bc1 = m_nextBaoCaoTTId++;
    m_baoCaoTapThes.push_back({bc1, cv1, dvD1, 1,
                               QDateTime(QDate(2026, 12, 6), QTime(20, 30)),
                               QStringLiteral("HOAN_THANH"), QString(),
                               QStringLiteral("Đã tổ chức sinh hoạt tuần nghiêm túc, đúng thành phần, quán triệt đầy đủ nhiệm vụ tuần mới."),
                               tkD1, QDateTime(QDate(2026, 12, 6), QTime(21, 0))});

    const qint64 bc2 = m_nextBaoCaoTTId++;
    m_baoCaoTapThes.push_back({bc2, cv2, dvC157, 1,
                               QDateTime(QDate(2026, 12, 1), QTime(17, 30)),
                               QStringLiteral("HOAN_THANH"), QString(),
                               QStringLiteral("Toàn Đại đội hoàn thành tổng dọn vệ sinh doanh trại sạch sẽ, gọn gàng."),
                               tkC157, QDateTime(QDate(2026, 12, 1), QTime(17, 45))});

    m_thamGiaThucTes.push_back({bc1, qnHV253, QStringLiteral("COMAT"), QString()});
    m_thamGiaThucTes.push_back({bc1, qnHV254, QStringLiteral("COMAT"), QString()});
    m_thamGiaThucTes.push_back({bc1, qnHV255, QStringLiteral("VANG"), QStringLiteral("Trực gác vọng gác C2 theo ca.")});

    m_nhanXetCaNhans.push_back({m_nextNhanXetCNId++, bc1, qnHV253, QStringLiteral("TICHCUC"),
                                QStringLiteral("Chuẩn bị nội dung báo cáo chu đáo, phát biểu xây dựng tốt."),
                                tkD1, QDateTime(QDate(2026, 12, 6), QTime(21, 15))});

    m_danhGiaTapThes.push_back({m_nextDanhGiaTTId++, bc1, dvD1, 1, true, 1, QString(),
                                QStringLiteral("Tổ chức chặt chẽ, bảo đảm chất lượng sinh hoạt."),
                                tkD1, QDateTime(QDate(2026, 12, 7), QTime(8, 30))});

    // 9. BaoCaoCaNhan & DanhGiaCaNhan
    const qint64 bccn1 = m_nextBaoCaoCNId++;
    m_baoCaoCaNhan.push_back({bccn1, vn3, qnHV001, 1, QStringLiteral("HOAN_THANH"), QString(),
                              QStringLiteral("Đã hoàn thành vệ sinh sạch sẽ hành lang tầng 2."),
                              QDateTime(QDate(2026, 12, 1), QTime(17, 25)), tkC157, QDateTime(QDate(2026, 12, 1), QTime(17, 35))});
    m_danhGiaCaNhan.push_back({m_nextDanhGiaCNId++, bccn1, dvC157, 1, true, std::nullopt, QString(),
                               QStringLiteral("Hoàn thành đúng thời gian quy định."),
                               tkC157, QDateTime(QDate(2026, 12, 1), QTime(18, 0))});

    // 10. LichSuSaoLuu & NhatKyThaoTac ban dau
    m_lichSuSaoLuus.push_back({m_nextSaoLuuId++, tkD1, QStringLiteral("FULL"),
                               QDateTime(QDate(2026, 12, 1), QTime(23, 0)),
                               QDateTime(QDate(2026, 12, 1), QTime(23, 12)),
                               true, QStringLiteral("D:/Backup/QLKeHoachCongTac_20261201_FULL.bak"),
                               QStringLiteral("SHA256:8B9E41D2C5F0")});
    m_lichSuSaoLuus.push_back({m_nextSaoLuuId++, tkD1, QStringLiteral("DIFF"),
                               QDateTime(QDate(2026, 12, 8), QTime(23, 0)),
                               QDateTime(QDate(2026, 12, 8), QTime(23, 3)),
                               true, QStringLiteral("D:/Backup/QLKeHoachCongTac_20261208_DIFF.bak"),
                               QStringLiteral("SHA256:4A71F0E3B118")});

    m_nhatKys.push_back({m_nextNhatKyId++, tkD1, QDateTime(QDate(2026, 12, 1), QTime(9, 0)),
                         QStringLiteral("DUYET"), QStringLiteral("HO_SO"), QString::number(hs1),
                         QStringLiteral("Phê duyệt Kế hoạch công tác tháng 12/2026")});
    m_nhatKys.push_back({m_nextNhatKyId++, tkD1, QDateTime(QDate(2026, 12, 9), QTime(15, 30)),
                         QStringLiteral("DUYET"), QStringLiteral("HO_SO"), QString::number(hs6),
                         QStringLiteral("Phê duyệt công việc đột xuất đón đoàn kiểm tra Học viện")});
}

// ============================================================================
// Session & Lookup Helpers
// ============================================================================

const Domain::TaiKhoan *MockRepository::currentTaiKhoan() const {
    return findTaiKhoan(m_currentTaiKhoanId);
}

const Domain::QuanNhan *MockRepository::currentQuanNhan() const {
    const auto *tk = currentTaiKhoan();
    return tk ? findQuanNhan(tk->maQuanNhan) : nullptr;
}

int MockRepository::currentDonViId() const {
    const auto *qn = currentQuanNhan();
    return qn ? donViHienTaiCuaQuanNhan(qn->maQuanNhan) : 0;
}

QString MockRepository::currentDisplayName() const {
    const auto *dv = findDonVi(currentDonViId());
    if (dv) {
        return dv->tenDonVi;
    }
    const auto *qn = currentQuanNhan();
    return qn ? qn->hoTen : QStringLiteral("Tiểu đoàn 1");
}

Domain::OpResult MockRepository::dangNhap(const QString &tenDangNhap, const QString &matKhau) {
    const QString user = tenDangNhap.trimmed();
    for (const auto &tk : m_taiKhoans) {
        if (tk.tenDangNhap.compare(user, Qt::CaseInsensitive) == 0) {
            if (tk.khoa) {
                return Domain::OpResult::fail(QStringLiteral("Tài khoản đã bị khóa."));
            }
            if (tk.matKhauBam != matKhau) {
                return Domain::OpResult::fail(QStringLiteral("Mật khẩu không chính xác."));
            }
            const auto *qn = findQuanNhan(tk.maQuanNhan);
            if (!qn || !qn->hoatDong) {
                return Domain::OpResult::fail(QStringLiteral("Quân nhân gắn với tài khoản đã ngừng hoạt động."));
            }
            m_currentTaiKhoanId = tk.maTaiKhoan;
            appendLog(QStringLiteral("DANG_NHAP"), QStringLiteral("TAI_KHOAN"), QString::number(tk.maTaiKhoan), tk.tenDangNhap);
            emit sessionChanged();
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đăng nhập thành công."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy tài khoản."));
}

Domain::OpResult MockRepository::chuyenTaiKhoan(int maTaiKhoan) {
    const auto *tk = findTaiKhoan(maTaiKhoan);
    if (!tk) return Domain::OpResult::fail(QStringLiteral("Tài khoản không tồn tại."));
    if (tk->khoa) return Domain::OpResult::fail(QStringLiteral("Tài khoản đang bị khóa."));
    m_currentTaiKhoanId = maTaiKhoan;
    appendLog(QStringLiteral("CHUYEN_PHIEN"), QStringLiteral("TAI_KHOAN"), QString::number(maTaiKhoan), tk->tenDangNhap);
    emit sessionChanged();
    emit dataChanged();
    return Domain::OpResult::success();
}

Domain::OpResult MockRepository::doiMatKhau(const QString &matKhauCu, const QString &matKhauMoi) {
    if (matKhauMoi.trimmed().size() < 4) {
        return Domain::OpResult::fail(QStringLiteral("Mật khẩu mới phải có ít nhất 4 ký tự."));
    }
    for (auto &tk : m_taiKhoans) {
        if (tk.maTaiKhoan == m_currentTaiKhoanId) {
            if (tk.matKhauBam != matKhauCu) {
                return Domain::OpResult::fail(QStringLiteral("Mật khẩu hiện tại không đúng."));
            }
            tk.matKhauBam = matKhauMoi;
            appendLog(QStringLiteral("DOI_MAT_KHAU"), QStringLiteral("TAI_KHOAN"), QString::number(tk.maTaiKhoan), tk.tenDangNhap);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã cập nhật mật khẩu thành công."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Tài khoản không hợp lệ."));
}

QList<int> MockRepository::layToTienDonVi(int maDonVi) const {
    QList<int> res;
    int cur = maDonVi;
    for (int depth = 0; depth < 32 && cur > 0; ++depth) {
        if (res.contains(cur)) break;
        res.push_back(cur);
        const auto *dv = findDonVi(cur);
        if (!dv || !dv->maDonViCha.has_value()) break;
        cur = *dv->maDonViCha;
    }
    return res;
}

QList<int> MockRepository::layConChauDonVi(int maDonVi, bool baoGomChinhNo) const {
    QList<int> res;
    if (baoGomChinhNo && findDonVi(maDonVi)) {
        res.push_back(maDonVi);
    }
    QList<int> queue = {maDonVi};
    int idx = 0;
    while (idx < queue.size()) {
        int parentId = queue[idx++];
        for (const auto &dv : m_donVis) {
            if (dv.maDonViCha.has_value() && *dv.maDonViCha == parentId && !res.contains(dv.maDonVi)) {
                res.push_back(dv.maDonVi);
                queue.push_back(dv.maDonVi);
            }
        }
    }
    return res;
}

int MockRepository::demQuanSoDonVi(int maDonVi, bool baoGomCapDuoi) const {
    const QList<int> scope = baoGomCapDuoi ? layConChauDonVi(maDonVi, true) : QList<int>{maDonVi};
    int count = 0;
    for (const auto &qt : m_quaTrinhDonVis) {
        if (!qt.denLuc.has_value() && scope.contains(qt.maDonVi)) {
            const auto *qn = findQuanNhan(qt.maQuanNhan);
            if (qn && qn->hoatDong) {
                ++count;
            }
        }
    }
    return count;
}

bool MockRepository::coQuyen(int maTaiKhoan, const QString &maChucNang, int maDonViTarget) const {
    const auto *tk = findTaiKhoan(maTaiKhoan);
    if (!tk || tk->khoa) return false;
    const auto *qn = findQuanNhan(tk->maQuanNhan);
    if (!qn || !qn->hoatDong) return false;

    const QList<int> ancestors = layToTienDonVi(maDonViTarget);
    for (int i = 0; i < ancestors.size(); ++i) {
        const int dvId = ancestors[i];
        const bool isSelf = (i == 0);
        for (const auto &cq : m_capQuyens) {
            if (cq.maTaiKhoan == maTaiKhoan && cq.maChucNang == maChucNang && cq.maDonViPhamVi == dvId) {
                if (isSelf || cq.baoGomCapDuoi) {
                    return true;
                }
            }
        }
    }
    return false;
}

const Domain::DonVi *MockRepository::findDonVi(int maDonVi) const {
    for (const auto &d : m_donVis) if (d.maDonVi == maDonVi) return &d;
    return nullptr;
}

const Domain::DonVi *MockRepository::findDonViByKyHieu(const QString &kyHieu) const {
    for (const auto &d : m_donVis) if (d.kyHieu.compare(kyHieu, Qt::CaseInsensitive) == 0) return &d;
    return nullptr;
}

const Domain::QuanNhan *MockRepository::findQuanNhan(int maQuanNhan) const {
    for (const auto &q : m_quanNhans) if (q.maQuanNhan == maQuanNhan) return &q;
    return nullptr;
}

const Domain::TaiKhoan *MockRepository::findTaiKhoan(int maTaiKhoan) const {
    for (const auto &t : m_taiKhoans) if (t.maTaiKhoan == maTaiKhoan) return &t;
    return nullptr;
}

const Domain::CapBac *MockRepository::findCapBac(int maCapBac) const {
    for (const auto &c : m_capBacs) if (c.maCapBac == maCapBac) return &c;
    return nullptr;
}

const Domain::ChucVu *MockRepository::findChucVu(int maChucVu) const {
    for (const auto &c : m_chucVus) if (c.maChucVu == maChucVu) return &c;
    return nullptr;
}

const Domain::MucDanhGia *MockRepository::findMucDanhGia(int maMuc) const {
    for (const auto &m : m_mucDanhGias) if (m.maMuc == maMuc) return &m;
    return nullptr;
}

const Domain::KeHoach *MockRepository::findKeHoach(int maKeHoach) const {
    for (const auto &k : m_keHoachs) if (k.maKeHoach == maKeHoach) return &k;
    return nullptr;
}

const Domain::MauCongViec *MockRepository::findMauCongViec(int maMau) const {
    for (const auto &m : m_mauCongViecs) if (m.maMau == maMau) return &m;
    return nullptr;
}

const Domain::LichDinhKy *MockRepository::findLichDinhKy(int maLich) const {
    for (const auto &l : m_lichDinhKys) if (l.maLich == maLich) return &l;
    return nullptr;
}

const Domain::CongViec *MockRepository::findCongViec(int maCongViec) const {
    for (const auto &c : m_congViecs) if (c.maCongViec == maCongViec) return &c;
    return nullptr;
}

const Domain::ViecNho *MockRepository::findViecNho(int maViecNho) const {
    for (const auto &v : m_viecNhos) if (v.maViecNho == maViecNho) return &v;
    return nullptr;
}

const Domain::HoSoDeXuat *MockRepository::findHoSoById(qint64 maHoSo) const {
    for (const auto &h : m_hoSoDeXuats) if (h.maHoSo == maHoSo) return &h;
    return nullptr;
}

const Domain::HoSoDeXuat *MockRepository::findHoSoForKeHoach(int maKeHoach) const {
    for (const auto &h : m_hoSoDeXuats) if (h.maKeHoach.has_value() && *h.maKeHoach == maKeHoach) return &h;
    return nullptr;
}

const Domain::HoSoDeXuat *MockRepository::findHoSoForCongViec(int maCongViec) const {
    for (const auto &h : m_hoSoDeXuats) if (h.maCongViec.has_value() && *h.maCongViec == maCongViec) return &h;
    return nullptr;
}

const Domain::HoSoDeXuat *MockRepository::findEffectiveHoSoForCongViec(int maCongViec) const {
    if (const auto *direct = findHoSoForCongViec(maCongViec)) return direct;
    const auto *cv = findCongViec(maCongViec);
    if (cv && cv->maKeHoach.has_value()) {
        return findHoSoForKeHoach(*cv->maKeHoach);
    }
    return nullptr;
}

const Domain::BaoCaoTapThe *MockRepository::findBaoCaoTapThe(qint64 maBaoCao) const {
    for (const auto &b : m_baoCaoTapThes) if (b.maBaoCao == maBaoCao) return &b;
    return nullptr;
}

const Domain::BaoCaoCaNhan *MockRepository::findBaoCaoCaNhan(qint64 maBaoCaoCaNhan) const {
    for (const auto &b : m_baoCaoCaNhan) if (b.maBaoCaoCaNhan == maBaoCaoCaNhan) return &b;
    return nullptr;
}

int MockRepository::donViHienTaiCuaQuanNhan(int maQuanNhan) const {
    for (const auto &qt : m_quaTrinhDonVis) {
        if (qt.maQuanNhan == maQuanNhan && !qt.denLuc.has_value()) {
            return qt.maDonVi;
        }
    }
    return 0;
}

QString MockRepository::tenDonViDayDu(int maDonVi) const {
    const auto *dv = findDonVi(maDonVi);
    if (!dv) return QString();
    if (dv->capDonVi == QStringLiteral("TIEUDOAN")) {
        return QStringLiteral("%1 (%2)").arg(dv->tenDonVi, dv->kyHieu);
    }
    return dv->tenDonVi;
}

QString MockRepository::tenNguoiDungTaiKhoan(int maTaiKhoan) const {
    const auto *tk = findTaiKhoan(maTaiKhoan);
    if (!tk) return QString();
    const auto *qn = findQuanNhan(tk->maQuanNhan);
    if (!qn) return tk->tenDangNhap;
    const auto *cv = findChucVu(qn->maChucVu);
    return cv ? QStringLiteral("%1 (%2)").arg(qn->hoTen, cv->tenChucVu) : qn->hoTen;
}

// ============================================================================
// Status & Query Helpers
// ============================================================================

Domain::TrangThaiHoSo MockRepository::trangThaiHoSoCuaHoSo(qint64 maHoSo) const {
    Domain::TrangThaiHoSo st;
    st.maHoSo = maHoSo;
    const auto *hs = findHoSoById(maHoSo);
    if (!hs) {
        st.hanhDongCuoi = QString();
        st.tenTrangThaiHienThi = QStringLiteral("Chưa trình");
        return st;
    }

    int lastBuoc = 0;
    int lastWaitUnit = hs->maDonViNhanDau;
    const Domain::LichSuDuyet *lastEntry = nullptr;
    for (const auto &ls : m_lichSuDuyets) {
        if (ls.maHoSo == maHoSo) {
            if (ls.hanhDong == QStringLiteral("CHUYEN") && ls.maDonViNhan.has_value()) {
                lastWaitUnit = *ls.maDonViNhan;
            }
            if (ls.soBuoc > lastBuoc) {
                lastBuoc = ls.soBuoc;
                lastEntry = &ls;
            }
        }
    }

    if (!lastEntry) {
        st.hanhDongCuoi = QStringLiteral("MOI");
        st.maDonViDangCho = hs->maDonViNhanDau;
        st.thoiDiem = hs->trinhLuc;
        st.tenTrangThaiHienThi = QStringLiteral("Đang trình");
        return st;
    }

    st.hanhDongCuoi = lastEntry->hanhDong;
    st.maDonViXuLy = lastEntry->maDonViXuLy;
    st.maDonViNhan = lastEntry->maDonViNhan;
    st.thoiDiem = lastEntry->thoiDiem;

    if (lastEntry->hanhDong == QStringLiteral("DUYET")) {
        st.maDonViDangCho = 0;
        st.tenTrangThaiHienThi = QStringLiteral("Đã phê duyệt");
    } else if (lastEntry->hanhDong == QStringLiteral("TUCHOI")) {
        st.maDonViDangCho = 0;
        st.tenTrangThaiHienThi = QStringLiteral("Từ chối");
    } else {
        st.maDonViDangCho = lastWaitUnit;
        st.tenTrangThaiHienThi = QStringLiteral("Đang trình");
    }
    return st;
}

Domain::TrangThaiHoSo MockRepository::trangThaiHoSoCuaKeHoach(int maKeHoach) const {
    const auto *hs = findHoSoForKeHoach(maKeHoach);
    if (!hs) {
        Domain::TrangThaiHoSo st;
        st.tenTrangThaiHienThi = QStringLiteral("Chưa trình");
        return st;
    }
    return trangThaiHoSoCuaHoSo(hs->maHoSo);
}

Domain::TrangThaiHoSo MockRepository::trangThaiHoSoCuaCongViec(int maCongViec) const {
    const auto *hs = findEffectiveHoSoForCongViec(maCongViec);
    if (!hs) {
        Domain::TrangThaiHoSo st;
        st.tenTrangThaiHienThi = QStringLiteral("Chưa trình");
        return st;
    }
    return trangThaiHoSoCuaHoSo(hs->maHoSo);
}

bool MockRepository::isKeHoachFrozen(int maKeHoach) const {
    return findHoSoForKeHoach(maKeHoach) != nullptr;
}

bool MockRepository::isCongViecFrozen(int maCongViec) const {
    return findEffectiveHoSoForCongViec(maCongViec) != nullptr;
}

bool MockRepository::isCongViecDuocPhanCong(int maCongViec) const {
    const auto *cv = findCongViec(maCongViec);
    if (!cv) return false;
    if (cv->loai == QStringLiteral("THUONGXUYEN")) {
        if (!cv->maLich.has_value()) return false;
        const auto *lich = findLichDinhKy(*cv->maLich);
        return lich && lich->hoatDong;
    }
    const auto st = trangThaiHoSoCuaCongViec(maCongViec);
    return st.hanhDongCuoi == QStringLiteral("DUYET");
}

QList<Domain::CongViec> MockRepository::congViecsCuaKeHoach(int maKeHoach) const {
    QList<Domain::CongViec> res;
    for (const auto &c : m_congViecs) {
        if (c.maKeHoach.has_value() && *c.maKeHoach == maKeHoach) res.push_back(c);
    }
    return res;
}

QList<Domain::PhanCongDonVi> MockRepository::phanCongCuaCongViec(int maCongViec) const {
    QList<Domain::PhanCongDonVi> res;
    for (const auto &p : m_phanCongDonVis) {
        if (p.maCongViec == maCongViec) res.push_back(p);
    }
    return res;
}

QList<Domain::ViecNho> MockRepository::viecNhoCuaCongViec(int maCongViec) const {
    QList<Domain::ViecNho> res;
    for (const auto &v : m_viecNhos) {
        if (v.maCongViec == maCongViec) res.push_back(v);
    }
    return res;
}

QList<Domain::PhanCongCaNhan> MockRepository::caNhanCuaViecNho(int maViecNho) const {
    QList<Domain::PhanCongCaNhan> res;
    for (const auto &p : m_phanCongCaNhans) {
        if (p.maViecNho == maViecNho) res.push_back(p);
    }
    return res;
}

QList<Domain::LichSuDuyet> MockRepository::lichSuCuaHoSo(qint64 maHoSo) const {
    QList<Domain::LichSuDuyet> res;
    for (const auto &l : m_lichSuDuyets) {
        if (l.maHoSo == maHoSo) res.push_back(l);
    }
    std::sort(res.begin(), res.end(), [](const Domain::LichSuDuyet &a, const Domain::LichSuDuyet &b) {
        return a.soBuoc < b.soBuoc;
    });
    return res;
}

QList<Domain::BaoCaoTapThe> MockRepository::baoCaoCuaCongViec(int maCongViec, int maDonVi) const {
    QList<Domain::BaoCaoTapThe> res;
    for (const auto &b : m_baoCaoTapThes) {
        if (b.maCongViec == maCongViec && (maDonVi == 0 || b.maDonVi == maDonVi)) {
            res.push_back(b);
        }
    }
    return res;
}

const Domain::BaoCaoTapThe *MockRepository::baoCaoTapTheMoiNhat(int maCongViec, int maDonVi) const {
    const Domain::BaoCaoTapThe *best = nullptr;
    for (const auto &b : m_baoCaoTapThes) {
        if (b.maCongViec == maCongViec && b.maDonVi == maDonVi) {
            if (!best || b.lanBaoCao > best->lanBaoCao) best = &b;
        }
    }
    return best;
}

const Domain::DanhGiaTapThe *MockRepository::danhGiaTapTheMoiNhat(qint64 maBaoCao) const {
    const Domain::DanhGiaTapThe *best = nullptr;
    for (const auto &d : m_danhGiaTapThes) {
        if (d.maBaoCao == maBaoCao) {
            if (!best || d.lanDanhGia > best->lanDanhGia) best = &d;
        }
    }
    return best;
}

const Domain::BaoCaoCaNhan *MockRepository::baoCaoCaNhanMoiNhat(int maViecNho, int maQuanNhan) const {
    const Domain::BaoCaoCaNhan *best = nullptr;
    for (const auto &b : m_baoCaoCaNhan) {
        if (b.maViecNho == maViecNho && b.maQuanNhan == maQuanNhan) {
            if (!best || b.lanBaoCao > best->lanBaoCao) best = &b;
        }
    }
    return best;
}

const Domain::DanhGiaCaNhan *MockRepository::danhGiaCaNhanMoiNhat(qint64 maBaoCaoCaNhan) const {
    const Domain::DanhGiaCaNhan *best = nullptr;
    for (const auto &d : m_danhGiaCaNhan) {
        if (d.maBaoCaoCaNhan == maBaoCaoCaNhan) {
            if (!best || d.lanDanhGia > best->lanDanhGia) best = &d;
        }
    }
    return best;
}

Domain::XungDotResult MockRepository::kiemTraXungDot(int maQuanNhan, const QDateTime &tu, const QDateTime &den, int excludeViecNhoId) const {
    if (!tu.isValid() || !den.isValid() || tu >= den) {
        return {QStringLiteral("KHONG_GHI_NHAN"), QString()};
    }

    for (const auto &lb : m_lichBans) {
        if (lb.maQuanNhan == maQuanNhan && lb.loaiBan == QStringLiteral("CUNG") && lb.batDau < den && tu < lb.ketThuc) {
            return {QStringLiteral("CUNG"), QStringLiteral("Lịch bận CỨNG: %1 (%2 - %3)")
                    .arg(lb.lyDo, lb.batDau.toString("dd/MM HH:mm"), lb.ketThuc.toString("dd/MM HH:mm"))};
        }
    }

    for (const auto &lb : m_lichBans) {
        if (lb.maQuanNhan == maQuanNhan && lb.loaiBan == QStringLiteral("MEM") && lb.batDau < den && tu < lb.ketThuc) {
            return {QStringLiteral("MEM"), QStringLiteral("Lịch bận MỀM: %1 (%2 - %3)")
                    .arg(lb.lyDo, lb.batDau.toString("dd/MM HH:mm"), lb.ketThuc.toString("dd/MM HH:mm"))};
        }
    }

    for (const auto &p : m_phanCongCaNhans) {
        if (p.maQuanNhan == maQuanNhan && p.maViecNho != excludeViecNhoId) {
            const auto *vn = findViecNho(p.maViecNho);
            if (vn && vn->batDau < den && tu < vn->ketThuc) {
                return {QStringLiteral("MEM"), QStringLiteral("Trùng việc nhỏ \"%1\" (%2 - %3)")
                        .arg(vn->tenViecNho, vn->batDau.toString("dd/MM HH:mm"), vn->ketThuc.toString("dd/MM HH:mm"))};
            }
        }
    }

    return {QStringLiteral("KHONG_GHI_NHAN"), QString()};
}

// ============================================================================
// Group 1 Mutations: KeHoach, CongViec, MauCongViec, LichDinhKy
// ============================================================================

QString MockRepository::nextSoKeHoach() const {
    return QStringLiteral("KH-12/%1").arg(m_nextKeHoachId, 3, 10, QLatin1Char('0'));
}

QString MockRepository::nextSoCongViec() const {
    return QStringLiteral("CV-12/%1").arg(m_nextCongViecId, 3, 10, QLatin1Char('0'));
}

Domain::OpResult MockRepository::themKeHoach(const Domain::KeHoach &kh, std::optional<QPair<int, int>> trienKhaiTu) {
    if (kh.soKeHoach.trimmed().isEmpty() || kh.tenKeHoach.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Số kế hoạch và tên kế hoạch không được để trống."));
    }
    if (kh.batDau >= kh.ketThuc) {
        return Domain::OpResult::fail(QStringLiteral("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc."));
    }
    for (const auto &k : m_keHoachs) {
        if (k.soKeHoach.compare(kh.soKeHoach.trimmed(), Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Số kế hoạch đã tồn tại."));
        }
    }
    if (trienKhaiTu.has_value()) {
        if (trienKhaiTu->second != kh.maDonViLap) {
            return Domain::OpResult::fail(QStringLiteral("Đơn vị lập kế hoạch triển khai phải trùng với đơn vị nhận phân công."));
        }
    }

    Domain::KeHoach item = kh;
    item.maKeHoach = m_nextKeHoachId++;
    item.soKeHoach = item.soKeHoach.trimmed();
    item.tenKeHoach = item.tenKeHoach.trimmed();
    item.maNguoiLap = m_currentTaiKhoanId;
    item.nhapLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_keHoachs.push_back(item);

    if (trienKhaiTu.has_value()) {
        m_trienKhais.push_back({item.maKeHoach, trienKhaiTu->first, trienKhaiTu->second});
    }

    appendLog(QStringLiteral("THEM_KE_HOACH"), QStringLiteral("KE_HOACH"), QString::number(item.maKeHoach), item.soKeHoach);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã lập kế hoạch thành công."), item.maKeHoach);
}

Domain::OpResult MockRepository::suaKeHoach(const Domain::KeHoach &kh) {
    if (isKeHoachFrozen(kh.maKeHoach)) {
        return Domain::OpResult::fail(QStringLiteral("Kế hoạch đã trình hồ sơ, không được phép sửa hoặc xóa."));
    }
    if (kh.soKeHoach.trimmed().isEmpty() || kh.tenKeHoach.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Số kế hoạch và tên kế hoạch không được để trống."));
    }
    if (kh.batDau >= kh.ketThuc) {
        return Domain::OpResult::fail(QStringLiteral("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc."));
    }
    for (const auto &k : m_keHoachs) {
        if (k.maKeHoach != kh.maKeHoach && k.soKeHoach.compare(kh.soKeHoach.trimmed(), Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Số kế hoạch đã tồn tại."));
        }
    }
    for (auto &k : m_keHoachs) {
        if (k.maKeHoach == kh.maKeHoach) {
            k.soKeHoach = kh.soKeHoach.trimmed();
            k.tenKeHoach = kh.tenKeHoach.trimmed();
            k.noiDung = kh.noiDung;
            k.maDonViLap = kh.maDonViLap;
            k.batDau = kh.batDau;
            k.ketThuc = kh.ketThuc;
            appendLog(QStringLiteral("SUA_KE_HOACH"), QStringLiteral("KE_HOACH"), QString::number(k.maKeHoach), k.soKeHoach);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã cập nhật kế hoạch."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy kế hoạch."));
}

Domain::OpResult MockRepository::xoaKeHoach(int maKeHoach) {
    if (isKeHoachFrozen(maKeHoach)) {
        return Domain::OpResult::fail(QStringLiteral("Kế hoạch đã trình hồ sơ, không được phép sửa hoặc xóa."));
    }
    if (!congViecsCuaKeHoach(maKeHoach).isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Kế hoạch đang chứa công việc con. Vui lòng xóa công việc trước."));
    }
    for (int i = 0; i < m_keHoachs.size(); ++i) {
        if (m_keHoachs[i].maKeHoach == maKeHoach) {
            const QString so = m_keHoachs[i].soKeHoach;
            m_keHoachs.removeAt(i);
            for (int t = m_trienKhais.size() - 1; t >= 0; --t) {
                if (m_trienKhais[t].maKeHoach == maKeHoach) m_trienKhais.removeAt(t);
            }
            appendLog(QStringLiteral("XOA_KE_HOACH"), QStringLiteral("KE_HOACH"), QString::number(maKeHoach), so);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã xóa kế hoạch."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy kế hoạch."));
}

Domain::OpResult MockRepository::themCongViec(const Domain::CongViec &cv) {
    if (cv.soCongViec.trimmed().isEmpty() || cv.tenCongViec.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Số công việc và tên công việc không được để trống."));
    }
    if (cv.batDau >= cv.ketThuc) {
        return Domain::OpResult::fail(QStringLiteral("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc."));
    }
    if (cv.cheDoDanhGia != QStringLiteral("XACNHAN") && cv.cheDoDanhGia != QStringLiteral("CHATLUONG")) {
        return Domain::OpResult::fail(QStringLiteral("Chế độ đánh giá không hợp lệ."));
    }
    for (const auto &c : m_congViecs) {
        if (c.soCongViec.compare(cv.soCongViec.trimmed(), Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Số công việc đã tồn tại."));
        }
    }

    Domain::CongViec item = cv;
    item.soCongViec = item.soCongViec.trimmed();
    item.tenCongViec = item.tenCongViec.trimmed();

    if (item.loai == QStringLiteral("KEHOACH")) {
        if (!item.maKeHoach.has_value() || !findKeHoach(*item.maKeHoach)) {
            return Domain::OpResult::fail(QStringLiteral("Công việc theo kế hoạch phải chọn kế hoạch hợp lệ."));
        }
        if (isKeHoachFrozen(*item.maKeHoach)) {
            return Domain::OpResult::fail(QStringLiteral("Không được thêm công việc vào kế hoạch đã trình hồ sơ."));
        }
        item.maLich = std::nullopt;
        item.ngayLich = std::nullopt;
        item.phatSinhLuc = std::nullopt;
    } else if (item.loai == QStringLiteral("DOTXUAT")) {
        item.maKeHoach = std::nullopt;
        item.maLich = std::nullopt;
        item.ngayLich = std::nullopt;
        if (!item.phatSinhLuc.has_value()) {
            item.phatSinhLuc = QDateTime(m_systemDate, QTime::currentTime());
        }
    } else if (item.loai == QStringLiteral("THUONGXUYEN")) {
        if (!item.maLich.has_value() || !item.ngayLich.has_value()) {
            return Domain::OpResult::fail(QStringLiteral("Công việc thường xuyên phải gắn với lịch định kỳ và ngày lịch."));
        }
        item.maKeHoach = std::nullopt;
        item.phatSinhLuc = std::nullopt;
    } else {
        return Domain::OpResult::fail(QStringLiteral("Loại công việc không hợp lệ."));
    }

    item.maCongViec = m_nextCongViecId++;
    item.maNguoiNhap = m_currentTaiKhoanId;
    item.nhapLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_congViecs.push_back(item);

    appendLog(QStringLiteral("THEM_CONG_VIEC"), QStringLiteral("CONG_VIEC"), QString::number(item.maCongViec), item.soCongViec);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã thêm công việc mới."), item.maCongViec);
}

Domain::OpResult MockRepository::suaCongViec(const Domain::CongViec &cv) {
    if (isCongViecFrozen(cv.maCongViec)) {
        return Domain::OpResult::fail(QStringLiteral("Công việc thuộc nội dung đã trình hồ sơ, không được sửa/xóa."));
    }
    if (cv.soCongViec.trimmed().isEmpty() || cv.tenCongViec.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Số công việc và tên công việc không được để trống."));
    }
    if (cv.batDau >= cv.ketThuc) {
        return Domain::OpResult::fail(QStringLiteral("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc."));
    }
    if (cv.loai == QStringLiteral("KEHOACH") && (!cv.maKeHoach.has_value() || isKeHoachFrozen(*cv.maKeHoach))) {
        return Domain::OpResult::fail(QStringLiteral("Kế hoạch được chọn không hợp lệ hoặc đã trình hồ sơ."));
    }
    for (const auto &c : m_congViecs) {
        if (c.maCongViec != cv.maCongViec && c.soCongViec.compare(cv.soCongViec.trimmed(), Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Số công việc đã tồn tại."));
        }
    }
    for (auto &c : m_congViecs) {
        if (c.maCongViec == cv.maCongViec) {
            c.soCongViec = cv.soCongViec.trimmed();
            c.tenCongViec = cv.tenCongViec.trimmed();
            c.noiDung = cv.noiDung;
            c.maDonViQuanLy = cv.maDonViQuanLy;
            c.cheDoDanhGia = cv.cheDoDanhGia;
            c.batDau = cv.batDau;
            c.ketThuc = cv.ketThuc;
            if (c.loai == QStringLiteral("KEHOACH")) c.maKeHoach = cv.maKeHoach;
            appendLog(QStringLiteral("SUA_CONG_VIEC"), QStringLiteral("CONG_VIEC"), QString::number(c.maCongViec), c.soCongViec);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã cập nhật công việc."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy công việc."));
}

Domain::OpResult MockRepository::xoaCongViec(int maCongViec) {
    if (isCongViecFrozen(maCongViec)) {
        return Domain::OpResult::fail(QStringLiteral("Công việc thuộc nội dung đã trình hồ sơ, không được sửa/xóa."));
    }
    if (!phanCongCuaCongViec(maCongViec).isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Công việc đã có phân công đơn vị, không thể xóa."));
    }
    for (int i = 0; i < m_congViecs.size(); ++i) {
        if (m_congViecs[i].maCongViec == maCongViec) {
            const QString so = m_congViecs[i].soCongViec;
            m_congViecs.removeAt(i);
            appendLog(QStringLiteral("XOA_CONG_VIEC"), QStringLiteral("CONG_VIEC"), QString::number(maCongViec), so);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã xóa công việc."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy công việc."));
}

Domain::OpResult MockRepository::themMauCongViec(const Domain::MauCongViec &mau) {
    if (mau.tenMau.trimmed().isEmpty() || mau.noiDungMau.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Tên mẫu và nội dung mẫu không được để trống."));
    }
    if (mau.cheDoDanhGia != QStringLiteral("XACNHAN") && mau.cheDoDanhGia != QStringLiteral("CHATLUONG")) {
        return Domain::OpResult::fail(QStringLiteral("Mỗi mẫu công việc chỉ thuộc một chế độ đánh giá (Xác nhận hoặc Chất lượng)."));
    }
    Domain::MauCongViec item = mau;
    item.maMau = m_nextMauId++;
    item.tenMau = item.tenMau.trimmed();
    item.noiDungMau = item.noiDungMau.trimmed();
    m_mauCongViecs.push_back(item);
    appendLog(QStringLiteral("THEM_MAU"), QStringLiteral("MAU_CONG_VIEC"), QString::number(item.maMau), item.tenMau);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã thêm mẫu công việc mới."), item.maMau);
}

Domain::OpResult MockRepository::suaMauCongViec(const Domain::MauCongViec &mau) {
    if (mau.tenMau.trimmed().isEmpty() || mau.noiDungMau.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Tên mẫu và nội dung mẫu không được để trống."));
    }
    if (mau.cheDoDanhGia != QStringLiteral("XACNHAN") && mau.cheDoDanhGia != QStringLiteral("CHATLUONG")) {
        return Domain::OpResult::fail(QStringLiteral("Chế độ đánh giá phải là Xác nhận hoặc Chất lượng."));
    }
    for (auto &m : m_mauCongViecs) {
        if (m.maMau == mau.maMau) {
            m.tenMau = mau.tenMau.trimmed();
            m.noiDungMau = mau.noiDungMau.trimmed();
            m.cheDoDanhGia = mau.cheDoDanhGia;
            appendLog(QStringLiteral("SUA_MAU"), QStringLiteral("MAU_CONG_VIEC"), QString::number(m.maMau), m.tenMau);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã cập nhật mẫu công việc."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy mẫu công việc."));
}

Domain::OpResult MockRepository::xoaMauCongViec(int maMau) {
    for (const auto &l : m_lichDinhKys) {
        if (l.maMau == maMau) {
            return Domain::OpResult::fail(QStringLiteral("Mẫu công việc đang được sử dụng trong Lịch định kỳ, không thể xóa."));
        }
    }
    for (int i = 0; i < m_mauCongViecs.size(); ++i) {
        if (m_mauCongViecs[i].maMau == maMau) {
            const QString ten = m_mauCongViecs[i].tenMau;
            m_mauCongViecs.removeAt(i);
            appendLog(QStringLiteral("XOA_MAU"), QStringLiteral("MAU_CONG_VIEC"), QString::number(maMau), ten);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã xóa mẫu công việc."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy mẫu công việc."));
}

Domain::OpResult MockRepository::themLichDinhKy(const Domain::LichDinhKy &lich) {
    if (!findMauCongViec(lich.maMau) || !findDonVi(lich.maDonVi)) {
        return Domain::OpResult::fail(QStringLiteral("Mẫu công việc hoặc đơn vị không hợp lệ."));
    }
    if (lich.thuTrongTuan < 1 || lich.thuTrongTuan > 7) {
        return Domain::OpResult::fail(QStringLiteral("Thứ trong tuần phải từ Thứ Hai (1) đến Chủ Nhật (7)."));
    }
    if (lich.gioBatDau >= lich.gioKetThuc) {
        return Domain::OpResult::fail(QStringLiteral("Giờ bắt đầu phải nhỏ hơn giờ kết thúc."));
    }
    if (lich.denNgay.has_value() && lich.tuNgay > *lich.denNgay) {
        return Domain::OpResult::fail(QStringLiteral("Từ ngày không được lớn hơn Đến ngày."));
    }
    for (const auto &ex : m_lichDinhKys) {
        if (ex.maMau == lich.maMau && ex.maDonVi == lich.maDonVi &&
            ex.thuTrongTuan == lich.thuTrongTuan && ex.gioBatDau == lich.gioBatDau &&
            ex.tuNgay == lich.tuNgay) {
            return Domain::OpResult::fail(QStringLiteral("Đã tồn tại lịch định kỳ trùng mẫu, đơn vị, thứ, giờ và ngày bắt đầu."));
        }
    }
    Domain::LichDinhKy item = lich;
    item.maLich = m_nextLichId++;
    m_lichDinhKys.push_back(item);
    appendLog(QStringLiteral("THEM_LICH"), QStringLiteral("LICH_DINH_KY"), QString::number(item.maLich),
              QStringLiteral("DV=%1 | Thu=%2").arg(item.maDonVi).arg(item.thuTrongTuan));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã thêm lịch định kỳ."), item.maLich);
}

Domain::OpResult MockRepository::suaLichDinhKy(const Domain::LichDinhKy &lich) {
    if (lich.gioBatDau >= lich.gioKetThuc) {
        return Domain::OpResult::fail(QStringLiteral("Giờ bắt đầu phải nhỏ hơn giờ kết thúc."));
    }
    if (lich.denNgay.has_value() && lich.tuNgay > *lich.denNgay) {
        return Domain::OpResult::fail(QStringLiteral("Từ ngày không được lớn hơn Đến ngày."));
    }
    for (const auto &ex : m_lichDinhKys) {
        if (ex.maLich != lich.maLich && ex.maMau == lich.maMau && ex.maDonVi == lich.maDonVi &&
            ex.thuTrongTuan == lich.thuTrongTuan && ex.gioBatDau == lich.gioBatDau && ex.tuNgay == lich.tuNgay) {
            return Domain::OpResult::fail(QStringLiteral("Trùng thông số lịch định kỳ hiện có."));
        }
    }
    for (auto &l : m_lichDinhKys) {
        if (l.maLich == lich.maLich) {
            l.maMau = lich.maMau;
            l.maDonVi = lich.maDonVi;
            l.thuTrongTuan = lich.thuTrongTuan;
            l.gioBatDau = lich.gioBatDau;
            l.gioKetThuc = lich.gioKetThuc;
            l.tuNgay = lich.tuNgay;
            l.denNgay = lich.denNgay;
            l.hoatDong = lich.hoatDong;
            appendLog(QStringLiteral("SUA_LICH"), QStringLiteral("LICH_DINH_KY"), QString::number(l.maLich), QStringLiteral("Cập nhật lịch"));
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã cập nhật lịch định kỳ."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy lịch định kỳ."));
}

Domain::OpResult MockRepository::daoTrangThaiLichDinhKy(int maLich) {
    for (auto &l : m_lichDinhKys) {
        if (l.maLich == maLich) {
            l.hoatDong = !l.hoatDong;
            appendLog(QStringLiteral("TRANG_THAI_LICH"), QStringLiteral("LICH_DINH_KY"), QString::number(maLich),
                      l.hoatDong ? QStringLiteral("Đang hoạt động") : QStringLiteral("Ngừng hoạt động"));
            emit dataChanged();
            return Domain::OpResult::success();
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy lịch định kỳ."));
}

Domain::OpResult MockRepository::sinhCongViecDinhKy(const QDate &tuNgay, const QDate &denNgay,
                                                   std::optional<int> maDonVi, bool tuDongGiaoDonVi,
                                                   int &soViecTaoRaOut) {
    soViecTaoRaOut = 0;
    if (!tuNgay.isValid() || !denNgay.isValid() || tuNgay > denNgay) {
        return Domain::OpResult::fail(QStringLiteral("Khoảng ngày sinh lịch định kỳ không hợp lệ (Từ ngày phải <= Đến ngày)."));
    }
    if (tuNgay.daysTo(denNgay) > 366) {
        return Domain::OpResult::fail(QStringLiteral("Chỉ cho phép sinh lịch tối đa 366 ngày mỗi lần."));
    }

    if (maDonVi.has_value() && !coQuyen(m_currentTaiKhoanId, QStringLiteral("SINH_LICH_DINH_KY"), *maDonVi)) {
        return Domain::OpResult::fail(QStringLiteral("Tài khoản hiện tại không có quyền sinh lịch định kỳ cho đơn vị này."));
    }

    int count = 0;
    for (QDate d = tuNgay; d <= denNgay; d = d.addDays(1)) {
        const int thuISO = d.dayOfWeek(); // Qt 1=Mon..7=Sun
        for (const auto &l : m_lichDinhKys) {
            if (!l.hoatDong) continue;
            if (maDonVi.has_value() && l.maDonVi != *maDonVi) continue;
            if (!coQuyen(m_currentTaiKhoanId, QStringLiteral("SINH_LICH_DINH_KY"), l.maDonVi)) continue;

            const auto *dv = findDonVi(l.maDonVi);
            const auto *mau = findMauCongViec(l.maMau);
            if (!dv || !dv->hoatDong || !mau) continue;
            if (l.thuTrongTuan != thuISO) continue;
            if (d < l.tuNgay || (l.denNgay.has_value() && d > *l.denNgay)) continue;

            bool exists = false;
            for (const auto &c : m_congViecs) {
                if (c.maLich.has_value() && *c.maLich == l.maLich && c.ngayLich.has_value() && *c.ngayLich == d) {
                    exists = true;
                    break;
                }
            }
            if (exists) continue;

            Domain::CongViec cv;
            cv.maCongViec = m_nextCongViecId++;
            cv.soCongViec = QStringLiteral("TX-%1-%2").arg(l.maLich).arg(d.toString(QStringLiteral("yyyyMMdd")));
            // Guarantee unique SoCongViec if collided
            int suffix = 1;
            QString baseSo = cv.soCongViec;
            while (std::any_of(m_congViecs.cbegin(), m_congViecs.cend(),
                               [&cv](const Domain::CongViec &e) { return e.soCongViec == cv.soCongViec; })) {
                cv.soCongViec = QStringLiteral("%1-%2").arg(baseSo).arg(++suffix);
            }
            cv.maKeHoach = std::nullopt;
            cv.maDonViQuanLy = l.maDonVi;
            cv.tenCongViec = QStringLiteral("%1 (%2)").arg(mau->tenMau, d.toString(QStringLiteral("dd/MM/yyyy")));
            cv.noiDung = mau->noiDungMau;
            cv.loai = QStringLiteral("THUONGXUYEN");
            cv.maLich = l.maLich;
            cv.ngayLich = d;
            cv.cheDoDanhGia = mau->cheDoDanhGia;
            cv.batDau = QDateTime(d, l.gioBatDau);
            cv.ketThuc = QDateTime(d, l.gioKetThuc);
            cv.phatSinhLuc = std::nullopt;
            cv.maNguoiNhap = m_currentTaiKhoanId;
            cv.nhapLuc = QDateTime(m_systemDate, QTime::currentTime());
            m_congViecs.push_back(cv);

            if (tuDongGiaoDonVi) {
                m_phanCongDonVis.push_back({cv.maCongViec, l.maDonVi, QStringLiteral("CHUTRI"),
                                            l.maDonVi, cv.noiDung, std::nullopt, cv.nhapLuc});
            }
            ++count;
        }
    }

    soViecTaoRaOut = count;
    appendLog(QStringLiteral("SINH_LICH"), QStringLiteral("LICH_DINH_KY"),
              maDonVi.has_value() ? QString::number(*maDonVi) : QStringLiteral("TAT_CA"),
              QStringLiteral("%1..%2 | Số việc tạo ra: %3")
              .arg(tuNgay.toString("dd/MM/yyyy"), denNgay.toString("dd/MM/yyyy")).arg(count));
    if (count > 0) emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã sinh %1 công việc thường xuyên.").arg(count));
}

// ============================================================================
// Group 2 & 3 Mutations: Phan cong & Ho so duyet
// ============================================================================

Domain::OpResult MockRepository::phanCongDonVi(int maCongViec, int maDonVi, const QString &vaiTro,
                                               const QString &noiDungPhanViec, std::optional<int> maNguoiPhuTrach,
                                               std::optional<int> maDonViGiao) {
    const auto *cv = findCongViec(maCongViec);
    if (!cv) return Domain::OpResult::fail(QStringLiteral("Công việc không tồn tại."));
    if (vaiTro != QStringLiteral("CHUTRI") && vaiTro != QStringLiteral("PHOIHOP")) {
        return Domain::OpResult::fail(QStringLiteral("Vai trò phân công đơn vị không hợp lệ."));
    }
    if (noiDungPhanViec.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Bắt buộc phải nhập nội dung phân việc cho đơn vị nhận."));
    }
    if (!isCongViecDuocPhanCong(maCongViec)) {
        return Domain::OpResult::fail(QStringLiteral("Chỉ được phân công công việc đã được phê duyệt hoặc lịch thường xuyên đang hoạt động."));
    }
    const auto *dv = findDonVi(maDonVi);
    if (!dv || !dv->hoatDong) {
        return Domain::OpResult::fail(QStringLiteral("Đơn vị nhận phân công không tồn tại hoặc đã ngừng hoạt động."));
    }
    for (const auto &p : m_phanCongDonVis) {
        if (p.maCongViec == maCongViec && p.maDonVi == maDonVi) {
            return Domain::OpResult::fail(QStringLiteral("Đơn vị này đã được phân công trong công việc."));
        }
    }

    int maDVChuTri = 0;
    for (const auto &p : m_phanCongDonVis) {
        if (p.maCongViec == maCongViec && p.vaiTro == QStringLiteral("CHUTRI")) {
            maDVChuTri = p.maDonVi;
            break;
        }
    }
    if (vaiTro == QStringLiteral("CHUTRI") && maDVChuTri > 0) {
        return Domain::OpResult::fail(QStringLiteral("Mỗi công việc chỉ được có đúng 1 đơn vị CHỦ TRÌ."));
    }
    if (vaiTro == QStringLiteral("PHOIHOP") && maDVChuTri == 0) {
        return Domain::OpResult::fail(QStringLiteral("Phải giao đúng 1 đơn vị CHỦ TRÌ trước khi giao các đơn vị PHỐI HỢP."));
    }

    if (vaiTro == QStringLiteral("CHUTRI")) {
        if (!coQuyen(m_currentTaiKhoanId, QStringLiteral("PHAN_CONG"), cv->maDonViQuanLy)) {
            return Domain::OpResult::fail(QStringLiteral("Không có quyền giao đơn vị CHỦ TRÌ cho công việc này."));
        }
    } else {
        const bool okQL = coQuyen(m_currentTaiKhoanId, QStringLiteral("PHAN_CONG"), cv->maDonViQuanLy);
        const bool okCT = coQuyen(m_currentTaiKhoanId, QStringLiteral("PHAN_CONG"), maDVChuTri);
        if (!okQL && !okCT) {
            return Domain::OpResult::fail(QStringLiteral("Chỉ đơn vị CHỦ TRÌ hoặc cấp quản lý mới được giao đơn vị PHỐI HỢP."));
        }
    }

    const int dvGiao = maDonViGiao.value_or(vaiTro == QStringLiteral("CHUTRI") ? cv->maDonViQuanLy : maDVChuTri);

    Domain::PhanCongDonVi pc;
    pc.maCongViec = maCongViec;
    pc.maDonVi = maDonVi;
    pc.vaiTro = vaiTro;
    pc.maDonViGiao = dvGiao;
    pc.noiDungPhanViec = noiDungPhanViec.trimmed();
    pc.maNguoiPhuTrach = maNguoiPhuTrach;
    pc.giaoLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_phanCongDonVis.push_back(pc);

    appendLog(QStringLiteral("PHAN_CONG_DV"), QStringLiteral("PHAN_CONG_DON_VI"),
              QStringLiteral("%1:%2").arg(maCongViec).arg(maDonVi),
              QStringLiteral("%1 | Giao bởi %2").arg(vaiTro, tenDonViDayDu(dvGiao)));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã phân công đơn vị thành công."));
}

Domain::OpResult MockRepository::suaPhanCongDonVi(int maCongViec, int maDonVi, const QString &noiDungPhanViec,
                                                  std::optional<int> maNguoiPhuTrach) {
    if (noiDungPhanViec.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Nội dung phân việc không được để trống."));
    }
    for (auto &p : m_phanCongDonVis) {
        if (p.maCongViec == maCongViec && p.maDonVi == maDonVi) {
            p.noiDungPhanViec = noiDungPhanViec.trimmed();
            p.maNguoiPhuTrach = maNguoiPhuTrach;
            appendLog(QStringLiteral("SUA_PHAN_CONG_DV"), QStringLiteral("PHAN_CONG_DON_VI"),
                      QStringLiteral("%1:%2").arg(maCongViec).arg(maDonVi), p.noiDungPhanViec);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã cập nhật nội dung phân công."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy bản ghi phân công đơn vị."));
}

Domain::OpResult MockRepository::xoaPhanCongDonVi(int maCongViec, int maDonVi) {
    for (const auto &v : m_viecNhos) {
        if (v.maCongViec == maCongViec && v.maDonVi == maDonVi) {
            return Domain::OpResult::fail(QStringLiteral("Đơn vị đã chia việc nhỏ trong phân công này, không thể xóa."));
        }
    }
    for (const auto &b : m_baoCaoTapThes) {
        if (b.maCongViec == maCongViec && b.maDonVi == maDonVi) {
            return Domain::OpResult::fail(QStringLiteral("Đơn vị đã nộp báo cáo tập thể cho công việc này, không thể xóa."));
        }
    }
    for (int i = 0; i < m_phanCongDonVis.size(); ++i) {
        if (m_phanCongDonVis[i].maCongViec == maCongViec && m_phanCongDonVis[i].maDonVi == maDonVi) {
            if (m_phanCongDonVis[i].vaiTro == QStringLiteral("CHUTRI")) {
                for (const auto &other : m_phanCongDonVis) {
                    if (other.maCongViec == maCongViec && other.maDonVi != maDonVi) {
                        return Domain::OpResult::fail(QStringLiteral("Không thể xóa đơn vị CHỦ TRÌ khi vẫn còn đơn vị PHỐI HỢP."));
                    }
                }
            }
            m_phanCongDonVis.removeAt(i);
            appendLog(QStringLiteral("XOA_PHAN_CONG_DV"), QStringLiteral("PHAN_CONG_DON_VI"),
                      QStringLiteral("%1:%2").arg(maCongViec).arg(maDonVi), QStringLiteral("Xóa phân công"));
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã xóa phân công đơn vị."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy phân công đơn vị."));
}

Domain::OpResult MockRepository::chiaViecNho(const Domain::ViecNho &vn) {
    if (vn.tenViecNho.trimmed().isEmpty() || vn.noiDung.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Tên việc nhỏ và nội dung không được để trống."));
    }
    if (vn.batDau >= vn.ketThuc) {
        return Domain::OpResult::fail(QStringLiteral("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc."));
    }
    bool hasPCDV = false;
    for (const auto &p : m_phanCongDonVis) {
        if (p.maCongViec == vn.maCongViec && p.maDonVi == vn.maDonVi) {
            hasPCDV = true;
            break;
        }
    }
    if (!hasPCDV) {
        return Domain::OpResult::fail(QStringLiteral("Đơn vị chưa được phân công công việc này để chia việc nhỏ."));
    }
    if (!isCongViecDuocPhanCong(vn.maCongViec)) {
        return Domain::OpResult::fail(QStringLiteral("Công việc gốc chưa được phê duyệt hoặc lịch không còn hiệu lực."));
    }
    if (vn.maViecNhoCha.has_value()) {
        const auto *cha = findViecNho(*vn.maViecNhoCha);
        if (!cha || cha->maCongViec != vn.maCongViec || cha->maDonVi != vn.maDonVi) {
            return Domain::OpResult::fail(QStringLiteral("Việc nhỏ cha phải thuộc cùng phân công đơn vị."));
        }
    }

    Domain::ViecNho item = vn;
    item.maViecNho = m_nextViecNhoId++;
    item.tenViecNho = item.tenViecNho.trimmed();
    item.noiDung = item.noiDung.trimmed();
    item.maNguoiTao = m_currentTaiKhoanId;
    item.taoLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_viecNhos.push_back(item);

    appendLog(QStringLiteral("CHIA_VIEC_NHO"), QStringLiteral("VIEC_NHO"), QString::number(item.maViecNho), item.tenViecNho);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã chia việc nhỏ thành công."), item.maViecNho);
}

Domain::OpResult MockRepository::phanCongCaNhan(int maViecNho, int maQuanNhan, bool choPhepXungDotMem) {
    const auto *vn = findViecNho(maViecNho);
    if (!vn) return Domain::OpResult::fail(QStringLiteral("Việc nhỏ không tồn tại."));
    if (!isCongViecDuocPhanCong(vn->maCongViec)) {
        return Domain::OpResult::fail(QStringLiteral("Chỉ được phân công việc nhỏ thuộc công việc đã duyệt hoặc lịch còn hiệu lực."));
    }
    const auto *qn = findQuanNhan(maQuanNhan);
    if (!qn || !qn->hoatDong) {
        return Domain::OpResult::fail(QStringLiteral("Quân nhân không tồn tại hoặc đã ngừng hoạt động."));
    }
    for (const auto &p : m_phanCongCaNhans) {
        if (p.maViecNho == maViecNho && p.maQuanNhan == maQuanNhan) {
            return Domain::OpResult::fail(QStringLiteral("Quân nhân đã được phân công việc nhỏ này."));
        }
    }

    const auto xd = kiemTraXungDot(maQuanNhan, vn->batDau, vn->ketThuc, maViecNho);
    if (xd.mucDo == QStringLiteral("CUNG")) {
        return Domain::OpResult::fail(
            QStringLiteral("KHÔNG THỂ PHÂN CÔNG: Quân nhân %1 (%2) đang có lịch bận CỨNG trùng khung giờ.\nChi tiết: %3")
                .arg(qn->hoTen, qn->soHieu, xd.chiTiet),
            false);
    }
    if (xd.mucDo == QStringLiteral("MEM") && !choPhepXungDotMem) {
        return Domain::OpResult::fail(
            QStringLiteral("CẢNH BÁO XUNG ĐỘT MỀM: Quân nhân %1 (%2) đang bận trong khung giờ này.\nChi tiết: %3\n\nBạn có muốn cho phép xung đột mềm và tiếp tục phân công?")
                .arg(qn->hoTen, qn->soHieu, xd.chiTiet),
            true);
    }

    m_phanCongCaNhans.push_back({maViecNho, maQuanNhan, QDateTime(m_systemDate, QTime::currentTime())});
    appendLog(QStringLiteral("PHAN_CONG_CN"), QStringLiteral("PHAN_CONG_CA_NHAN"),
              QStringLiteral("%1:%2").arg(maViecNho).arg(maQuanNhan), xd.mucDo);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã phân công cá nhân thành công."));
}

Domain::OpResult MockRepository::xoaPhanCongCaNhan(int maViecNho, int maQuanNhan) {
    for (const auto &b : m_baoCaoCaNhan) {
        if (b.maViecNho == maViecNho && b.maQuanNhan == maQuanNhan) {
            return Domain::OpResult::fail(QStringLiteral("Quân nhân đã nộp báo cáo cá nhân cho việc nhỏ này, không thể gỡ."));
        }
    }
    for (int i = 0; i < m_phanCongCaNhans.size(); ++i) {
        if (m_phanCongCaNhans[i].maViecNho == maViecNho && m_phanCongCaNhans[i].maQuanNhan == maQuanNhan) {
            m_phanCongCaNhans.removeAt(i);
            appendLog(QStringLiteral("GO_PHAN_CONG_CN"), QStringLiteral("PHAN_CONG_CA_NHAN"),
                      QStringLiteral("%1:%2").arg(maViecNho).arg(maQuanNhan), QStringLiteral("Gỡ phân công"));
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã gỡ phân công cá nhân."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy phân công cá nhân."));
}

Domain::OpResult MockRepository::themLichBan(const Domain::LichBan &lb) {
    if (!findQuanNhan(lb.maQuanNhan)) {
        return Domain::OpResult::fail(QStringLiteral("Quân nhân không tồn tại."));
    }
    if (lb.batDau >= lb.ketThuc) {
        return Domain::OpResult::fail(QStringLiteral("Thời gian bắt đầu phải nhỏ hơn thời gian kết thúc."));
    }
    if (lb.loaiBan != QStringLiteral("CUNG") && lb.loaiBan != QStringLiteral("MEM")) {
        return Domain::OpResult::fail(QStringLiteral("Loại bận chỉ được là CỨNG hoặc MỀM."));
    }
    if (lb.lyDo.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Bắt buộc phải nhập lý do lịch bận."));
    }
    Domain::LichBan item = lb;
    item.maLichBan = m_nextLichBanId++;
    item.lyDo = item.lyDo.trimmed();
    item.maNguoiNhap = m_currentTaiKhoanId;
    item.nhapLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_lichBans.push_back(item);
    appendLog(QStringLiteral("THEM_LICH_BAN"), QStringLiteral("LICH_BAN"), QString::number(item.maLichBan), item.loaiBan);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã ghi nhận lịch bận quân nhân."), item.maLichBan);
}

Domain::OpResult MockRepository::xoaLichBan(qint64 maLichBan) {
    for (int i = 0; i < m_lichBans.size(); ++i) {
        if (m_lichBans[i].maLichBan == maLichBan) {
            m_lichBans.removeAt(i);
            appendLog(QStringLiteral("XOA_LICH_BAN"), QStringLiteral("LICH_BAN"), QString::number(maLichBan), QStringLiteral("Xóa lịch bận"));
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã xóa lịch bận."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy lịch bận."));
}

Domain::OpResult MockRepository::trinhHoSo(std::optional<int> maKeHoach, std::optional<int> maCongViec, int maDonViNhanDau) {
    if (maKeHoach.has_value() == maCongViec.has_value()) {
        return Domain::OpResult::fail(QStringLiteral("Hồ sơ phải gắn đúng một kế hoạch hoặc một công việc đột xuất."));
    }
    const auto *dvNhan = findDonVi(maDonViNhanDau);
    if (!dvNhan || !dvNhan->hoatDong) {
        return Domain::OpResult::fail(QStringLiteral("Đơn vị nhận đầu không tồn tại hoặc đã ngừng hoạt động."));
    }

    int dvNguon = 0;
    if (maKeHoach.has_value()) {
        const auto *kh = findKeHoach(*maKeHoach);
        if (!kh) return Domain::OpResult::fail(QStringLiteral("Kế hoạch không tồn tại."));
        if (congViecsCuaKeHoach(*maKeHoach).isEmpty()) {
            return Domain::OpResult::fail(QStringLiteral("Kế hoạch chưa có công việc nào để trình duyệt."));
        }
        if (findHoSoForKeHoach(*maKeHoach)) {
            return Domain::OpResult::fail(QStringLiteral("Kế hoạch này đã được trình hồ sơ trước đó."));
        }
        dvNguon = kh->maDonViLap;
    } else {
        const auto *cv = findCongViec(*maCongViec);
        if (!cv) return Domain::OpResult::fail(QStringLiteral("Công việc không tồn tại."));
        if (cv->loai != QStringLiteral("DOTXUAT")) {
            return Domain::OpResult::fail(QStringLiteral("Chỉ công việc loại Đột xuất mới được trình hồ sơ độc lập."));
        }
        if (findHoSoForCongViec(*maCongViec)) {
            return Domain::OpResult::fail(QStringLiteral("Công việc này đã được trình hồ sơ trước đó."));
        }
        dvNguon = cv->maDonViQuanLy;
    }

    if (!coQuyen(m_currentTaiKhoanId, QStringLiteral("TRINH_HO_SO"), dvNguon)) {
        return Domain::OpResult::fail(QStringLiteral("Tài khoản hiện tại không có quyền trình hồ sơ trong phạm vi đơn vị."));
    }
    const QList<int> toTien = layToTienDonVi(dvNguon);
    if (!toTien.contains(maDonViNhanDau)) {
        return Domain::OpResult::fail(QStringLiteral("Đơn vị nhận đầu phải là đơn vị lập hoặc cấp trên trực tiếp/gián tiếp."));
    }

    Domain::HoSoDeXuat hs;
    hs.maHoSo = m_nextHoSoId++;
    hs.maKeHoach = maKeHoach;
    hs.maCongViec = maCongViec;
    hs.maNguoiTrinh = m_currentTaiKhoanId;
    hs.maDonViNhanDau = maDonViNhanDau;
    hs.trinhLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_hoSoDeXuats.push_back(hs);

    appendLog(QStringLiteral("TRINH_HO_SO"), QStringLiteral("HO_SO"), QString::number(hs.maHoSo),
              QStringLiteral("Đơn vị nhận đầu: %1").arg(tenDonViDayDu(maDonViNhanDau)));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã trình hồ sơ đề xuất phê duyệt."), hs.maHoSo);
}

Domain::OpResult MockRepository::xuLyHoSo(qint64 maHoSo, int maDonViXuLy, const QString &hanhDong,
                                          std::optional<int> maDonViNhan, const QString &yKien) {
    const auto *hs = findHoSoById(maHoSo);
    if (!hs) return Domain::OpResult::fail(QStringLiteral("Hồ sơ không tồn tại."));
    if (hanhDong != QStringLiteral("TIEPNHAN") && hanhDong != QStringLiteral("CHUYEN") &&
        hanhDong != QStringLiteral("DUYET") && hanhDong != QStringLiteral("TUCHOI")) {
        return Domain::OpResult::fail(QStringLiteral("Hành động xử lý hồ sơ không hợp lệ."));
    }
    const auto *dvXuLy = findDonVi(maDonViXuLy);
    if (!dvXuLy || !dvXuLy->hoatDong) {
        return Domain::OpResult::fail(QStringLiteral("Đơn vị xử lý không tồn tại hoặc đã ngừng hoạt động."));
    }
    if (!coQuyen(m_currentTaiKhoanId, QStringLiteral("XU_LY_HO_SO"), maDonViXuLy)) {
        return Domain::OpResult::fail(QStringLiteral("Tài khoản không có quyền xử lý hồ sơ tại đơn vị này."));
    }

    const auto st = trangThaiHoSoCuaHoSo(maHoSo);
    if (st.hanhDongCuoi == QStringLiteral("DUYET") || st.hanhDongCuoi == QStringLiteral("TUCHOI")) {
        return Domain::OpResult::fail(QStringLiteral("Hồ sơ đã kết thúc (Đã duyệt / Từ chối), không thể thao tác thêm."));
    }
    if (hanhDong == QStringLiteral("TIEPNHAN") && st.hanhDongCuoi == QStringLiteral("TIEPNHAN")) {
        return Domain::OpResult::fail(QStringLiteral("Hồ sơ đã được tiếp nhận ở bước hiện tại."));
    }
    if (st.maDonViDangCho != maDonViXuLy) {
        return Domain::OpResult::fail(QStringLiteral("Hồ sơ đang chờ đơn vị khác xử lý (%1).")
                                      .arg(tenDonViDayDu(st.maDonViDangCho)));
    }
    if (hanhDong == QStringLiteral("CHUYEN")) {
        if (!maDonViNhan.has_value() || *maDonViNhan == maDonViXuLy) {
            return Domain::OpResult::fail(QStringLiteral("Chuyển hồ sơ cần chọn đơn vị cấp trên nhận."));
        }
        if (!dvXuLy->maDonViCha.has_value() || *dvXuLy->maDonViCha != *maDonViNhan) {
            return Domain::OpResult::fail(QStringLiteral("Hồ sơ chỉ được chuyển lên đơn vị cha trực tiếp đang hoạt động."));
        }
        const auto *dvCha = findDonVi(*maDonViNhan);
        if (!dvCha || !dvCha->hoatDong) {
            return Domain::OpResult::fail(QStringLiteral("Đơn vị cha trực tiếp đã ngừng hoạt động."));
        }
    } else if (maDonViNhan.has_value()) {
        return Domain::OpResult::fail(QStringLiteral("Chỉ hành động CHUYỂN mới có đơn vị nhận."));
    }

    const int nextBuoc = lichSuCuaHoSo(maHoSo).size() + 1;
    m_lichSuDuyets.push_back({maHoSo, nextBuoc, m_currentTaiKhoanId, maDonViXuLy, hanhDong,
                              maDonViNhan, QDateTime(m_systemDate, QTime::currentTime()), yKien.trimmed()});

    appendLog(hanhDong, QStringLiteral("HO_SO"), QString::number(maHoSo), yKien.trimmed());
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã ghi nhận xử lý hồ sơ."));
}

// ============================================================================
// Group 4 & 5 Mutations: Bao cao & Danh gia
// ============================================================================

Domain::OpResult MockRepository::nopBaoCaoTapThe(int maCongViec, int maDonVi, const QDateTime &thucTeLuc,
                                                 const QString &ketQua, const QString &lyDo, const QString &noiDung) {
    if (!thucTeLuc.isValid()) {
        return Domain::OpResult::fail(QStringLiteral("Phải nhập thời điểm thực hiện thực tế."));
    }
    if (ketQua != QStringLiteral("DANG_LAM") && ketQua != QStringLiteral("HOAN_THANH") &&
        ketQua != QStringLiteral("KHONG_HOAN_THANH")) {
        return Domain::OpResult::fail(QStringLiteral("Kết quả báo cáo không hợp lệ."));
    }
    if (ketQua == QStringLiteral("KHONG_HOAN_THANH") && lyDo.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Báo cáo KHÔNG HOÀN THÀNH bắt buộc phải nhập lý do."));
    }
    if (!isCongViecDuocPhanCong(maCongViec)) {
        return Domain::OpResult::fail(QStringLiteral("Công việc chưa được phê duyệt hoặc lịch không còn hiệu lực."));
    }
    bool hasPCDV = false;
    for (const auto &p : m_phanCongDonVis) {
        if (p.maCongViec == maCongViec && p.maDonVi == maDonVi) { hasPCDV = true; break; }
    }
    if (!hasPCDV) {
        return Domain::OpResult::fail(QStringLiteral("Đơn vị chưa được giao công việc này."));
    }
    if (!coQuyen(m_currentTaiKhoanId, QStringLiteral("NOP_BAO_CAO"), maDonVi)) {
        return Domain::OpResult::fail(QStringLiteral("Không có quyền nộp báo cáo trong phạm vi đơn vị này."));
    }

    int maxLan = 0;
    for (const auto &b : m_baoCaoTapThes) {
        if (b.maCongViec == maCongViec && b.maDonVi == maDonVi && b.lanBaoCao > maxLan) {
            maxLan = b.lanBaoCao;
        }
    }

    Domain::BaoCaoTapThe bc;
    bc.maBaoCao = m_nextBaoCaoTTId++;
    bc.maCongViec = maCongViec;
    bc.maDonVi = maDonVi;
    bc.lanBaoCao = maxLan + 1;
    bc.thucTeLuc = thucTeLuc;
    bc.ketQua = ketQua;
    bc.lyDo = ketQua == QStringLiteral("KHONG_HOAN_THANH") ? lyDo.trimmed() : lyDo.trimmed();
    bc.noiDung = noiDung.trimmed();
    bc.maNguoiNhap = m_currentTaiKhoanId;
    bc.nhapLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_baoCaoTapThes.push_back(bc);

    appendLog(QStringLiteral("NOP_BAO_CAO"), QStringLiteral("PHAN_CONG_DON_VI"),
              QStringLiteral("%1:%2").arg(maCongViec).arg(maDonVi),
              QStringLiteral("Lần %1 - %2").arg(bc.lanBaoCao).arg(ketQua));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã nộp báo cáo tập thể lần %1.").arg(bc.lanBaoCao), bc.maBaoCao);
}

Domain::OpResult MockRepository::ghiNhanThamGiaThucTe(qint64 maBaoCao, int maQuanNhan, const QString &trangThai, const QString &lyDo) {
    if (trangThai != QStringLiteral("COMAT") && trangThai != QStringLiteral("VANG") && trangThai != QStringLiteral("MIEN")) {
        return Domain::OpResult::fail(QStringLiteral("Trạng thái tham gia thực tế không hợp lệ."));
    }
    if (trangThai != QStringLiteral("COMAT") && lyDo.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Trạng thái VẮNG hoặc MIỄN bắt buộc phải nhập lý do."));
    }
    const auto *bc = findBaoCaoTapThe(maBaoCao);
    if (!bc) return Domain::OpResult::fail(QStringLiteral("Báo cáo tập thể không tồn tại."));
    if (!findQuanNhan(maQuanNhan)) return Domain::OpResult::fail(QStringLiteral("Quân nhân không tồn tại."));

    bool updated = false;
    for (auto &tg : m_thamGiaThucTes) {
        if (tg.maBaoCao == maBaoCao && tg.maQuanNhan == maQuanNhan) {
            tg.trangThai = trangThai;
            tg.lyDo = (trangThai == QStringLiteral("COMAT")) ? QString() : lyDo.trimmed();
            updated = true;
            break;
        }
    }
    if (!updated) {
        m_thamGiaThucTes.push_back({maBaoCao, maQuanNhan, trangThai,
                                    (trangThai == QStringLiteral("COMAT")) ? QString() : lyDo.trimmed()});
    }
    appendLog(QStringLiteral("GHI_THAM_GIA"), QStringLiteral("THAM_GIA_THUC_TE"),
              QStringLiteral("%1:%2").arg(maBaoCao).arg(maQuanNhan), trangThai);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã ghi nhận tham gia thực tế."));
}

Domain::OpResult MockRepository::themNhanXetCaNhan(qint64 maBaoCao, int maQuanNhan, const QString &loai, const QString &noiDung) {
    if (loai != QStringLiteral("TICHCUC") && loai != QStringLiteral("CANRUTKINHNGHIEM")) {
        return Domain::OpResult::fail(QStringLiteral("Loại nhận xét không hợp lệ."));
    }
    if (noiDung.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Nội dung nhận xét không được để trống."));
    }
    bool foundTG = false;
    for (const auto &tg : m_thamGiaThucTes) {
        if (tg.maBaoCao == maBaoCao && tg.maQuanNhan == maQuanNhan) { foundTG = true; break; }
    }
    if (!foundTG) {
        return Domain::OpResult::fail(QStringLiteral("Quân nhân chưa có trong danh sách tham gia thực tế của báo cáo này."));
    }
    m_nhanXetCaNhans.push_back({m_nextNhanXetCNId++, maBaoCao, maQuanNhan, loai, noiDung.trimmed(),
                                m_currentTaiKhoanId, QDateTime(m_systemDate, QTime::currentTime())});
    appendLog(QStringLiteral("NHAN_XET_CN"), QStringLiteral("NHAN_XET_CA_NHAN"),
              QStringLiteral("%1:%2").arg(maBaoCao).arg(maQuanNhan), loai);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã thêm nhận xét cá nhân."));
}

Domain::OpResult MockRepository::danhGiaTapThe(qint64 maBaoCao, int maDonViDanhGia, bool hoanThanh,
                                               std::optional<int> maMuc, const QString &lyDo, const QString &nhanXet) {
    const auto *bc = findBaoCaoTapThe(maBaoCao);
    if (!bc) return Domain::OpResult::fail(QStringLiteral("Báo cáo tập thể không tồn tại."));
    const auto *cv = findCongViec(bc->maCongViec);
    if (!cv) return Domain::OpResult::fail(QStringLiteral("Công việc không tồn tại."));

    if (!coQuyen(m_currentTaiKhoanId, QStringLiteral("DANH_GIA"), maDonViDanhGia)) {
        return Domain::OpResult::fail(QStringLiteral("Không có quyền đánh giá trong phạm vi đơn vị này."));
    }
    const QList<int> validEvaluators = layToTienDonVi(bc->maDonVi) + layToTienDonVi(cv->maDonViQuanLy);
    if (!validEvaluators.contains(maDonViDanhGia)) {
        return Domain::OpResult::fail(QStringLiteral("Đơn vị đánh giá không có thẩm quyền trên báo cáo này."));
    }

    if (hoanThanh) {
        if (!lyDo.trimmed().isEmpty()) {
            return Domain::OpResult::fail(QStringLiteral("Đánh giá Hoàn thành không được kèm lý do không hoàn thành."));
        }
        if (cv->cheDoDanhGia == QStringLiteral("CHATLUONG") && !maMuc.has_value()) {
            return Domain::OpResult::fail(QStringLiteral("Công việc chế độ Chất lượng bắt buộc phải chọn Mức đánh giá."));
        }
    } else {
        if (maMuc.has_value() || lyDo.trimmed().isEmpty()) {
            return Domain::OpResult::fail(QStringLiteral("Đánh giá Không hoàn thành không chọn mức đánh giá và bắt buộc phải nhập lý do."));
        }
    }

    int maxLan = 0;
    for (const auto &dg : m_danhGiaTapThes) {
        if (dg.maBaoCao == maBaoCao && dg.maDonViDanhGia == maDonViDanhGia && dg.lanDanhGia > maxLan) {
            maxLan = dg.lanDanhGia;
        }
    }

    Domain::DanhGiaTapThe dg;
    dg.maDanhGia = m_nextDanhGiaTTId++;
    dg.maBaoCao = maBaoCao;
    dg.maDonViDanhGia = maDonViDanhGia;
    dg.lanDanhGia = maxLan + 1;
    dg.hoanThanh = hoanThanh;
    dg.maMuc = hoanThanh ? maMuc : std::nullopt;
    dg.lyDo = hoanThanh ? QString() : lyDo.trimmed();
    dg.nhanXet = nhanXet.trimmed();
    dg.maNguoiDanhGia = m_currentTaiKhoanId;
    dg.danhGiaLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_danhGiaTapThes.push_back(dg);

    appendLog(QStringLiteral("DANH_GIA_TT"), QStringLiteral("BAO_CAO_TAP_THE"), QString::number(maBaoCao),
              QStringLiteral("Lần %1 | %2").arg(dg.lanDanhGia).arg(hoanThanh ? QStringLiteral("Hoàn thành") : QStringLiteral("Không hoàn thành")));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã ghi nhận đánh giá tập thể lần %1.").arg(dg.lanDanhGia), dg.maDanhGia);
}

Domain::OpResult MockRepository::nopBaoCaoCaNhan(int maViecNho, int maQuanNhan, const QDateTime &thucTeLuc,
                                                 const QString &ketQua, const QString &lyDo, const QString &noiDung) {
    if (!thucTeLuc.isValid()) return Domain::OpResult::fail(QStringLiteral("Phải nhập thời điểm thực hiện."));
    if (ketQua == QStringLiteral("KHONG_HOAN_THANH") && lyDo.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Báo cáo KHÔNG HOÀN THÀNH bắt buộc phải nhập lý do."));
    }
    const auto *vn = findViecNho(maViecNho);
    if (!vn) return Domain::OpResult::fail(QStringLiteral("Việc nhỏ không tồn tại."));
    bool hasAssign = false;
    for (const auto &p : m_phanCongCaNhans) {
        if (p.maViecNho == maViecNho && p.maQuanNhan == maQuanNhan) { hasAssign = true; break; }
    }
    if (!hasAssign) return Domain::OpResult::fail(QStringLiteral("Quân nhân chưa được giao việc nhỏ này."));

    int maxLan = 0;
    for (const auto &b : m_baoCaoCaNhan) {
        if (b.maViecNho == maViecNho && b.maQuanNhan == maQuanNhan && b.lanBaoCao > maxLan) {
            maxLan = b.lanBaoCao;
        }
    }

    Domain::BaoCaoCaNhan bc;
    bc.maBaoCaoCaNhan = m_nextBaoCaoCNId++;
    bc.maViecNho = maViecNho;
    bc.maQuanNhan = maQuanNhan;
    bc.lanBaoCao = maxLan + 1;
    bc.ketQua = ketQua;
    bc.lyDo = (ketQua == QStringLiteral("KHONG_HOAN_THANH")) ? lyDo.trimmed() : QString();
    bc.noiDung = noiDung.trimmed();
    bc.thucTeLuc = thucTeLuc;
    bc.maNguoiNhap = m_currentTaiKhoanId;
    bc.nhapLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_baoCaoCaNhan.push_back(bc);

    appendLog(QStringLiteral("NOP_BAO_CAO_CN"), QStringLiteral("PHAN_CONG_CA_NHAN"),
              QStringLiteral("%1:%2").arg(maViecNho).arg(maQuanNhan),
              QStringLiteral("Lần %1 - %2").arg(bc.lanBaoCao).arg(ketQua));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã nộp báo cáo cá nhân lần %1.").arg(bc.lanBaoCao), bc.maBaoCaoCaNhan);
}

Domain::OpResult MockRepository::danhGiaCaNhan(qint64 maBaoCaoCaNhan, int maDonViDanhGia, bool hoanThanh,
                                               std::optional<int> maMuc, const QString &lyDo, const QString &nhanXet) {
    const auto *bc = findBaoCaoCaNhan(maBaoCaoCaNhan);
    if (!bc) return Domain::OpResult::fail(QStringLiteral("Báo cáo cá nhân không tồn tại."));
    const auto *vn = findViecNho(bc->maViecNho);
    const auto *cv = vn ? findCongViec(vn->maCongViec) : nullptr;
    if (!vn || !cv) return Domain::OpResult::fail(QStringLiteral("Dữ liệu công việc không tồn tại."));

    if (!coQuyen(m_currentTaiKhoanId, QStringLiteral("DANH_GIA"), maDonViDanhGia)) {
        return Domain::OpResult::fail(QStringLiteral("Không có quyền đánh giá trong phạm vi đơn vị này."));
    }
    if (hoanThanh) {
        if (!lyDo.trimmed().isEmpty()) {
            return Domain::OpResult::fail(QStringLiteral("Đánh giá Hoàn thành không được kèm lý do không hoàn thành."));
        }
        if (cv->cheDoDanhGia == QStringLiteral("CHATLUONG") && !maMuc.has_value()) {
            return Domain::OpResult::fail(QStringLiteral("Công việc chế độ Chất lượng bắt buộc phải chọn Mức đánh giá."));
        }
    } else {
        if (maMuc.has_value() || lyDo.trimmed().isEmpty()) {
            return Domain::OpResult::fail(QStringLiteral("Đánh giá Không hoàn thành không chọn mức và bắt buộc phải nhập lý do."));
        }
    }

    int maxLan = 0;
    for (const auto &dg : m_danhGiaCaNhan) {
        if (dg.maBaoCaoCaNhan == maBaoCaoCaNhan && dg.maDonViDanhGia == maDonViDanhGia && dg.lanDanhGia > maxLan) {
            maxLan = dg.lanDanhGia;
        }
    }

    Domain::DanhGiaCaNhan dg;
    dg.maDanhGiaCaNhan = m_nextDanhGiaCNId++;
    dg.maBaoCaoCaNhan = maBaoCaoCaNhan;
    dg.maDonViDanhGia = maDonViDanhGia;
    dg.lanDanhGia = maxLan + 1;
    dg.hoanThanh = hoanThanh;
    dg.maMuc = hoanThanh ? maMuc : std::nullopt;
    dg.lyDo = hoanThanh ? QString() : lyDo.trimmed();
    dg.nhanXet = nhanXet.trimmed();
    dg.maNguoiDanhGia = m_currentTaiKhoanId;
    dg.danhGiaLuc = QDateTime(m_systemDate, QTime::currentTime());
    m_danhGiaCaNhan.push_back(dg);

    appendLog(QStringLiteral("DANH_GIA_CN"), QStringLiteral("BAO_CAO_CA_NHAN"), QString::number(maBaoCaoCaNhan),
              QStringLiteral("Lần %1").arg(dg.lanDanhGia));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã ghi nhận đánh giá cá nhân lần %1.").arg(dg.lanDanhGia), dg.maDanhGiaCaNhan);
}

// ============================================================================
// Group 6 & 7 Mutations: To chuc & Quan tri
// ============================================================================

Domain::OpResult MockRepository::themDonVi(const Domain::DonVi &dv) {
    if (dv.kyHieu.trimmed().isEmpty() || dv.tenDonVi.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Ký hiệu và tên đơn vị không được để trống."));
    }
    if (findDonViByKyHieu(dv.kyHieu.trimmed())) {
        return Domain::OpResult::fail(QStringLiteral("Ký hiệu đơn vị đã tồn tại."));
    }
    Domain::DonVi item = dv;
    item.maDonVi = m_nextDonViId++;
    item.kyHieu = item.kyHieu.trimmed();
    item.tenDonVi = item.tenDonVi.trimmed();
    m_donVis.push_back(item);
    appendLog(QStringLiteral("THEM_DON_VI"), QStringLiteral("DON_VI"), QString::number(item.maDonVi), item.kyHieu);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã thêm đơn vị mới."), item.maDonVi);
}

Domain::OpResult MockRepository::suaDonVi(const Domain::DonVi &dv) {
    if (dv.kyHieu.trimmed().isEmpty() || dv.tenDonVi.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Ký hiệu và tên đơn vị không được để trống."));
    }
    if (dv.maDonViCha.has_value()) {
        if (*dv.maDonViCha == dv.maDonVi) {
            return Domain::OpResult::fail(QStringLiteral("Đơn vị không thể tự làm đơn vị cha của chính mình."));
        }
        const QList<int> descendants = layConChauDonVi(dv.maDonVi, true);
        if (descendants.contains(*dv.maDonViCha)) {
            return Domain::OpResult::fail(QStringLiteral("Cây đơn vị không được tạo chu trình."));
        }
    }
    for (const auto &d : m_donVis) {
        if (d.maDonVi != dv.maDonVi && d.kyHieu.compare(dv.kyHieu.trimmed(), Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Ký hiệu đơn vị đã tồn tại."));
        }
    }
    for (auto &d : m_donVis) {
        if (d.maDonVi == dv.maDonVi) {
            d.kyHieu = dv.kyHieu.trimmed();
            d.tenDonVi = dv.tenDonVi.trimmed();
            d.capDonVi = dv.capDonVi;
            d.maDonViCha = dv.maDonViCha;
            d.hoatDong = dv.hoatDong;
            appendLog(QStringLiteral("SUA_DON_VI"), QStringLiteral("DON_VI"), QString::number(d.maDonVi), d.kyHieu);
            emit dataChanged();
            return Domain::OpResult::success(QStringLiteral("Đã cập nhật thông tin đơn vị."));
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy đơn vị."));
}

Domain::OpResult MockRepository::daoTrangThaiDonVi(int maDonVi) {
    for (auto &d : m_donVis) {
        if (d.maDonVi == maDonVi) {
            d.hoatDong = !d.hoatDong;
            appendLog(QStringLiteral("TRANG_THAI_DV"), QStringLiteral("DON_VI"), QString::number(maDonVi),
                      d.hoatDong ? QStringLiteral("Hoạt động") : QStringLiteral("Ngừng hoạt động"));
            emit dataChanged();
            return Domain::OpResult::success();
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy đơn vị."));
}

Domain::OpResult MockRepository::themQuanNhan(const Domain::QuanNhan &qn, int maDonViBanDau, const QDateTime &tuLuc) {
    if (qn.soHieu.trimmed().isEmpty() || qn.hoTen.trimmed().isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Số hiệu và họ tên quân nhân không được để trống."));
    }
    if (!findDonVi(maDonViBanDau)) {
        return Domain::OpResult::fail(QStringLiteral("Đơn vị công tác ban đầu không hợp lệ."));
    }
    for (const auto &q : m_quanNhans) {
        if (q.soHieu.compare(qn.soHieu.trimmed(), Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Số hiệu quân nhân đã tồn tại."));
        }
    }
    Domain::QuanNhan item = qn;
    item.maQuanNhan = m_nextQuanNhanId++;
    item.soHieu = item.soHieu.trimmed();
    item.hoTen = item.hoTen.trimmed();
    m_quanNhans.push_back(item);
    m_quaTrinhDonVis.push_back({item.maQuanNhan, tuLuc, maDonViBanDau, std::nullopt});

    appendLog(QStringLiteral("THEM_QUAN_NHAN"), QStringLiteral("QUAN_NHAN"), QString::number(item.maQuanNhan), item.soHieu);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã thêm quân nhân mới."), item.maQuanNhan);
}

Domain::OpResult MockRepository::dieuChuyenQuanNhan(int maQuanNhan, int maDonViMoi, const QDateTime &thoiDiem) {
    if (!findQuanNhan(maQuanNhan) || !findDonVi(maDonViMoi)) {
        return Domain::OpResult::fail(QStringLiteral("Quân nhân hoặc đơn vị mới không hợp lệ."));
    }
    for (auto &qt : m_quaTrinhDonVis) {
        if (qt.maQuanNhan == maQuanNhan && !qt.denLuc.has_value()) {
            if (qt.tuLuc >= thoiDiem) {
                return Domain::OpResult::fail(QStringLiteral("Thời điểm điều chuyển phải lớn hơn thời điểm bắt đầu ở đơn vị cũ (%1).")
                                              .arg(qt.tuLuc.toString("dd/MM/yyyy HH:mm")));
            }
            if (qt.maDonVi == maDonViMoi) {
                return Domain::OpResult::fail(QStringLiteral("Quân nhân hiện đang thuộc đơn vị này."));
            }
            qt.denLuc = thoiDiem;
            break;
        }
    }
    m_quaTrinhDonVis.push_back({maQuanNhan, thoiDiem, maDonViMoi, std::nullopt});
    appendLog(QStringLiteral("DIEU_CHUYEN_DV"), QStringLiteral("QUAN_NHAN"), QString::number(maQuanNhan), tenDonViDayDu(maDonViMoi));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã cập nhật quá trình công tác đơn vị."));
}

Domain::OpResult MockRepository::themCapBac(const QString &ten) {
    const QString t = ten.trimmed();
    if (t.isEmpty()) return Domain::OpResult::fail(QStringLiteral("Tên cấp bậc không được để trống."));
    for (const auto &c : m_capBacs) {
        if (c.tenCapBac.compare(t, Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Cấp bậc này đã tồn tại."));
        }
    }
    m_capBacs.push_back({m_nextCapBacId++, t});
    appendLog(QStringLiteral("THEM_CAP_BAC"), QStringLiteral("CAP_BAC"), QString::number(m_nextCapBacId - 1), t);
    emit dataChanged();
    return Domain::OpResult::success();
}

Domain::OpResult MockRepository::themChucVu(const QString &ten) {
    const QString t = ten.trimmed();
    if (t.isEmpty()) return Domain::OpResult::fail(QStringLiteral("Tên chức vụ không được để trống."));
    for (const auto &c : m_chucVus) {
        if (c.tenChucVu.compare(t, Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Chức vụ này đã tồn tại."));
        }
    }
    m_chucVus.push_back({m_nextChucVuId++, t});
    appendLog(QStringLiteral("THEM_CHUC_VU"), QStringLiteral("CHUC_VU"), QString::number(m_nextChucVuId - 1), t);
    emit dataChanged();
    return Domain::OpResult::success();
}

Domain::OpResult MockRepository::themMucDanhGia(const QString &ten) {
    const QString t = ten.trimmed();
    if (t.isEmpty()) return Domain::OpResult::fail(QStringLiteral("Tên mức đánh giá không được để trống."));
    for (const auto &m : m_mucDanhGias) {
        if (m.tenMuc.compare(t, Qt::CaseInsensitive) == 0) {
            return Domain::OpResult::fail(QStringLiteral("Mức đánh giá này đã tồn tại."));
        }
    }
    m_mucDanhGias.push_back({m_nextMucDanhGiaId++, t});
    appendLog(QStringLiteral("THEM_MUC_DG"), QStringLiteral("MUC_DANH_GIA"), QString::number(m_nextMucDanhGiaId - 1), t);
    emit dataChanged();
    return Domain::OpResult::success();
}

Domain::OpResult MockRepository::themTaiKhoan(int maQuanNhan, const QString &tenDangNhap, const QString &matKhau) {
    const QString u = tenDangNhap.trimmed();
    if (u.isEmpty() || matKhau.isEmpty()) {
        return Domain::OpResult::fail(QStringLiteral("Tên đăng nhập và mật khẩu không được để trống."));
    }
    if (!findQuanNhan(maQuanNhan)) return Domain::OpResult::fail(QStringLiteral("Quân nhân không tồn tại."));
    for (const auto &t : m_taiKhoans) {
        if (t.maQuanNhan == maQuanNhan) return Domain::OpResult::fail(QStringLiteral("Quân nhân này đã có tài khoản."));
        if (t.tenDangNhap.compare(u, Qt::CaseInsensitive) == 0) return Domain::OpResult::fail(QStringLiteral("Tên đăng nhập đã tồn tại."));
    }
    Domain::TaiKhoan tk;
    tk.maTaiKhoan = m_nextTaiKhoanId++;
    tk.maQuanNhan = maQuanNhan;
    tk.tenDangNhap = u;
    tk.matKhauBam = matKhau;
    tk.khoa = false;
    m_taiKhoans.push_back(tk);
    appendLog(QStringLiteral("THEM_TAI_KHOAN"), QStringLiteral("TAI_KHOAN"), QString::number(tk.maTaiKhoan), u);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã tạo tài khoản mới."), tk.maTaiKhoan);
}

Domain::OpResult MockRepository::daoKhoaTaiKhoan(int maTaiKhoan) {
    if (maTaiKhoan == m_currentTaiKhoanId) {
        return Domain::OpResult::fail(QStringLiteral("Không thể tự khóa tài khoản đang đăng nhập."));
    }
    for (auto &t : m_taiKhoans) {
        if (t.maTaiKhoan == maTaiKhoan) {
            t.khoa = !t.khoa;
            appendLog(QStringLiteral("KHOA_TAI_KHOAN"), QStringLiteral("TAI_KHOAN"), QString::number(maTaiKhoan),
                      t.khoa ? QStringLiteral("Khóa") : QStringLiteral("Mở khóa"));
            emit dataChanged();
            return Domain::OpResult::success();
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy tài khoản."));
}

Domain::OpResult MockRepository::capQuyen(const Domain::CapQuyen &cq) {
    for (const auto &e : m_capQuyens) {
        if (e.maTaiKhoan == cq.maTaiKhoan && e.maChucNang == cq.maChucNang && e.maDonViPhamVi == cq.maDonViPhamVi) {
            return Domain::OpResult::fail(QStringLiteral("Quyền này trong phạm vi đơn vị đã được cấp cho tài khoản."));
        }
    }
    m_capQuyens.push_back(cq);
    appendLog(QStringLiteral("CAP_QUYEN"), QStringLiteral("CAP_QUYEN"),
              QStringLiteral("%1:%2:%3").arg(cq.maTaiKhoan).arg(cq.maChucNang).arg(cq.maDonViPhamVi),
              cq.baoGomCapDuoi ? QStringLiteral("Bao gồm cấp dưới") : QStringLiteral("Chỉ đơn vị này"));
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã cấp quyền thành công."));
}

Domain::OpResult MockRepository::thuHoiQuyen(int maTaiKhoan, const QString &maChucNang, int maDonViPhamVi) {
    for (int i = 0; i < m_capQuyens.size(); ++i) {
        const auto &e = m_capQuyens[i];
        if (e.maTaiKhoan == maTaiKhoan && e.maChucNang == maChucNang && e.maDonViPhamVi == maDonViPhamVi) {
            m_capQuyens.removeAt(i);
            appendLog(QStringLiteral("THU_HOI_QUYEN"), QStringLiteral("CAP_QUYEN"),
                      QStringLiteral("%1:%2:%3").arg(maTaiKhoan).arg(maChucNang).arg(maDonViPhamVi),
                      QStringLiteral("Thu hồi quyền"));
            emit dataChanged();
            return Domain::OpResult::success();
        }
    }
    return Domain::OpResult::fail(QStringLiteral("Không tìm thấy phân quyền cần thu hồi."));
}

Domain::OpResult MockRepository::ghiNhanSaoLuu(const QString &loai, const QDateTime &batDau, const QDateTime &ketThuc,
                                               bool thanhCong, const QString &viTriTep, const QString &maKiemTra) {
    if (!coQuyen(m_currentTaiKhoanId, QStringLiteral("QUAN_TRI_SAO_LUU"), currentDonViId())) {
        return Domain::OpResult::fail(QStringLiteral("Tài khoản không có quyền quản trị sao lưu."));
    }
    if (viTriTep.trimmed().isEmpty()) return Domain::OpResult::fail(QStringLiteral("Phải chỉ rõ vị trí tệp sao lưu."));
    if (ketThuc.isValid() && batDau > ketThuc) {
        return Domain::OpResult::fail(QStringLiteral("Thời gian bắt đầu không được lớn hơn thời gian kết thúc."));
    }
    Domain::LichSuSaoLuu sl;
    sl.maLan = m_nextSaoLuuId++;
    sl.maTaiKhoan = m_currentTaiKhoanId;
    sl.loai = loai;
    sl.batDau = batDau;
    sl.ketThuc = ketThuc;
    sl.thanhCong = thanhCong;
    sl.viTriTep = viTriTep.trimmed();
    sl.maKiemTra = maKiemTra.trimmed();
    m_lichSuSaoLuus.push_back(sl);

    appendLog(loai, QStringLiteral("SAO_LUU"), QString::number(sl.maLan), sl.viTriTep);
    emit dataChanged();
    return Domain::OpResult::success(QStringLiteral("Đã ghi nhận lịch sử sao lưu."), sl.maLan);
}

void MockRepository::appendLog(const QString &loaiThaoTac, const QString &doiTuong,
                               const QString &maDoiTuong, const QString &chiTiet) {
    Domain::NhatKyThaoTac nk;
    nk.maNhatKy = m_nextNhatKyId++;
    nk.maTaiKhoan = m_currentTaiKhoanId;
    nk.thoiDiem = QDateTime(m_systemDate, QTime::currentTime());
    nk.loaiThaoTac = loaiThaoTac;
    nk.doiTuong = doiTuong;
    nk.maDoiTuong = maDoiTuong;
    nk.chiTiet = chiTiet;
    m_nhatKys.push_back(nk);
}

} // namespace Data
