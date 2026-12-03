#include "data/MockRepository.h"

namespace Data {

namespace {

struct CadetSeedRow {
    const char *soHieu;
    const char *hoTen;
    const char *kyHieuLop;
    const char *tuLucIso;
};

} // namespace

void MockRepository::seedUnitsAndPersonnel() {
    // 1. Chuc nang (7)
    m_chucNangs = {
        {QStringLiteral("TRINH_HO_SO"),       QStringLiteral("Trình hồ sơ đề xuất phê duyệt")},
        {QStringLiteral("XU_LY_HO_SO"),       QStringLiteral("Tiếp nhận, chuyển tiếp, duyệt và từ chối hồ sơ")},
        {QStringLiteral("SINH_LICH_DINH_KY"), QStringLiteral("Sinh công việc từ lịch định kỳ")},
        {QStringLiteral("PHAN_CONG"),         QStringLiteral("Phân công đơn vị, cá nhân và cập nhật lịch bận")},
        {QStringLiteral("NOP_BAO_CAO"),       QStringLiteral("Nộp báo cáo tập thể, tham gia thực tế và cá nhân")},
        {QStringLiteral("DANH_GIA"),          QStringLiteral("Đánh giá kết quả công việc tập thể và cá nhân")},
        {QStringLiteral("QUAN_TRI_SAO_LUU"),  QStringLiteral("Ghi nhận và theo dõi lịch sử sao lưu phục hồi")}
    };

    // 2. Cap bac (12)
    const QStringList capBacNames = {
        QStringLiteral("Chưa cập nhật"),
        QStringLiteral("Binh nhì"),
        QStringLiteral("Binh nhất"),
        QStringLiteral("Hạ sĩ"),
        QStringLiteral("Trung sĩ"),
        QStringLiteral("Thượng sĩ"),
        QStringLiteral("Thiếu úy"),
        QStringLiteral("Trung úy"),
        QStringLiteral("Đại úy"),
        QStringLiteral("Thiếu tá"),
        QStringLiteral("Trung tá"),
        QStringLiteral("Thượng tá")
    };
    for (const QString &name : capBacNames) {
        m_capBacs.push_back({m_nextCapBacId++, name});
    }

    // 3. Chuc vu (9)
    const QStringList chucVuNames = {
        QStringLiteral("Học viên"),
        QStringLiteral("Tiểu đội trưởng"),
        QStringLiteral("Lớp phó"),
        QStringLiteral("Lớp trưởng"),
        QStringLiteral("Trung đội trưởng"),
        QStringLiteral("Đại đội trưởng"),
        QStringLiteral("Phó Đại đội trưởng"),
        QStringLiteral("Tiểu đoàn trưởng"),
        QStringLiteral("Phó Tiểu đoàn trưởng")
    };
    for (const QString &name : chucVuNames) {
        m_chucVus.push_back({m_nextChucVuId++, name});
    }

    // 4. Muc danh gia (4)
    const QStringList mucNames = {
        QStringLiteral("Xuất sắc"),
        QStringLiteral("Giỏi"),
        QStringLiteral("Khá"),
        QStringLiteral("Đạt yêu cầu")
    };
    for (const QString &name : mucNames) {
        m_mucDanhGias.push_back({m_nextMucDanhGiaId++, name});
    }

    // 5. Cay don vi 3 tang: d1 -> 5 Dai doi -> 31 Lop chuyen nganh
    auto addDonVi = [this](const QString &kyHieu, const QString &ten, const QString &cap, std::optional<int> chaId) -> int {
        Domain::DonVi dv;
        dv.maDonVi = m_nextDonViId++;
        dv.kyHieu = kyHieu;
        dv.tenDonVi = ten;
        dv.capDonVi = cap;
        dv.maDonViCha = chaId;
        dv.hoatDong = true;
        m_donVis.push_back(dv);
        return dv.maDonVi;
    };

    const int dvD1 = addDonVi(QStringLiteral("d1"), QStringLiteral("Tiểu đoàn 1"), QStringLiteral("TIEUDOAN"), std::nullopt);
    const int dvC157 = addDonVi(QStringLiteral("c157"), QStringLiteral("Đại đội 157"), QStringLiteral("DAIDOI"), dvD1);
    const int dvC158 = addDonVi(QStringLiteral("c158"), QStringLiteral("Đại đội 158"), QStringLiteral("DAIDOI"), dvD1);
    const int dvC159 = addDonVi(QStringLiteral("c159"), QStringLiteral("Đại đội 159"), QStringLiteral("DAIDOI"), dvD1);
    const int dvC160 = addDonVi(QStringLiteral("c160"), QStringLiteral("Đại đội 160"), QStringLiteral("DAIDOI"), dvD1);
    const int dvCCLC = addDonVi(QStringLiteral("cCLC"), QStringLiteral("Đại đội Chất lượng cao"), QStringLiteral("DAIDOI"), dvD1);

    struct LopSeed { const char *kyHieu; const char *ten; int cha; };
    const LopSeed lopSeeds[] = {
        {"c157-PTDL", "Lớp PTDL (c157)", dvC157},
        {"c157-KTPM", "Lớp KTPM (c157)", dvC157},
        {"c157-HTTT", "Lớp HTTT (c157)", dvC157},
        {"c157-MMT-TTDL", "Lớp MMT & TTDL (c157)", dvC157},
        {"c157-DKTH", "Lớp ĐKTH (c157)", dvC157},
        {"c157-TLPK1", "Lớp TLPK1 (c157)", dvC157},
        {"c157-TLPK2", "Lớp TLPK2 (c157)", dvC157},
        {"c157-TLHQ", "Lớp TLHQ (c157)", dvC157},
        {"c158-BDATTT", "Lớp BĐATTT (c158)", dvC158},
        {"c158-DTH", "Lớp ĐTH (c158)", dvC158},
        {"c158-CNTT", "Lớp CNTT (c158)", dvC158},
        {"c158-TLPK", "Lớp TLPK (c158)", dvC158},
        {"c158-PTDL", "Lớp PTDL (c158)", dvC158},
        {"c158-NL", "Lớp NL (c158)", dvC158},
        {"c158-ANHTTT", "Lớp ANHTTT (c158)", dvC158},
        {"c159-CNTT1", "Lớp CNTT1 (c159)", dvC159},
        {"c159-CNTT2", "Lớp CNTT2 (c159)", dvC159},
        {"c159-CNTT3", "Lớp CNTT3 (c159)", dvC159},
        {"c159-TLHQ", "Lớp TLHQ (c159)", dvC159},
        {"cCLC-ANHTTT-K23", "Lớp ANHTTT - K23 (cCLC)", dvCCLC},
        {"cCLC-TT-K23", "Lớp TT - K23 (cCLC)", dvCCLC},
        {"c160-CNTT1", "Lớp CNTT1 (c160)", dvC160},
        {"c160-CNTT2", "Lớp CNTT2 (c160)", dvC160},
        {"c160-TTNT", "Lớp TTNT (c160)", dvC160},
        {"c160-BDATTT", "Lớp BĐATTT (c160)", dvC160},
        {"c160-TBBKNL", "Lớp TBBKNL (c160)", dvC160},
        {"c160-TKCTTL", "Lớp TKCTTL (c160)", dvC160},
        {"cCLC-ANHTTT-K24", "Lớp ANHTTT - K24 (cCLC)", dvCCLC},
        {"cCLC-TT-K24", "Lớp TT - K24 (cCLC)", dvCCLC},
        {"cCLC-ANHTTT-K25", "Lớp ANHTTT - K25 (cCLC)", dvCCLC},
        {"cCLC-TT-K25", "Lớp TT - K25 (cCLC)", dvCCLC}
    };
    for (const auto &l : lopSeeds) {
        addDonVi(QString::fromUtf8(l.kyHieu), QString::fromUtf8(l.ten), QStringLiteral("LOPCN"), l.cha);
    }

    // 6. Can bo chi huy & Tai khoan he thong
    auto addOfficer = [this](const QString &soHieu, const QString &hoTen, int capBacId, int chucVuId, int maDonVi) -> int {
        Domain::QuanNhan qn;
        qn.maQuanNhan = m_nextQuanNhanId++;
        qn.soHieu = soHieu;
        qn.hoTen = hoTen;
        qn.maCapBac = capBacId;
        qn.maChucVu = chucVuId;
        qn.hoatDong = true;
        m_quanNhans.push_back(qn);

        Domain::QuaTrinhDonVi qt;
        qt.maQuanNhan = qn.maQuanNhan;
        qt.tuLuc = QDateTime(QDate(2024, 1, 1), QTime(0, 0, 0));
        qt.maDonVi = maDonVi;
        qt.denLuc = std::nullopt;
        m_quaTrinhDonVis.push_back(qt);
        return qn.maQuanNhan;
    };

    // CapBac IDs: 9=Dai uy, 10=Thieu ta, 11=Trung ta, 12=Thuong ta
    // ChucVu IDs: 6=Dai doi truong, 7=Pho Dai doi truong, 8=Tieu doan truong, 9=Pho Tieu doan truong
    const int qnTDT = addOfficer(QStringLiteral("CB-001"), QStringLiteral("Nguyễn Văn Hùng"), 11, 8, dvD1);
    const int qnPTDT = addOfficer(QStringLiteral("CB-002"), QStringLiteral("Trần Quốc Bảo"), 10, 9, dvD1);
    const int qnC157 = addOfficer(QStringLiteral("CB-003"), QStringLiteral("Lê Minh Tuấn"), 9, 6, dvC157);
    const int qnC158 = addOfficer(QStringLiteral("CB-004"), QStringLiteral("Phạm Đức Long"), 9, 6, dvC158);
    const int qnC159 = addOfficer(QStringLiteral("CB-005"), QStringLiteral("Hoàng Thanh Sơn"), 9, 6, dvC159);
    const int qnC160 = addOfficer(QStringLiteral("CB-006"), QStringLiteral("Vũ Văn Nam"), 9, 6, dvC160);
    const int qnCCLC = addOfficer(QStringLiteral("CB-007"), QStringLiteral("Đỗ Quang Minh"), 9, 6, dvCCLC);

    auto addAccount = [this](int maQuanNhan, const QString &username, const QString &pass) -> int {
        Domain::TaiKhoan tk;
        tk.maTaiKhoan = m_nextTaiKhoanId++;
        tk.maQuanNhan = maQuanNhan;
        tk.tenDangNhap = username;
        tk.matKhauBam = pass;
        tk.khoa = false;
        m_taiKhoans.push_back(tk);
        return tk.maTaiKhoan;
    };

    const int tkD1 = addAccount(qnTDT, QStringLiteral("tieudoan1"), QStringLiteral("123456"));
    const int tkKH = addAccount(qnPTDT, QStringLiteral("canbo.d1"), QStringLiteral("123456"));
    const int tkC157 = addAccount(qnC157, QStringLiteral("daidoi157"), QStringLiteral("123456"));
    const int tkC158 = addAccount(qnC158, QStringLiteral("daidoi158"), QStringLiteral("123456"));
    const int tkC159 = addAccount(qnC159, QStringLiteral("daidoi159"), QStringLiteral("123456"));
    const int tkC160 = addAccount(qnC160, QStringLiteral("daidoi160"), QStringLiteral("123456"));
    const int tkCCLC = addAccount(qnCCLC, QStringLiteral("daidoiclc"), QStringLiteral("123456"));

    m_currentTaiKhoanId = tkD1;

    // Cap quyen day du cho Tieu doan 1 (bao gom cap duoi)
    for (const auto &cn : m_chucNangs) {
        m_capQuyens.push_back({tkD1, cn.maChucNang, dvD1, true});
    }
    for (const QString &fn : {QStringLiteral("TRINH_HO_SO"), QStringLiteral("XU_LY_HO_SO"), QStringLiteral("SINH_LICH_DINH_KY"), QStringLiteral("PHAN_CONG"), QStringLiteral("NOP_BAO_CAO"), QStringLiteral("DANH_GIA")}) {
        m_capQuyens.push_back({tkKH, fn, dvD1, true});
    }
    struct UnitTk { int tk; int dv; };
    for (const auto &ut : {UnitTk{tkC157, dvC157}, UnitTk{tkC158, dvC158}, UnitTk{tkC159, dvC159}, UnitTk{tkC160, dvC160}, UnitTk{tkCCLC, dvCCLC}}) {
        m_capQuyens.push_back({ut.tk, QStringLiteral("TRINH_HO_SO"), ut.dv, true});
        m_capQuyens.push_back({ut.tk, QStringLiteral("XU_LY_HO_SO"), ut.dv, false});
        m_capQuyens.push_back({ut.tk, QStringLiteral("PHAN_CONG"), ut.dv, true});
        m_capQuyens.push_back({ut.tk, QStringLiteral("NOP_BAO_CAO"), ut.dv, true});
        m_capQuyens.push_back({ut.tk, QStringLiteral("DANH_GIA"), ut.dv, true});
    }

    // 7. 401 Hoc vien Tieu doan 1 tu DB QLYCONGTAC.sql
    static const CadetSeedRow kCadets[] = {
        // Dai doi c157: 79 hoc vien
        {"HV-001", "NGUYỄN HẢI ĐĂNG", "c157-PTDL", "2021-10-01"},
        {"HV-002", "TRẦN VŨ ĐỨC", "c157-PTDL", "2021-10-01"},
        {"HV-003", "QUÀNG THỊ ÁNH NAM", "c157-PTDL", "2021-10-01"},
        {"HV-004", "TÔ KHÁNH DUNG", "c157-PTDL", "2021-10-01"},
        {"HV-005", "PHẠM QUỐC VIỆT", "c157-PTDL", "2021-10-01"},
        {"HV-006", "TRẦN VĂN THANH HÙNG", "c157-PTDL", "2021-10-01"},
        {"HV-007", "NGUYỄN ĐẶNG KHÔI NGUYÊN", "c157-PTDL", "2021-10-01"},
        {"HV-008", "HOÀNG NGỌC BÁCH", "c157-PTDL", "2018-08-01"},
        {"HV-009", "VŨ XUÂN AN", "c157-KTPM", "2021-10-01"},
        {"HV-010", "TRƯƠNG THỊ LAN ANH", "c157-KTPM", "2021-10-01"},
        {"HV-011", "NGUYỄN HỒNG THẮM", "c157-KTPM", "2021-10-01"},
        {"HV-012", "NGUYỄN HOÀI NAM", "c157-KTPM", "2021-10-01"},
        {"HV-013", "NGUYỄN CÔNG HẢI NAM", "c157-KTPM", "2021-10-01"},
        {"HV-014", "TRẦN TRUNG HIẾU", "c157-KTPM", "2021-10-01"},
        {"HV-015", "NGUYỄN NGỌC HẢI", "c157-KTPM", "2021-10-01"},
        {"HV-016", "VŨ CÔNG THIỆU", "c157-KTPM", "2021-10-01"},
        {"HV-017", "NGUYỄN TRỌNG ĐẠT", "c157-HTTT", "2021-10-01"},
        {"HV-018", "LÊ THỊ THUÝ NGA", "c157-HTTT", "2021-10-01"},
        {"HV-019", "PHẠM ĐỨC ANH", "c157-HTTT", "2021-10-01"},
        {"HV-020", "KHỔNG QUANG HUY", "c157-HTTT", "2021-10-01"},
        {"HV-021", "LÊ THỊ HIỀN", "c157-HTTT", "2021-10-01"},
        {"HV-022", "TRẦN VĂN SANG", "c157-HTTT", "2021-10-01"},
        {"HV-023", "NGUYỄN ĐỨC TRUNG", "c157-HTTT", "2021-10-01"},
        {"HV-024", "HOÀNG THU TRÀ", "c157-HTTT", "2021-10-01"},
        {"HV-025", "THÁI THỊ MINH TÚ", "c157-MMT-TTDL", "2021-10-01"},
        {"HV-026", "VƯƠNG LINH THAO", "c157-MMT-TTDL", "2021-10-01"},
        {"HV-027", "PHẠM ANH DŨNG", "c157-MMT-TTDL", "2021-10-01"},
        {"HV-028", "ĐÀM VŨ ĐỨC ANH", "c157-MMT-TTDL", "2021-10-01"},
        {"HV-029", "LÊ NGUYỄN NHỰT NAM", "c157-MMT-TTDL", "2021-10-01"},
        {"HV-030", "LÊ ĐẠI DƯƠNG", "c157-MMT-TTDL", "2017-09-01"},
        {"HV-031", "LỘC THỊ SA SA", "c157-MMT-TTDL", "2021-10-01"},
        {"HV-032", "PHẠM ĐỨC THỊNH", "c157-MMT-TTDL", "2021-10-01"},
        {"HV-033", "NGUYỄN DUY KHÔI", "c157-MMT-TTDL", "2017-09-01"},
        {"HV-034", "PHAN VĂN HIẾU", "c157-DKTH", "2021-10-01"},
        {"HV-035", "NGUYỄN QUỐC TUẤN", "c157-DKTH", "2021-10-01"},
        {"HV-036", "CHU THỊ THU HOÀI", "c157-DKTH", "2021-10-01"},
        {"HV-037", "NGUYỄN CÔNG BÌNH NGUYÊN", "c157-DKTH", "2021-10-01"},
        {"HV-038", "ĐÀO VIẾT ĐOÀN", "c157-DKTH", "2021-10-01"},
        {"HV-039", "NGUYỄN THỊ NHƯ HUỲNH", "c157-DKTH", "2021-10-01"},
        {"HV-040", "NGUYỄN QUÝ DƯƠNG", "c157-TLPK1", "2021-10-01"},
        {"HV-041", "PHẠM VĂN TÚ", "c157-TLPK1", "2021-10-01"},
        {"HV-042", "NGUYỄN ĐĂNG TIẾN", "c157-TLPK1", "2021-10-01"},
        {"HV-043", "DƯ MINH ĐỨC", "c157-TLPK1", "2021-10-01"},
        {"HV-044", "TẠ ANH DŨNG", "c157-TLPK1", "2021-10-01"},
        {"HV-045", "HÀ VĂN NGHIỆP", "c157-TLPK1", "2021-10-01"},
        {"HV-046", "NGUYỄN THẾ HIẾU", "c157-TLPK1", "2021-10-01"},
        {"HV-047", "NGUYỄN ĐÌNH ĐỨC", "c157-TLPK1", "2021-10-01"},
        {"HV-048", "MAI VĂN SƠN", "c157-TLPK1", "2021-10-01"},
        {"HV-049", "NGUYỄN ĐỨC CHIẾN", "c157-TLPK1", "2021-10-01"},
        {"HV-050", "HOÀNG ANH TUẤN", "c157-TLPK1", "2021-10-01"},
        {"HV-051", "NINH VIẾT TÀI", "c157-TLPK1", "2021-10-01"},
        {"HV-052", "TRẦN QUANG THẮNG", "c157-TLPK1", "2021-10-01"},
        {"HV-053", "TRẦN VĂN BÌNH", "c157-TLPK1", "2021-10-01"},
        {"HV-054", "PHAN HUY TÚ", "c157-TLPK1", "2018-08-01"},
        {"HV-055", "ĐÀO DUY KHANG", "c157-TLPK1", "2021-10-01"},
        {"HV-056", "NGUYỄN TRẦN THIỆN NHÂN", "c157-TLPK1", "2021-10-01"},
        {"HV-057", "TRẦN TIẾN DŨNG", "c157-TLPK2", "2021-10-01"},
        {"HV-058", "CAO XUÂN ĐÔNG", "c157-TLPK2", "2021-10-01"},
        {"HV-059", "ĐẶNG ĐÌNH ĐỨC", "c157-TLPK2", "2021-10-01"},
        {"HV-060", "DƯƠNG LÊ CÔNG HẢI", "c157-TLPK2", "2021-10-01"},
        {"HV-061", "NGUYỄN TRUNG HIẾU", "c157-TLPK2", "2021-10-01"},
        {"HV-062", "ĐỖ VĂN HÙNG", "c157-TLPK2", "2021-10-01"},
        {"HV-063", "CAO DUY KHÁNH", "c157-TLPK2", "2021-10-01"},
        {"HV-064", "QUÁCH HOÀNG MINH", "c157-TLPK2", "2021-10-01"},
        {"HV-065", "HUỲNH THANH NAM", "c157-TLPK2", "2021-10-01"},
        {"HV-066", "NGUYỄN VÕ ĐỨC QUANG", "c157-TLPK2", "2021-10-01"},
        {"HV-067", "PHẠM KIẾN THÀNH", "c157-TLPK2", "2021-10-01"},
        {"HV-068", "ĐẶNG HỒNG THÁI", "c157-TLPK2", "2021-10-01"},
        {"HV-069", "NGUYỄN QUỐC THÁI", "c157-TLPK2", "2021-10-01"},
        {"HV-070", "HOÀNG ĐỨC TOÀN", "c157-TLPK2", "2021-10-01"},
        {"HV-071", "LÊ ANH TUẤN", "c157-TLPK2", "2021-10-01"},
        {"HV-072", "TỐNG QUANG TÚ", "c157-TLPK2", "2021-10-01"},
        {"HV-073", "LIÊU ANH VŨ", "c157-TLPK2", "2021-10-01"},
        {"HV-074", "PHẠM VĂN VŨ", "c157-TLPK2", "2021-10-01"},
        {"HV-075", "NGUYỄN ANH TUẤN", "c157-TLHQ", "2021-10-01"},
        {"HV-076", "NGUYỄN THANH SƠN", "c157-TLHQ", "2021-10-01"},
        {"HV-077", "NGUYỄN MINH TUẤN", "c157-TLHQ", "2021-10-01"},
        {"HV-078", "ĐẶNG TRỌNG LÂM", "c157-TLHQ", "2021-10-01"},
        {"HV-079", "ĐINH TRỌNG ĐẠO", "c157-TLHQ", "2021-10-01"},
        // Dai doi c158: 70 hoc vien
        {"HV-080", "NGUYỄN VĂN MẠNH", "c158-BDATTT", "2022-10-01"},
        {"HV-081", "PHẠM THỊ TUYẾN", "c158-BDATTT", "2022-10-01"},
        {"HV-082", "TRẦN TIẾN", "c158-BDATTT", "2022-10-01"},
        {"HV-083", "NGUYỄN ANH TÍN", "c158-BDATTT", "2022-10-01"},
        {"HV-084", "BÙI MINH TUYỀN", "c158-BDATTT", "2022-10-01"},
        {"HV-085", "BÙI PHI HÙNG", "c158-BDATTT", "2022-10-01"},
        {"HV-086", "NGUYỄN TIẾN LONG", "c158-BDATTT", "2022-10-01"},
        {"HV-087", "PHAN THANH TÙNG", "c158-BDATTT", "2022-10-01"},
        {"HV-088", "PHÙNG QUỐC BÌNH", "c158-DTH", "2022-10-01"},
        {"HV-089", "TRẦN DANH ĐỨC", "c158-DTH", "2022-10-01"},
        {"HV-090", "ĐOÀN QUỐC KHÁNH", "c158-DTH", "2022-10-01"},
        {"HV-091", "TRƯƠNG KHÁNH LINH", "c158-DTH", "2022-10-01"},
        {"HV-092", "LÊ NHƯ THẾ", "c158-DTH", "2022-10-01"},
        {"HV-093", "NGUYỄN VĂN CHÍ THIỆN", "c158-DTH", "2022-10-01"},
        {"HV-094", "TRẦN MINH THUẬN", "c158-DTH", "2022-10-01"},
        {"HV-095", "VƯƠNG QUỐC QUÂN", "c158-DTH", "2022-10-01"},
        {"HV-096", "HÀ MINH QUANG", "c158-DTH", "2022-10-01"},
        {"HV-097", "LÊ TRẦN ĐĂNG PHONG", "c158-DTH", "2022-10-01"},
        {"HV-098", "NGUYỄN VIẾT HẢI PHONG", "c158-DTH", "2022-10-01"},
        {"HV-099", "TRẦN NGỌC PHÚC", "c158-DTH", "2022-10-01"},
        {"HV-100", "PHAN VĂN TRUNG", "c158-DTH", "2022-10-01"},
        {"HV-101", "LÂM PHÚC TRƯỜNG AN", "c158-CNTT", "2022-10-01"},
        {"HV-102", "TRẦN THỊ NGỌC BÍCH", "c158-CNTT", "2022-10-01"},
        {"HV-103", "TRẦN NAM HẢI", "c158-CNTT", "2022-08-01"},
        {"HV-104", "TRẦN MINH HIẾU", "c158-CNTT", "2022-10-01"},
        {"HV-105", "NGUYỄN TRỊNH BẢO LONG", "c158-CNTT", "2022-10-01"},
        {"HV-106", "CHÂU THỊ HOÀNG MỸ", "c158-CNTT", "2022-10-01"},
        {"HV-107", "NGUYỄN QUANG PHÚC", "c158-CNTT", "2022-10-01"},
        {"HV-108", "PHẠM TRẦN NHẬT QUANG", "c158-CNTT", "2022-10-01"},
        {"HV-109", "ĐỖ SAN SAN", "c158-CNTT", "2022-10-01"},
        {"HV-110", "VÕ TÁ THỌ", "c158-CNTT", "2018-09-01"},
        {"HV-111", "NGUYỄN THÀNH AN TÔN", "c158-CNTT", "2022-10-01"},
        {"HV-112", "NGUYỀN THỊ VINH", "c158-CNTT", "2022-10-01"},
        {"HV-113", "PHẠM XUÂN HOÀN", "c158-TLPK", "2022-10-01"},
        {"HV-114", "NGUYỄN ĐÌNH LỘC", "c158-TLPK", "2022-10-01"},
        {"HV-115", "NGUYỄN ĐỨC TRUNG", "c158-TLPK", "2022-10-01"},
        {"HV-116", "NGUYỄN QUANG HUY", "c158-TLPK", "2022-10-01"},
        {"HV-117", "HOÀNG ANH VŨ", "c158-TLPK", "2022-10-01"},
        {"HV-118", "NGUYỄN TRUNG HIẾU", "c158-TLPK", "2022-10-01"},
        {"HV-119", "NGUYỄN ĐỨC NHẬT", "c158-TLPK", "2022-10-01"},
        {"HV-120", "NGUYỄN PHƯỚC QUÝ AN", "c158-TLPK", "2022-10-01"},
        {"HV-121", "BÙI ĐỖ MINH ĐÌNH", "c158-TLPK", "2022-10-01"},
        {"HV-122", "TRẦN CHÍ BẢO", "c158-TLPK", "2022-10-01"},
        {"HV-123", "PHẠM HOÀNG QUÂN", "c158-TLPK", "2022-10-01"},
        {"HV-124", "NGUYỄN VĂN TÚ", "c158-TLPK", "2022-10-01"},
        {"HV-125", "PHAN VĂN HIẾU", "c158-TLPK", "2019-10-01"},
        {"HV-126", "BÙI HẢI AN", "c158-PTDL", "2022-10-01"},
        {"HV-127", "NGUYỄN VĂN ANH", "c158-PTDL", "2022-10-01"},
        {"HV-128", "HOÀNG TRỌNG KHÁNH", "c158-PTDL", "2022-10-01"},
        {"HV-129", "HOÀNG VĂN NGUYÊN", "c158-PTDL", "2022-10-01"},
        {"HV-130", "LÊ THỊ MAI", "c158-PTDL", "2022-10-01"},
        {"HV-131", "MAI VŨ NGUYỆT ANH", "c158-PTDL", "2022-10-01"},
        {"HV-132", "NGUYỄN HỮU THẮNG", "c158-PTDL", "2022-10-01"},
        {"HV-133", "ĐẦU VŨ THỊNH", "c158-PTDL", "2022-10-01"},
        {"HV-134", "PHẠM QUANG PHÁT", "c158-NL", "2022-10-01"},
        {"HV-135", "TRƯƠNG THẾ ANH", "c158-NL", "2022-10-01"},
        {"HV-136", "HOÀNG NGỌC LONG", "c158-NL", "2022-10-01"},
        {"HV-137", "HUỲNH BỮU KHANG", "c158-NL", "2022-10-01"},
        {"HV-138", "LÊ TRỌNG THƯỞNG", "c158-NL", "2022-10-01"},
        {"HV-139", "LƯU KIM TOÀN", "c158-NL", "2022-10-01"},
        {"HV-140", "NGUYỄN TẤN SANG", "c158-NL", "2022-10-01"},
        {"HV-141", "NGUYỄN BÁ TƯỚC", "c158-NL", "2022-10-01"},
        {"HV-142", "LÊ ĐỨC Ý", "c158-ANHTTT", "2022-10-01"},
        {"HV-143", "NGUYỄN ĐỨC HÒA", "c158-ANHTTT", "2022-10-01"},
        {"HV-144", "LÊ HUỲNH ĐỨC", "c158-ANHTTT", "2022-10-01"},
        {"HV-145", "HOÀNG THỊ KHÁNH LINH", "c158-ANHTTT", "2022-10-01"},
        {"HV-146", "LƯỜNG THỊ NGÀN", "c158-ANHTTT", "2022-10-01"},
        {"HV-147", "LÊ QUANG TRƯỜNG ANH", "c158-ANHTTT", "2022-10-01"},
        {"HV-148", "PHAN XUÂN TRÁNG", "c158-ANHTTT", "2022-10-01"},
        {"HV-149", "NGUYỄN LÊ HỒNG NHUNG", "c158-ANHTTT", "2022-10-01"},
        // Dai doi c159: 73 hoc vien
        {"HV-150", "HỒ SỸ VINH", "c159-CNTT1", "2023-09-01"},
        {"HV-151", "HỨA THU TRÀ", "c159-CNTT1", "2023-09-01"},
        {"HV-152", "NGUYỄN NGỌC KHUÊ", "c159-CNTT1", "2023-09-01"},
        {"HV-153", "PHẠM THỊ BÌNH", "c159-CNTT1", "2023-09-01"},
        {"HV-154", "HUỲNH THẢO QUYÊN", "c159-CNTT1", "2023-09-01"},
        {"HV-155", "PHẠM THỊ THÙY", "c159-CNTT1", "2023-09-01"},
        {"HV-156", "TRÁNG THỊ NHUNG", "c159-CNTT1", "2023-09-01"},
        {"HV-157", "PHẠM MINH HIẾU", "c159-CNTT1", "2023-09-01"},
        {"HV-158", "HOÀNG THỊ BÍCH TRÂM", "c159-CNTT1", "2023-09-01"},
        {"HV-159", "LƯƠNG HỒNG QUYÊN", "c159-CNTT1", "2022-10-01"},
        {"HV-160", "ĐẶNG THỊ HỒNG XUÂN", "c159-CNTT1", "2023-09-01"},
        {"HV-161", "LÊ THỊ HỒNG NGỌC", "c159-CNTT1", "2023-09-01"},
        {"HV-162", "VŨ LÊ NGỌC MAI", "c159-CNTT1", "2023-09-01"},
        {"HV-163", "NGUYỄN TRỌNG LINH", "c159-CNTT1", "2023-09-01"},
        {"HV-164", "NGUYỄN HUY HOÀNG", "c159-CNTT1", "2023-09-01"},
        {"HV-165", "LÙ NGUYỄN BIÊN HÒA", "c159-CNTT1", "2023-09-01"},
        {"HV-166", "BÙI QUÝ TRƯỜNG", "c159-CNTT1", "2023-09-01"},
        {"HV-167", "TRỊNH MINH TRÍ", "c159-CNTT1", "2023-09-01"},
        {"HV-168", "LÊ TRÍ DŨNG", "c159-CNTT1", "2023-09-01"},
        {"HV-169", "ĐÀO TRỌNG THUYÊN", "c159-CNTT1", "2023-09-01"},
        {"HV-170", "ĐÀO VIỆT TOÀN", "c159-CNTT1", "2021-10-01"},
        {"HV-171", "DƯƠNG CÔNG LƯƠNG", "c159-CNTT1", "2023-09-01"},
        {"HV-172", "NGUYỄN TÔ KHANG VINH", "c159-CNTT1", "2023-09-01"},
        {"HV-173", "Phạm Tiến Dũng", "c159-CNTT2", "2023-09-01"},
        {"HV-174", "NGUYỄN ĐÌNH TƯ", "c159-CNTT2", "2023-09-01"},
        {"HV-175", "PHẠM PU TINL", "c159-CNTT2", "2023-09-01"},
        {"HV-176", "NGUYỄN CẢNH HIỆP", "c159-CNTT2", "2023-09-01"},
        {"HV-177", "CAO VIỆT NHẬT", "c159-CNTT2", "2023-09-01"},
        {"HV-178", "TRẦN THANH TÙNG", "c159-CNTT2", "2023-09-01"},
        {"HV-179", "LÊ THẾ BÌNH", "c159-CNTT2", "2023-09-01"},
        {"HV-180", "PHAN KHÔI NGUYÊN", "c159-CNTT2", "2023-09-01"},
        {"HV-181", "BÙI ĐỨC BẰNG", "c159-CNTT2", "2023-09-01"},
        {"HV-182", "QUẢN ANH MINH", "c159-CNTT2", "2023-09-01"},
        {"HV-183", "NGUYỄN CÔNG NAM", "c159-CNTT2", "2023-09-01"},
        {"HV-184", "VŨ NAM KHÁNH", "c159-CNTT2", "2023-09-01"},
        {"HV-185", "VŨ NGUYỄN TUẤN KIỆT", "c159-CNTT2", "2023-09-01"},
        {"HV-186", "NGUYỄN PHƯƠNG TÂY", "c159-CNTT2", "2022-02-01"},
        {"HV-187", "HOÀNG PHẠM MINH NHẬT", "c159-CNTT2", "2023-09-01"},
        {"HV-188", "NGUYỄN HOÀNG THÁI EM", "c159-CNTT2", "2023-09-01"},
        {"HV-189", "LÝ AN NINH", "c159-CNTT2", "2023-09-01"},
        {"HV-190", "Trần Văn Tính", "c159-CNTT2", "2023-09-01"},
        {"HV-191", "Đào Hữu Giang", "c159-CNTT2", "2023-09-01"},
        {"HV-192", "Huỳnh Tiến Hùng", "c159-CNTT2", "2023-09-01"},
        {"HV-193", "Bùi Gia Hiếu", "c159-CNTT2", "2023-09-01"},
        {"HV-194", "Nguyễn Phi Hùng", "c159-CNTT2", "2023-09-01"},
        {"HV-195", "TỐNG VĂN ĐÔNG", "c159-CNTT3", "2023-09-01"},
        {"HV-196", "ĐỖ MẠNH THÀNH CÔNG", "c159-CNTT3", "2023-09-01"},
        {"HV-197", "LÊ QUANG NAM", "c159-CNTT3", "2023-09-01"},
        {"HV-198", "TRẦN TUẤN DŨNG", "c159-CNTT3", "2023-09-01"},
        {"HV-199", "ĐINH THÀNH NGUYÊN", "c159-CNTT3", "2023-09-01"},
        {"HV-200", "TRƯƠNG VĂN AN", "c159-CNTT3", "2023-09-01"},
        {"HV-201", "NGUYỄN NGỌC QUỐC ANH", "c159-CNTT3", "2023-09-01"},
        {"HV-202", "TÔ THÀNH TÂN", "c159-CNTT3", "2019-08-01"},
        {"HV-203", "ĐẶNG NGỌC KHÁNH", "c159-CNTT3", "2023-09-01"},
        {"HV-204", "BÙI QUANG MINH", "c159-CNTT3", "2023-09-01"},
        {"HV-205", "LẠI ĐỨC TÙNG", "c159-CNTT3", "2023-09-01"},
        {"HV-206", "NGÔ QUANG HIẾU", "c159-CNTT3", "2023-09-01"},
        {"HV-207", "TRẦN VĂN TUẤN VŨ", "c159-CNTT3", "2023-09-01"},
        {"HV-208", "NGUYỄN ĐỨC MẠNH", "c159-CNTT3", "2023-09-01"},
        {"HV-209", "PHẠM THÀNH ĐẠT", "c159-CNTT3", "2023-09-01"},
        {"HV-210", "ĐỖ PHÚ LUẬN", "c159-CNTT3", "2023-09-01"},
        {"HV-211", "BÙI DUY HIẾU", "c159-CNTT3", "2023-09-01"},
        {"HV-212", "NGUYỄN HUY HOÀNG", "c159-CNTT3", "2023-09-01"},
        {"HV-213", "NGUYỄN HOÀNG PHÚC", "c159-CNTT3", "2023-09-01"},
        {"HV-214", "NGUYỄN QUỐC TIẾN", "c159-CNTT3", "2019-08-01"},
        {"HV-215", "TRẦN HOÀNG NGỌC ĐẠT", "c159-CNTT3", "2023-09-01"},
        {"HV-216", "NGUYỄN LÊ KHANG", "c159-CNTT3", "2023-09-01"},
        {"HV-217", "HUỲNH ĐỨC", "c159-TLHQ", "2023-10-01"},
        {"HV-218", "VŨ TRUNG HIẾU", "c159-TLHQ", "2023-09-01"},
        {"HV-219", "LÊ TRỌNG HÒA", "c159-TLHQ", "2022-10-01"},
        {"HV-220", "PHAN NGỌC THÀNH NHÂN", "c159-TLHQ", "2023-09-01"},
        {"HV-221", "ĐỖ DUY KHANG", "c159-TLHQ", "2023-09-01"},
        {"HV-222", "NGUYỄN TIẾN TÀI", "c159-TLHQ", "2023-09-01"},
        // Dai doi c160: 89 hoc vien
        {"HV-253", "TRẦN TRỌNG HẢI ĐĂNG", "c160-CNTT1", "2024-09-01"},
        {"HV-254", "BÙI TRUNG KIÊN", "c160-CNTT1", "2024-09-01"},
        {"HV-255", "LÊ XUÂN BÁCH", "c160-CNTT1", "2024-09-01"},
        {"HV-256", "TRẦN DUY PHÚC", "c160-CNTT1", "2024-09-01"},
        {"HV-257", "LƯƠNG MINH TUẤN", "c160-CNTT1", "2024-09-01"},
        {"HV-258", "SƠN HUỲNH NHƯ", "c160-CNTT1", "2024-09-01"},
        {"HV-259", "VŨ NGỌC TRƯỜNG SƠN", "c160-CNTT1", "2024-09-01"},
        {"HV-260", "TẠ TUẤN LINH", "c160-CNTT1", "2023-09-01"},
        {"HV-261", "ĐẶNG NGỌC CHINH", "c160-CNTT1", "2020-10-01"},
        {"HV-262", "NGUYỄN ĐÌNH TÙNG LÂM", "c160-CNTT1", "2024-09-01"},
        {"HV-263", "NGÔ THANH XUÂN GIAO", "c160-CNTT1", "2024-09-01"},
        {"HV-264", "TRẦN THỊ NHƯ QUỲNH", "c160-CNTT1", "2024-09-01"},
        {"HV-265", "NGUYỄN MINH HIẾU", "c160-CNTT1", "2024-09-01"},
        {"HV-266", "PHẠM THỊ YẾN NHI", "c160-CNTT1", "2024-09-01"},
        {"HV-267", "NGUYỄN VÕ TRUNG HIẾU", "c160-CNTT1", "2024-09-01"},
        {"HV-268", "HỒ PHAN VÂN LONG", "c160-CNTT1", "2024-09-01"},
        {"HV-269", "VŨ QUANG TIẾN", "c160-CNTT1", "2024-09-01"},
        {"HV-270", "ĐOÀN MINH TUẤN", "c160-CNTT1", "2024-09-01"},
        {"HV-271", "NGUYỄN ANH KHOA", "c160-CNTT1", "2024-09-01"},
        {"HV-272", "ĐINH THỊ YẾN", "c160-CNTT1", "2024-09-01"},
        {"HV-273", "LÊ QUANG HUY", "c160-CNTT1", "2024-09-01"},
        {"HV-274", "ĐÀM CÔNG TÂM", "c160-CNTT1", "2024-09-01"},
        {"HV-275", "HOÀNG NAM KHÁNH", "c160-CNTT1", "2024-09-01"},
        {"HV-276", "LÊ QUANG HUY", "c160-CNTT1", "2024-09-01"},
        {"HV-277", "TRƯƠNG VI THIỆN", "c160-CNTT2", "2024-09-01"},
        {"HV-278", "PHẠM TIẾN ĐẠT", "c160-CNTT2", "2024-09-01"},
        {"HV-279", "NGUYỄN TRỌNG BẢO", "c160-CNTT2", "2024-09-01"},
        {"HV-280", "NGUYỄN HỮU TRƯỜNG SƠN", "c160-CNTT2", "2024-09-01"},
        {"HV-281", "LÊ KHẢ DUY", "c160-CNTT2", "2024-09-01"},
        {"HV-282", "HUỲNH GIA HÂN", "c160-CNTT2", "2024-09-01"},
        {"HV-283", "PHAN ĐĂNG XUÂN", "c160-CNTT2", "2024-09-01"},
        {"HV-284", "HOÀNG HẢI ĐĂNG", "c160-CNTT2", "2024-09-01"},
        {"HV-285", "BHNƯỚCH THỊ Y THAO", "c160-CNTT2", "2024-09-01"},
        {"HV-286", "PHẠM ĐỨC ANH", "c160-CNTT2", "2024-09-01"},
        {"HV-287", "PHẠM HUYỀN TRANG", "c160-CNTT2", "2024-09-01"},
        {"HV-288", "BÙI TRI ĐÍCH", "c160-CNTT2", "2023-09-01"},
        {"HV-289", "PHẠM VĂN TRÀ", "c160-CNTT2", "2024-09-01"},
        {"HV-290", "NGUYỄN BẢO LONG", "c160-CNTT2", "2024-09-01"},
        {"HV-291", "TRƯƠNG HOÀNG MINH", "c160-CNTT2", "2024-09-01"},
        {"HV-292", "LÊ MINH HÙNG", "c160-CNTT2", "2023-09-01"},
        {"HV-293", "VŨ NGỌC QUYẾT", "c160-CNTT2", "2024-09-01"},
        {"HV-294", "NGUYỄN VIỆT HOÀNG", "c160-CNTT2", "2024-09-01"},
        {"HV-295", "ĐOÀN TUẤN MINH", "c160-CNTT2", "2024-09-01"},
        {"HV-296", "PHÙNG VINH HIỂN", "c160-CNTT2", "2024-09-01"},
        {"HV-297", "VÀNG THỊ VI", "c160-CNTT2", "2024-09-01"},
        {"HV-298", "NGUYỄN NGỌC NAM KHÁNH", "c160-CNTT2", "2024-09-01"},
        {"HV-299", "ĐỖ QUÝ BẮC", "c160-CNTT2", "2024-09-01"},
        {"HV-300", "VŨ THỊ THANH XUÂN", "c160-CNTT2", "2024-09-01"},
        {"HV-301", "NGUYỄN NGỌC LINH", "c160-TTNT", "2024-09-01"},
        {"HV-302", "NGUYỄN THỊ TÙNG CHI", "c160-TTNT", "2024-09-01"},
        {"HV-303", "BÙI NAM ĐÔNG", "c160-TTNT", "2024-09-01"},
        {"HV-304", "NGUYỄN VĂN QUANG HUY", "c160-TTNT", "2024-09-01"},
        {"HV-305", "NGUYỄN LÊ MINH VŨ", "c160-TTNT", "2024-09-01"},
        {"HV-306", "NGUYỄN BẢO DUY", "c160-TTNT", "2024-09-01"},
        {"HV-307", "TRẦN NAM KHÁNH", "c160-TTNT", "2024-09-01"},
        {"HV-308", "VŨ NGỌC BẢO", "c160-TTNT", "2024-09-01"},
        {"HV-309", "HẢNG THỊ MÁI", "c160-TTNT", "2024-09-01"},
        {"HV-310", "LÊ ANH MINH", "c160-TTNT", "2024-09-01"},
        {"HV-311", "NGUYỄN ĐỨC THỊNH", "c160-TTNT", "2024-09-01"},
        {"HV-312", "LÊ HOÀNG TIẾN ĐẠT", "c160-TTNT", "2024-09-01"},
        {"HV-313", "VŨ VĂN DƯƠNG", "c160-TTNT", "2024-09-01"},
        {"HV-314", "LÊ VĂN HIẾU", "c160-TTNT", "2024-09-01"},
        {"HV-315", "NGUYỄN QUANG HƯNG", "c160-TTNT", "2024-09-01"},
        {"HV-316", "TÔN LONG KHÁNH", "c160-BDATTT", "2024-09-01"},
        {"HV-317", "LÝ QUANG TRÍ", "c160-BDATTT", "2024-09-01"},
        {"HV-318", "BÙI THỊ KIM NGÂN", "c160-BDATTT", "2024-09-01"},
        {"HV-319", "NGUYỄN VŨ THÁI DƯƠNG", "c160-BDATTT", "2024-09-01"},
        {"HV-320", "NGUYỄN THỊ HƯƠNG", "c160-BDATTT", "2024-09-01"},
        {"HV-321", "HỒ QUANG VINH", "c160-BDATTT", "2024-09-01"},
        {"HV-322", "TRẦN PHÚ QUÝ", "c160-BDATTT", "2023-09-01"},
        {"HV-323", "DƯƠNG THỊ THU THỦY", "c160-BDATTT", "2024-09-01"},
        {"HV-324", "VŨ VĂN LONG", "c160-TBBKNL", "2024-09-01"},
        {"HV-325", "NGUYỄN QUANG MẠNH", "c160-TBBKNL", "2024-09-01"},
        {"HV-326", "NGUYỄN HẢI HÙNG", "c160-TBBKNL", "2024-09-01"},
        {"HV-327", "PHAN QUANG THẮNG", "c160-TBBKNL", "2024-09-01"},
        {"HV-328", "HỒ KHẮC PHAN", "c160-TBBKNL", "2024-09-01"},
        {"HV-329", "NGUYỄN SƠN THÀNH", "c160-TBBKNL", "2024-09-01"},
        {"HV-330", "NGUYỄN LÂM DANH", "c160-TBBKNL", "2024-09-01"},
        {"HV-331", "VÕ THẾ VĂN", "c160-TBBKNL", "2024-09-01"},
        {"HV-332", "TÒNG THANH ĐỊNH", "c160-TBBKNL", "2024-09-01"},
        {"HV-333", "LÊ TRỌNG ĐỨC", "c160-TBBKNL", "2024-09-01"},
        {"HV-334", "VŨ MẠNH HOÀNG", "c160-TKCTTL", "2024-09-01"},
        {"HV-335", "NGUYỄN THẾ KIỆT", "c160-TKCTTL", "2024-09-01"},
        {"HV-336", "BÙI XUÂN ĐẠT", "c160-TKCTTL", "2024-09-01"},
        {"HV-337", "TRỊNH QUANG MINH", "c160-TKCTTL", "2024-09-01"},
        {"HV-338", "THÁI HOÀNG ANH", "c160-TKCTTL", "2024-09-01"},
        {"HV-339", "NGUYỄN QUANG VINH", "c160-TKCTTL", "2024-09-01"},
        {"HV-340", "HOÀNG ĐẠI LONG", "c160-TKCTTL", "2024-09-01"},
        {"HV-341", "BÙI NHẬT MINH", "c160-TKCTTL", "2024-09-01"},
        // Dai doi cCLC: 90 hoc vien
        {"HV-223", "HOÀNG MINH BẢO", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-224", "NGUYỄN NGỌC BÍCH", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-225", "TRẦN KIM CHÂU", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-226", "NGUYỄN TRUNG ĐỊNH", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-227", "NGUYỄN TUẤN GIANG", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-228", "PHAN ĐÌNH HẢI", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-229", "PHAN VĂN LƯU", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-230", "LÊ DUY MẠNH", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-231", "NGUYỄN HOÀNG MINH", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-232", "CHU CÔNG NGHĨA", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-233", "NGUYỄN HỒNG NHUNG", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-234", "LÊ MINH TÀI", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-235", "DƯƠNG THẦN THI", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-236", "TẠ ĐỨC THỌ", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-237", "BÙI QUANG VŨ", "cCLC-ANHTTT-K23", "2023-09-01"},
        {"HV-238", "ĐẶNG THỊ HỒNG CHINH", "cCLC-TT-K23", "2023-09-01"},
        {"HV-239", "HÀ HỒNG ĐĂNG", "cCLC-TT-K23", "2023-09-01"},
        {"HV-240", "DIỆP VĂN DU", "cCLC-TT-K23", "2023-09-01"},
        {"HV-241", "ĐÀO MINH ĐỨC", "cCLC-TT-K23", "2023-09-01"},
        {"HV-242", "ĐINH VĂN HÙNG", "cCLC-TT-K23", "2023-09-01"},
        {"HV-243", "VI VĂN HUYỆN", "cCLC-TT-K23", "2023-09-01"},
        {"HV-244", "ĐẶNG QUANG MINH", "cCLC-TT-K23", "2023-09-01"},
        {"HV-245", "NGUYỄN THỊ THANH NGÂN", "cCLC-TT-K23", "2023-09-01"},
        {"HV-246", "TRẦN KHÁNH NGUYÊN", "cCLC-TT-K23", "2023-09-01"},
        {"HV-247", "HOÀNG GIA NHẬT", "cCLC-TT-K23", "2023-09-01"},
        {"HV-248", "LÒ VĂN THÁI", "cCLC-TT-K23", "2023-09-01"},
        {"HV-249", "LÊ QUANG THẮNG", "cCLC-TT-K23", "2023-09-01"},
        {"HV-250", "BÙI XUÂN THANH", "cCLC-TT-K23", "2023-09-01"},
        {"HV-251", "NGÔ THỊ THU THẢO", "cCLC-TT-K23", "2023-09-01"},
        {"HV-252", "NGUYỄN VĂN THỌ", "cCLC-TT-K23", "2023-09-01"},
        {"HV-342", "HOÀNG QUỐC BẢO", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-343", "VŨ ĐỨC CƯỜNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-344", "VŨ DUY CƯỜNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-345", "ĐỒNG MINH CHUNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-346", "TẠ ĐỨC ANH HÙNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-347", "NGUYỄN HUY HÙNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-348", "TRẦN TUẤN KHANG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-349", "HÀ HUY NGHĨA", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-350", "NGHIÊM THỊ NHÀN", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-351", "TRỊNH MINH TIẾN", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-352", "LÊ ĐÌNH TÙNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-353", "NGUYỄN THANH TÙNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-354", "NGUYỄN HUY TƯỜNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-355", "NGUYỄN DƯƠNG KHÁNH TRUNG", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-356", "ĐỖ VĂN QUỐC VIỆT", "cCLC-ANHTTT-K24", "2024-09-01"},
        {"HV-357", "PHẠM HOÀNG ANH", "cCLC-TT-K24", "2024-09-01"},
        {"HV-358", "NGUYỄN THANH BÌNH", "cCLC-TT-K24", "2024-09-01"},
        {"HV-359", "PHÚC VĂN ĐỨC", "cCLC-TT-K24", "2024-09-01"},
        {"HV-360", "MAI MINH HOÀNG", "cCLC-TT-K24", "2024-09-01"},
        {"HV-361", "BÙI QUÝ HƯNG", "cCLC-TT-K24", "2024-09-01"},
        {"HV-362", "HOÀNG LÊ NAM KHÁNH", "cCLC-TT-K24", "2024-09-01"},
        {"HV-363", "NGUYỄN GIA KHÁNH", "cCLC-TT-K24", "2024-09-01"},
        {"HV-364", "NGUYỄN THÀNH LONG", "cCLC-TT-K24", "2024-09-01"},
        {"HV-365", "TẠ ĐỨC MINH", "cCLC-TT-K24", "2024-09-01"},
        {"HV-366", "TRẦN TRỌNG HẢI NINH", "cCLC-TT-K24", "2024-09-01"},
        {"HV-367", "NGUYỄN PHÚC NGUYÊN", "cCLC-TT-K24", "2024-09-01"},
        {"HV-368", "ĐỖ VĂN THUẬN", "cCLC-TT-K24", "2024-09-01"},
        {"HV-369", "NGUYỄN HỮU TRƯỜNG", "cCLC-TT-K24", "2024-09-01"},
        {"HV-370", "LÊ HOÀNG VIỆT", "cCLC-TT-K24", "2024-09-01"},
        {"HV-371", "LÊ QUỐC VỸ", "cCLC-TT-K24", "2024-09-01"},
        {"HV-372", "HOÀNG BẢO MINH", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-373", "BẠCH NGUYỄN THÁI HOÀNG", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-374", "NGUYỄN THÁI THỌ", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-375", "NGUYỄN MINH TÂM", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-376", "ĐỖ HẢI PHÚ", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-377", "DƯƠNG HOÀNG PHONG", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-378", "PHAN MINH ĐỨC", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-379", "NGUYỄN THỊ KIM NGÂN", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-380", "TRẦN QUANG ANH", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-381", "PHẠM ÁNH NGỌC", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-382", "PHẠM TUẤN ANH", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-383", "LÊ GIA HUY", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-384", "LÊ THÀNH MUA", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-385", "DƯƠNG XUÂN ÂN ĐỨC", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-386", "LUYỆN NGỌC MINH", "cCLC-ANHTTT-K25", "2025-09-01"},
        {"HV-387", "LÊ ĐỨC TOÀN", "cCLC-TT-K25", "2025-09-01"},
        {"HV-388", "LÊ HỒNG MINH", "cCLC-TT-K25", "2025-09-01"},
        {"HV-389", "DƯƠNG KIẾN QUỐC", "cCLC-TT-K25", "2025-09-01"},
        {"HV-390", "TRẦN DUY HƯNG", "cCLC-TT-K25", "2025-09-01"},
        {"HV-391", "NGUYỄN HƯƠNG THẢO", "cCLC-TT-K25", "2025-09-01"},
        {"HV-392", "PHẠM XUÂN BẮC", "cCLC-TT-K25", "2025-09-01"},
        {"HV-393", "VŨ TIẾN DUY", "cCLC-TT-K25", "2025-09-01"},
        {"HV-394", "LÊ ĐỨC TUẤN", "cCLC-TT-K25", "2025-09-01"},
        {"HV-395", "NGUYỄN XUÂN QUYỀN", "cCLC-TT-K25", "2025-09-01"},
        {"HV-396", "ĐINH DUY THÁI", "cCLC-TT-K25", "2025-09-01"},
        {"HV-397", "TỐNG XUÂN HIỆP", "cCLC-TT-K25", "2025-09-01"},
        {"HV-398", "NGUYỄN XUÂN TỚI", "cCLC-TT-K25", "2025-09-01"},
        {"HV-399", "NGUYỄN TIẾN VIỆT", "cCLC-TT-K25", "2025-09-01"},
        {"HV-400", "LÊ THỊ THÙY TRANG", "cCLC-TT-K25", "2025-09-01"},
        {"HV-401", "ĐINH HUY HẢI", "cCLC-TT-K25", "2025-09-01"}
    };

    // CapBac 1="Chưa cập nhật", ChucVu 1="Học viên"
    for (const auto &row : kCadets) {
        const Domain::DonVi *lop = findDonViByKyHieu(QString::fromUtf8(row.kyHieuLop));
        if (!lop) continue;

        Domain::QuanNhan qn;
        qn.maQuanNhan = m_nextQuanNhanId++;
        qn.soHieu = QString::fromUtf8(row.soHieu);
        qn.hoTen = QString::fromUtf8(row.hoTen);
        qn.maCapBac = 1;
        qn.maChucVu = 1;
        qn.hoatDong = true;
        m_quanNhans.push_back(qn);

        Domain::QuaTrinhDonVi qt;
        qt.maQuanNhan = qn.maQuanNhan;
        qt.tuLuc = QDateTime(QDate::fromString(QString::fromUtf8(row.tuLucIso), Qt::ISODate), QTime(0, 0, 0));
        qt.maDonVi = lop->maDonVi;
        qt.denLuc = std::nullopt;
        m_quaTrinhDonVis.push_back(qt);
    }
}

} // namespace Data
