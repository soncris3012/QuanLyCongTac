#include "ui/pages/QuanTriPages.h"

#include "data/MockRepository.h"
#include "ui/dialogs/HeThongDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QLabel>
#include <QMessageBox>
#include <QSplitter>
#include <QTabWidget>
#include <QVBoxLayout>

namespace Ui {

// ============================================================================
// TaiKhoanPage
// ============================================================================

TaiKhoanPage::TaiKhoanPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("TÀI KHOẢN & PHÂN QUYỀN"));

    auto *themBtn = makeActionButton(QStringLiteral("Tạo tài khoản"), this);
    auto *khoaBtn = makeActionButton(QStringLiteral("Khóa/Mở khóa"), this);
    auto *capBtn = makeActionButton(QStringLiteral("Cấp quyền"), this);
    auto *thuHoiBtn = makeActionButton(QStringLiteral("Thu hồi quyền"), this);
    shell.actionLayout->addWidget(themBtn);
    shell.actionLayout->addWidget(khoaBtn);
    shell.actionLayout->addWidget(capBtn);
    shell.actionLayout->addWidget(thuHoiBtn);

    m_keyFilter = new QLineEdit(this);
    m_keyFilter->setPlaceholderText(QStringLiteral("Tìm tên đăng nhập hoặc họ tên quân nhân..."));
    m_keyFilter->setMinimumWidth(240);
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Từ khóa:"), this));
    shell.filterLayout->addWidget(m_keyFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    auto *splitter = new QSplitter(Qt::Vertical, this);
    auto *topPane = new QWidget(splitter);
    auto *topLay = new QVBoxLayout(topPane);
    topLay->setContentsMargins(0, 0, 0, 0);
    topLay->setSpacing(0);

    m_table = new QTableWidget(topPane);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Mã TK"), QStringLiteral("Tên đăng nhập"),
         QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"), QStringLiteral("Đơn vị"),
         QStringLiteral("Số quyền"), QStringLiteral("Trạng thái")},
        true, {34, 65, 140, 85, 200, 180, 80, 120}, 4);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    auto *tabs = new QTabWidget(splitter);
    m_permTable = new QTableWidget(tabs);
    setupDataTable(
        m_permTable,
        {QString(), QStringLiteral("Mã chức năng"), QStringLiteral("Tên chức năng"),
         QStringLiteral("Đơn vị phạm vi"), QStringLiteral("Bao gồm cấp dưới")},
        true, {34, 155, 290, 210, 140}, 2);
    tabs->addTab(m_permTable, QStringLiteral("Danh sách quyền theo phạm vi đơn vị"));

    splitter->addWidget(topPane);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    shell.bodyLayout->addWidget(splitter, 1);

    connect(themBtn, &QPushButton::clicked, this, &TaiKhoanPage::onThemTaiKhoan);
    connect(khoaBtn, &QPushButton::clicked, this, &TaiKhoanPage::onDaoKhoa);
    connect(capBtn, &QPushButton::clicked, this, &TaiKhoanPage::onCapQuyen);
    connect(thuHoiBtn, &QPushButton::clicked, this, &TaiKhoanPage::onThuHoiQuyen);
    connect(searchBtn, &QPushButton::clicked, this, &TaiKhoanPage::onSearch);
    connect(m_keyFilter, &QLineEdit::returnPressed, this, &TaiKhoanPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &TaiKhoanPage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &TaiKhoanPage::refreshPermissions);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &TaiKhoanPage::refresh);

    refresh();
}

void TaiKhoanPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void TaiKhoanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = m_keyFilter->text().trimmed();

    QList<Domain::TaiKhoan> filtered;
    for (const auto &tk : repo.taiKhoans()) {
        const auto *qn = repo.findQuanNhan(tk.maQuanNhan);
        if (!key.isEmpty()) {
            const QString target = QStringLiteral("%1 %2 %3").arg(tk.tenDangNhap, qn ? qn->hoTen : QString(), qn ? qn->soHieu : QString());
            if (!target.contains(key, Qt::CaseInsensitive)) continue;
        }
        filtered.push_back(tk);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const int prev = static_cast<int>(activeRowId(m_table));
    m_table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &tk = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        if (tk.maTaiKhoan == prev) restoreRow = r;

        const auto *qn = repo.findQuanNhan(tk.maQuanNhan);
        const int dvId = qn ? repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan) : 0;
        int permCount = 0;
        for (const auto &cq : repo.capQuyens()) {
            if (cq.maTaiKhoan == tk.maTaiKhoan) ++permCount;
        }

        setCheckCell(m_table, r, tk.maTaiKhoan);
        setTextCell(m_table, r, 1, QString::number(tk.maTaiKhoan), Qt::AlignCenter);
        setTextCell(m_table, r, 2, tk.tenDangNhap);
        setTextCell(m_table, r, 3, qn ? qn->soHieu : QString(), Qt::AlignCenter);
        setTextCell(m_table, r, 4, qn ? qn->hoTen : QString());
        setTextCell(m_table, r, 5, repo.tenDonViDayDu(dvId));
        setTextCell(m_table, r, 6, QString::number(permCount), Qt::AlignCenter);
        setTextCell(m_table, r, 7, tk.khoa ? QStringLiteral("Đang khóa") : QStringLiteral("Hoạt động"),
                    Qt::AlignCenter, tk.khoa ? QColor(QStringLiteral("#b91c1c")) : QColor(QStringLiteral("#15803d")));
    }

    adjustTableColumns(m_table, 4, true, 175);
    if (restoreRow >= 0) m_table->selectRow(restoreRow);
    else if (m_table->rowCount() > 0) m_table->selectRow(0);
    refreshPermissions();
}

void TaiKhoanPage::refreshPermissions() {
    m_permTable->setRowCount(0);
    const int tkId = static_cast<int>(activeRowId(m_table));
    if (tkId <= 0) return;

    const auto &repo = Data::MockRepository::instance();
    for (const auto &cq : repo.capQuyens()) {
        if (cq.maTaiKhoan != tkId) continue;
        const int r = m_permTable->rowCount();
        m_permTable->insertRow(r);

        QString tenCN;
        for (const auto &cn : repo.chucNangs()) {
            if (cn.maChucNang == cq.maChucNang) { tenCN = cn.tenChucNang; break; }
        }
        const QString key = QStringLiteral("%1|%2").arg(cq.maChucNang).arg(cq.maDonViPhamVi);
        setCheckCell(m_permTable, r, r + 1, key);
        setTextCell(m_permTable, r, 1, cq.maChucNang);
        setTextCell(m_permTable, r, 2, tenCN);
        setTextCell(m_permTable, r, 3, repo.tenDonViDayDu(cq.maDonViPhamVi));
        setTextCell(m_permTable, r, 4, cq.baoGomCapDuoi ? QStringLiteral("Có") : QStringLiteral("Chỉ đơn vị này"), Qt::AlignCenter);
    }
}

void TaiKhoanPage::onThemTaiKhoan() {
    TaiKhoanDialog dlg(this);
    dlg.exec();
}

void TaiKhoanPage::onDaoKhoa() {
    const int tkId = static_cast<int>(activeRowId(m_table));
    if (tkId <= 0) return;
    const auto res = Data::MockRepository::instance().daoKhoaTaiKhoan(tkId);
    if (!res.ok) showOpError(this, QStringLiteral("Không thể thao tác"), res.message);
}

void TaiKhoanPage::onCapQuyen() {
    const int tkId = static_cast<int>(activeRowId(m_table));
    if (tkId <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn tài khoản"), QStringLiteral("Vui lòng chọn tài khoản cần cấp quyền."));
        return;
    }
    CapQuyenDialog dlg(tkId, this);
    dlg.exec();
}

void TaiKhoanPage::onThuHoiQuyen() {
    const int tkId = static_cast<int>(activeRowId(m_table));
    const QString key = activeRowStrId(m_permTable);
    const QStringList parts = key.split(QLatin1Char('|'));
    if (tkId <= 0 || parts.size() != 2) {
        showOpError(this, QStringLiteral("Chưa chọn quyền"), QStringLiteral("Vui lòng chọn quyền cần thu hồi ở bảng phía dưới."));
        return;
    }
    const auto res = Data::MockRepository::instance().thuHoiQuyen(tkId, parts[0], parts[1].toInt());
    if (!res.ok) showOpError(this, QStringLiteral("Không thể thu hồi"), res.message);
}

// ============================================================================
// NhatKyPage
// ============================================================================

NhatKyPage::NhatKyPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("NHẬT KÝ THAO TÁC HỆ THỐNG"));

    auto *csvBtn = makeActionButton(QStringLiteral("Xuất CSV"), this);
    shell.actionLayout->addWidget(csvBtn);

    m_keyFilter = new QLineEdit(this);
    m_keyFilter->setPlaceholderText(QStringLiteral("Tìm đối tượng, chi tiết hoặc tài khoản..."));
    m_keyFilter->setMinimumWidth(220);

    m_loaiFilter = new QComboBox(this);
    m_loaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_loaiFilter->addItem(QStringLiteral("Kế hoạch / Công việc"), QStringLiteral("KE_HOACH"));
    m_loaiFilter->addItem(QStringLiteral("Hồ sơ duyệt"), QStringLiteral("HO_SO"));
    m_loaiFilter->addItem(QStringLiteral("Phân công"), QStringLiteral("PHAN_CONG"));
    m_loaiFilter->addItem(QStringLiteral("Báo cáo / Đánh giá"), QStringLiteral("BAO_CAO"));

    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Từ khóa:"), this));
    shell.filterLayout->addWidget(m_keyFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Nhóm đối tượng:"), this));
    shell.filterLayout->addWidget(m_loaiFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_table = new QTableWidget(this);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Mã NK"), QStringLiteral("Thời điểm"), QStringLiteral("Tài khoản"),
         QStringLiteral("Loại thao tác"), QStringLiteral("Đối tượng"), QStringLiteral("Mã đối tượng"),
         QStringLiteral("Chi tiết")},
        true, {34, 65, 130, 145, 135, 145, 95, 320}, 7);

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_table, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(csvBtn, &QPushButton::clicked, this, [this]() {
        exportTableToCsv(this, m_table, QStringLiteral("NhatKyThaoTac.csv"), true);
    });
    connect(searchBtn, &QPushButton::clicked, this, &NhatKyPage::onSearch);
    connect(m_keyFilter, &QLineEdit::returnPressed, this, &NhatKyPage::onSearch);
    connect(m_loaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &NhatKyPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &NhatKyPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &NhatKyPage::refresh);

    refresh();
}

void NhatKyPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void NhatKyPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = m_keyFilter->text().trimmed();
    const QString group = m_loaiFilter->currentData().toString();

    const auto &allLogs = repo.nhatKys();
    QList<Domain::NhatKyThaoTac> filtered;
    // Reverse order: newest on top
    for (int i = allLogs.size() - 1; i >= 0; --i) {
        const auto &nk = allLogs[i];
        if (!group.isEmpty() && !nk.doiTuong.contains(group, Qt::CaseInsensitive)) continue;
        const QString user = nk.maTaiKhoan.has_value() ? repo.tenNguoiDungTaiKhoan(*nk.maTaiKhoan) : QStringLiteral("Hệ thống");
        if (!key.isEmpty()) {
            const QString combined = QStringLiteral("%1 %2 %3 %4 %5").arg(user, nk.loaiThaoTac, nk.doiTuong, nk.maDoiTuong, nk.chiTiet);
            if (!combined.contains(key, Qt::CaseInsensitive)) continue;
        }
        filtered.push_back(nk);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    m_table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &nk = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        const QString user = nk.maTaiKhoan.has_value() ? repo.tenNguoiDungTaiKhoan(*nk.maTaiKhoan) : QStringLiteral("Hệ thống");

        setCheckCell(m_table, r, nk.maNhatKy);
        setTextCell(m_table, r, 1, QString::number(nk.maNhatKy), Qt::AlignCenter);
        setTextCell(m_table, r, 2, nk.thoiDiem.toString(QStringLiteral("dd/MM/yyyy HH:mm:ss")), Qt::AlignCenter);
        setTextCell(m_table, r, 3, user);
        setTextCell(m_table, r, 4, nk.loaiThaoTac, Qt::AlignCenter);
        setTextCell(m_table, r, 5, nk.doiTuong);
        setTextCell(m_table, r, 6, nk.maDoiTuong, Qt::AlignCenter);
        setTextCell(m_table, r, 7, nk.chiTiet);
    }
    adjustTableColumns(m_table, 7, true, 165);
}

// ============================================================================
// SaoLuuPage
// ============================================================================

SaoLuuPage::SaoLuuPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("LỊCH SỬ SAO LƯU & PHỤC HỒI"));

    auto *ghiBtn = makeActionButton(QStringLiteral("Ghi nhận sao lưu / phục hồi"), this);
    shell.actionLayout->addWidget(ghiBtn);

    m_loaiFilter = new QComboBox(this);
    m_loaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_loaiFilter->addItem(QStringLiteral("FULL"), QStringLiteral("FULL"));
    m_loaiFilter->addItem(QStringLiteral("DIFF"), QStringLiteral("DIFF"));
    m_loaiFilter->addItem(QStringLiteral("LOG"), QStringLiteral("LOG"));
    m_loaiFilter->addItem(QStringLiteral("RESTORE"), QStringLiteral("RESTORE"));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Loại tác vụ:"), this));
    shell.filterLayout->addWidget(m_loaiFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_table = new QTableWidget(this);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Mã lần"), QStringLiteral("Loại"), QStringLiteral("Người thực hiện"),
         QStringLiteral("Bắt đầu"), QStringLiteral("Kết thúc"), QStringLiteral("Kết quả"),
         QStringLiteral("Vị trí tệp"), QStringLiteral("Mã kiểm tra")},
        true, {34, 70, 80, 165, 125, 125, 105, 290, 145}, 7);

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_table, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(ghiBtn, &QPushButton::clicked, this, &SaoLuuPage::onGhiNhan);
    connect(searchBtn, &QPushButton::clicked, this, &SaoLuuPage::onSearch);
    connect(m_loaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SaoLuuPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &SaoLuuPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &SaoLuuPage::refresh);

    refresh();
}

void SaoLuuPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void SaoLuuPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString loai = m_loaiFilter->currentData().toString();

    QList<Domain::LichSuSaoLuu> filtered;
    for (int i = repo.lichSuSaoLuus().size() - 1; i >= 0; --i) {
        const auto &sl = repo.lichSuSaoLuus()[i];
        if (!loai.isEmpty() && sl.loai != loai) continue;
        filtered.push_back(sl);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    m_table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &sl = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        const bool ok = sl.thanhCong.value_or(true);
        setCheckCell(m_table, r, sl.maLan);
        setTextCell(m_table, r, 1, QString::number(sl.maLan), Qt::AlignCenter);
        setTextCell(m_table, r, 2, sl.loai, Qt::AlignCenter);
        setTextCell(m_table, r, 3, sl.maTaiKhoan.has_value() ? repo.tenNguoiDungTaiKhoan(*sl.maTaiKhoan) : QStringLiteral("--"));
        setTextCell(m_table, r, 4, sl.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 5, sl.ketThuc.has_value() ? sl.ketThuc->toString(QStringLiteral("dd/MM/yyyy HH:mm")) : QStringLiteral("--"), Qt::AlignCenter);
        setTextCell(m_table, r, 6, ok ? QStringLiteral("Thành công") : QStringLiteral("Thất bại"),
                    Qt::AlignCenter, ok ? QColor(QStringLiteral("#15803d")) : QColor(QStringLiteral("#b91c1c")));
        setTextCell(m_table, r, 7, sl.viTriTep);
        setTextCell(m_table, r, 8, sl.maKiemTra);
    }
}

void SaoLuuPage::onGhiNhan() {
    SaoLuuDialog dlg(this);
    dlg.exec();
}

} // namespace Ui
