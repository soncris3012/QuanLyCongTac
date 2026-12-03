#include "ui/pages/ToChucPages.h"

#include "data/MockRepository.h"
#include "ui/dialogs/HeThongDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QMap>
#include <QSplitter>
#include <QVBoxLayout>

namespace Ui {

// ============================================================================
// DonViPage
// ============================================================================

DonViPage::DonViPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("ĐƠN VỊ TỔ CHỨC"));

    auto *themBtn = makeActionButton(QStringLiteral("Thêm đơn vị"), this);
    auto *suaBtn = makeActionButton(QStringLiteral("Sửa đơn vị"), this);
    auto *toggleBtn = makeActionButton(QStringLiteral("Bật/Ngừng"), this);
    shell.actionLayout->addWidget(themBtn);
    shell.actionLayout->addWidget(suaBtn);
    shell.actionLayout->addWidget(toggleBtn);

    m_searchFilter = new QLineEdit(this);
    m_searchFilter->setPlaceholderText(QStringLiteral("Tìm ký hiệu hoặc tên đơn vị..."));
    m_searchFilter->setMinimumWidth(210);
    m_capFilter = new QComboBox(this);
    m_capFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_capFilter->addItem(QStringLiteral("Tiểu đoàn"), QStringLiteral("TIEUDOAN"));
    m_capFilter->addItem(QStringLiteral("Đại đội"), QStringLiteral("DAIDOI"));
    m_capFilter->addItem(QStringLiteral("Lớp chuyên ngành"), QStringLiteral("LOPCN"));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Từ khóa:"), this));
    shell.filterLayout->addWidget(m_searchFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Cấp đơn vị:"), this));
    shell.filterLayout->addWidget(m_capFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_tree = new QTreeWidget(this);
    m_tree->setObjectName(QStringLiteral("OrgTree"));
    m_tree->setAlternatingRowColors(true);
    m_tree->setColumnCount(5);
    m_tree->setHeaderLabels({QStringLiteral("Đơn vị (Cây tổ chức)"), QStringLiteral("Ký hiệu"),
                             QStringLiteral("Cấp đơn vị"), QStringLiteral("Quân số hiện tại"),
                             QStringLiteral("Trạng thái")});
    m_tree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_tree->setColumnWidth(1, 145);
    m_tree->setColumnWidth(2, 150);
    m_tree->setColumnWidth(3, 125);
    m_tree->setColumnWidth(4, 130);

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_tree, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(themBtn, &QPushButton::clicked, this, &DonViPage::onThem);
    connect(suaBtn, &QPushButton::clicked, this, &DonViPage::onSua);
    connect(toggleBtn, &QPushButton::clicked, this, &DonViPage::onDaoTrangThai);
    connect(searchBtn, &QPushButton::clicked, this, &DonViPage::refresh);
    connect(m_searchFilter, &QLineEdit::returnPressed, this, &DonViPage::refresh);
    connect(m_capFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DonViPage::refresh);
    connect(m_tree, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem *, int) { onSua(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &DonViPage::refresh);

    refresh();
}

void DonViPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = m_searchFilter->text().trimmed();
    const QString cap = m_capFilter->currentData().toString();

    m_tree->clear();
    const bool flatFilter = !key.isEmpty() || !cap.isEmpty();

    QMap<int, QTreeWidgetItem *> nodeMap;
    int totalMatched = 0;

    for (const auto &dv : repo.donVis()) {
        if (flatFilter) {
            if (!cap.isEmpty() && dv.capDonVi != cap) continue;
            if (!key.isEmpty() && !dv.tenDonVi.contains(key, Qt::CaseInsensitive) &&
                !dv.kyHieu.contains(key, Qt::CaseInsensitive)) {
                continue;
            }
        }
        ++totalMatched;
        auto *item = new QTreeWidgetItem();
        item->setData(0, Qt::UserRole, dv.maDonVi);
        item->setText(0, dv.tenDonVi);
        item->setText(1, dv.kyHieu);
        item->setText(2, Domain::formatCapDonVi(dv.capDonVi));
        item->setText(3, QString::number(repo.demQuanSoDonVi(dv.maDonVi, true)));
        item->setTextAlignment(3, Qt::AlignCenter);
        item->setText(4, dv.hoatDong ? QStringLiteral("Đang hoạt động") : QStringLiteral("Ngừng hoạt động"));
        item->setTextAlignment(4, Qt::AlignCenter);
        item->setForeground(4, QBrush(dv.hoatDong ? QColor(QStringLiteral("#15803d")) : QColor(QStringLiteral("#b91c1c"))));

        if (!flatFilter && dv.maDonViCha.has_value() && nodeMap.contains(*dv.maDonViCha)) {
            nodeMap[*dv.maDonViCha]->addChild(item);
        } else {
            m_tree->addTopLevelItem(item);
        }
        nodeMap.insert(dv.maDonVi, item);
    }

    m_tree->expandAll();
    m_pagination->setTotalRecords(totalMatched);
}

void DonViPage::onThem() {
    DonViDialog dlg(std::nullopt, this);
    dlg.exec();
}

void DonViPage::onSua() {
    auto *item = m_tree->currentItem();
    if (!item) {
        showOpError(this, QStringLiteral("Chưa chọn đơn vị"), QStringLiteral("Vui lòng chọn đơn vị cần sửa."));
        return;
    }
    const int dvId = item->data(0, Qt::UserRole).toInt();
    if (const auto *dv = Data::MockRepository::instance().findDonVi(dvId)) {
        DonViDialog dlg(*dv, this);
        dlg.exec();
    }
}

void DonViPage::onDaoTrangThai() {
    auto *item = m_tree->currentItem();
    if (!item) return;
    const int dvId = item->data(0, Qt::UserRole).toInt();
    const auto res = Data::MockRepository::instance().daoTrangThaiDonVi(dvId);
    if (!res.ok) showOpError(this, QStringLiteral("Lỗi"), res.message);
}

// ============================================================================
// QuanNhanPage
// ============================================================================

QuanNhanPage::QuanNhanPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("QUÂN NHÂN & QUÁ TRÌNH CÔNG TÁC"));

    auto *themBtn = makeActionButton(QStringLiteral("Thêm quân nhân"), this);
    auto *dcBtn = makeActionButton(QStringLiteral("Điều chuyển đơn vị"), this);
    auto *csvBtn = makeActionButton(QStringLiteral("Xuất CSV"), this);
    shell.actionLayout->addWidget(themBtn);
    shell.actionLayout->addWidget(dcBtn);
    shell.actionLayout->addWidget(csvBtn);

    m_keyFilter = new QLineEdit(this);
    m_keyFilter->setPlaceholderText(QStringLiteral("Tìm số hiệu hoặc họ tên..."));
    m_keyFilter->setMinimumWidth(165);

    m_dvFilter = new QComboBox(this);
    populateDonViCombo(m_dvFilter, true, false, false);
    m_dvFilter->setMinimumWidth(175);

    const auto &repo = Data::MockRepository::instance();
    m_cbFilter = new QComboBox(this);
    m_cbFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &c : repo.capBacs()) m_cbFilter->addItem(c.tenCapBac, c.maCapBac);

    m_cvFilter = new QComboBox(this);
    m_cvFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &c : repo.chucVus()) m_cvFilter->addItem(c.tenChucVu, c.maChucVu);

    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Tìm kiếm:"), this));
    shell.filterLayout->addWidget(m_keyFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị:"), this));
    shell.filterLayout->addWidget(m_dvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Cấp bậc:"), this));
    shell.filterLayout->addWidget(m_cbFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Chức vụ:"), this));
    shell.filterLayout->addWidget(m_cvFilter);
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
        {QString(), QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"), QStringLiteral("Cấp bậc"),
         QStringLiteral("Chức vụ"), QStringLiteral("Đơn vị hiện tại"), QStringLiteral("Trạng thái")},
        true, {34, 90, 230, 125, 145, 220, 130}, 5);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    auto *tabs = new QTabWidget(splitter);
    m_qtTable = new QTableWidget(tabs);
    setupDataTable(
        m_qtTable,
        {QStringLiteral("Đơn vị công tác"), QStringLiteral("Ký hiệu"), QStringLiteral("Từ thời điểm"),
         QStringLiteral("Đến thời điểm"), QStringLiteral("Trạng thái")},
        false, {260, 140, 140, 140, 140}, 0);
    tabs->addTab(m_qtTable, QStringLiteral("Quá trình công tác theo đơn vị"));

    splitter->addWidget(topPane);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 1);
    shell.bodyLayout->addWidget(splitter, 1);

    connect(themBtn, &QPushButton::clicked, this, &QuanNhanPage::onThem);
    connect(dcBtn, &QPushButton::clicked, this, &QuanNhanPage::onDieuChuyen);
    connect(csvBtn, &QPushButton::clicked, this, [this]() {
        exportTableToCsv(this, m_table, QStringLiteral("DanhSachQuanNhan.csv"), true);
    });
    connect(searchBtn, &QPushButton::clicked, this, &QuanNhanPage::onSearch);
    connect(m_keyFilter, &QLineEdit::returnPressed, this, &QuanNhanPage::onSearch);
    connect(m_dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QuanNhanPage::onSearch);
    connect(m_cbFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QuanNhanPage::onSearch);
    connect(m_cvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QuanNhanPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &QuanNhanPage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &QuanNhanPage::refreshQuaTrinh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &QuanNhanPage::refresh);

    refresh();
}

void QuanNhanPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void QuanNhanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = m_keyFilter->text().trimmed();
    const int dvFilter = m_dvFilter->currentData().toInt();
    const QList<int> dvScope = dvFilter > 0 ? repo.layConChauDonVi(dvFilter, true) : QList<int>{};
    const int cbFilter = m_cbFilter->currentData().toInt();
    const int cvFilter = m_cvFilter->currentData().toInt();

    QList<Domain::QuanNhan> filtered;
    for (const auto &qn : repo.quanNhans()) {
        if (!key.isEmpty() && !qn.hoTen.contains(key, Qt::CaseInsensitive) &&
            !qn.soHieu.contains(key, Qt::CaseInsensitive)) {
            continue;
        }
        const int curDv = repo.donViHienTaiCuaQuanNhan(qn.maQuanNhan);
        if (!dvScope.isEmpty() && !dvScope.contains(curDv)) continue;
        if (cbFilter > 0 && qn.maCapBac != cbFilter) continue;
        if (cvFilter > 0 && qn.maChucVu != cvFilter) continue;
        filtered.push_back(qn);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const int prev = static_cast<int>(activeRowId(m_table));
    m_table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &qn = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        if (qn.maQuanNhan == prev) restoreRow = r;

        const auto *cb = repo.findCapBac(qn.maCapBac);
        const auto *cv = repo.findChucVu(qn.maChucVu);
        const int dvId = repo.donViHienTaiCuaQuanNhan(qn.maQuanNhan);

        setCheckCell(m_table, r, qn.maQuanNhan);
        setTextCell(m_table, r, 1, qn.soHieu, Qt::AlignCenter);
        setTextCell(m_table, r, 2, qn.hoTen);
        setTextCell(m_table, r, 3, cb ? cb->tenCapBac : QString());
        setTextCell(m_table, r, 4, cv ? cv->tenChucVu : QString());
        setTextCell(m_table, r, 5, repo.tenDonViDayDu(dvId));
        setTextCell(m_table, r, 6, qn.hoatDong ? QStringLiteral("Đang công tác") : QStringLiteral("Ngừng hoạt động"),
                    Qt::AlignCenter, qn.hoatDong ? QColor(QStringLiteral("#15803d")) : QColor(QStringLiteral("#b91c1c")));
    }

    adjustTableColumns(m_table, 5, true, 185);
    if (restoreRow >= 0) m_table->selectRow(restoreRow);
    else if (m_table->rowCount() > 0) m_table->selectRow(0);
    refreshQuaTrinh();
}

void QuanNhanPage::refreshQuaTrinh() {
    m_qtTable->setRowCount(0);
    const int qnId = static_cast<int>(activeRowId(m_table));
    if (qnId <= 0) return;

    const auto &repo = Data::MockRepository::instance();
    for (const auto &qt : repo.quaTrinhDonVis()) {
        if (qt.maQuanNhan != qnId) continue;
        const int r = m_qtTable->rowCount();
        m_qtTable->insertRow(r);
        const auto *dv = repo.findDonVi(qt.maDonVi);
        setTextCell(m_qtTable, r, 0, repo.tenDonViDayDu(qt.maDonVi));
        setTextCell(m_qtTable, r, 1, dv ? dv->kyHieu : QString(), Qt::AlignCenter);
        setTextCell(m_qtTable, r, 2, qt.tuLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_qtTable, r, 3, qt.denLuc.has_value() ? qt.denLuc->toString(QStringLiteral("dd/MM/yyyy HH:mm")) : QStringLiteral("--"), Qt::AlignCenter);
        setTextCell(m_qtTable, r, 4, qt.denLuc.has_value() ? QStringLiteral("Đã chuyển") : QStringLiteral("Hiện tại"), Qt::AlignCenter);
    }
    adjustTableColumns(m_qtTable, 0, false, 165);
}

void QuanNhanPage::onThem() {
    QuanNhanDialog dlg(this);
    dlg.exec();
}

void QuanNhanPage::onDieuChuyen() {
    const int qnId = static_cast<int>(activeRowId(m_table));
    if (qnId <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn quân nhân"), QStringLiteral("Vui lòng chọn quân nhân cần điều chuyển đơn vị."));
        return;
    }
    DieuChuyenDialog dlg(qnId, this);
    dlg.exec();
}

// ============================================================================
// DanhMucPage
// ============================================================================

DanhMucPage::DanhMucPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("DANH MỤC HỆ THỐNG"));

    auto *themBtn = makeActionButton(QStringLiteral("Thêm mục mới"), this);
    shell.actionLayout->addWidget(themBtn);

    m_searchFilter = new QLineEdit(this);
    m_searchFilter->setPlaceholderText(QStringLiteral("Tìm tên danh mục..."));
    m_searchFilter->setMinimumWidth(220);
    auto *searchBtn = makeSearchButton(this);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Tên danh mục:"), this));
    shell.filterLayout->addWidget(m_searchFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_tabs = new QTabWidget(this);
    m_capBacTable = new QTableWidget(m_tabs);
    setupDataTable(m_capBacTable, {QString(), QStringLiteral("Mã"), QStringLiteral("Tên cấp bậc")}, true, {34, 80, 400}, 2);

    m_chucVuTable = new QTableWidget(m_tabs);
    setupDataTable(m_chucVuTable, {QString(), QStringLiteral("Mã"), QStringLiteral("Tên chức vụ")}, true, {34, 80, 400}, 2);

    m_mucDgTable = new QTableWidget(m_tabs);
    setupDataTable(m_mucDgTable, {QString(), QStringLiteral("Mã"), QStringLiteral("Tên mức đánh giá")}, true, {34, 80, 400}, 2);

    m_chucNangTable = new QTableWidget(m_tabs);
    setupDataTable(m_chucNangTable, {QString(), QStringLiteral("Mã chức năng"), QStringLiteral("Tên chức năng")}, true, {34, 180, 400}, 2);

    m_tabs->addTab(m_capBacTable, QStringLiteral("Cấp bậc"));
    m_tabs->addTab(m_chucVuTable, QStringLiteral("Chức vụ"));
    m_tabs->addTab(m_mucDgTable, QStringLiteral("Mức đánh giá"));
    m_tabs->addTab(m_chucNangTable, QStringLiteral("Chức năng hệ thống"));

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_tabs, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(themBtn, &QPushButton::clicked, this, &DanhMucPage::onThemDanhMuc);
    connect(searchBtn, &QPushButton::clicked, this, &DanhMucPage::refresh);
    connect(m_searchFilter, &QLineEdit::returnPressed, this, &DanhMucPage::refresh);
    connect(m_tabs, &QTabWidget::currentChanged, this, &DanhMucPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &DanhMucPage::refresh);

    refresh();
}

void DanhMucPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = m_searchFilter->text().trimmed();

    m_capBacTable->setRowCount(0);
    for (const auto &c : repo.capBacs()) {
        if (!key.isEmpty() && !c.tenCapBac.contains(key, Qt::CaseInsensitive)) continue;
        const int r = m_capBacTable->rowCount();
        m_capBacTable->insertRow(r);
        setCheckCell(m_capBacTable, r, c.maCapBac);
        setTextCell(m_capBacTable, r, 1, QString::number(c.maCapBac), Qt::AlignCenter);
        setTextCell(m_capBacTable, r, 2, c.tenCapBac);
    }

    m_chucVuTable->setRowCount(0);
    for (const auto &c : repo.chucVus()) {
        if (!key.isEmpty() && !c.tenChucVu.contains(key, Qt::CaseInsensitive)) continue;
        const int r = m_chucVuTable->rowCount();
        m_chucVuTable->insertRow(r);
        setCheckCell(m_chucVuTable, r, c.maChucVu);
        setTextCell(m_chucVuTable, r, 1, QString::number(c.maChucVu), Qt::AlignCenter);
        setTextCell(m_chucVuTable, r, 2, c.tenChucVu);
    }

    m_mucDgTable->setRowCount(0);
    for (const auto &m : repo.mucDanhGias()) {
        if (!key.isEmpty() && !m.tenMuc.contains(key, Qt::CaseInsensitive)) continue;
        const int r = m_mucDgTable->rowCount();
        m_mucDgTable->insertRow(r);
        setCheckCell(m_mucDgTable, r, m.maMuc);
        setTextCell(m_mucDgTable, r, 1, QString::number(m.maMuc), Qt::AlignCenter);
        setTextCell(m_mucDgTable, r, 2, m.tenMuc);
    }

    m_chucNangTable->setRowCount(0);
    for (const auto &cn : repo.chucNangs()) {
        if (!key.isEmpty() && !cn.tenChucNang.contains(key, Qt::CaseInsensitive) && !cn.maChucNang.contains(key, Qt::CaseInsensitive)) continue;
        const int r = m_chucNangTable->rowCount();
        m_chucNangTable->insertRow(r);
        setCheckCell(m_chucNangTable, r, r + 1, cn.maChucNang);
        setTextCell(m_chucNangTable, r, 1, cn.maChucNang);
        setTextCell(m_chucNangTable, r, 2, cn.tenChucNang);
    }

    const int idx = m_tabs->currentIndex();
    int total = 0;
    if (idx == 0) total = m_capBacTable->rowCount();
    else if (idx == 1) total = m_chucVuTable->rowCount();
    else if (idx == 2) total = m_mucDgTable->rowCount();
    else total = m_chucNangTable->rowCount();
    m_pagination->setTotalRecords(total);
}

void DanhMucPage::onThemDanhMuc() {
    const int idx = m_tabs->currentIndex();
    if (idx == 3) {
        showOpError(this, QStringLiteral("Danh mục cố định"), QStringLiteral("Danh mục chức năng gắn với quy trình hệ thống, không thêm mới."));
        return;
    }
    QString title = QStringLiteral("Thêm cấp bậc");
    if (idx == 1) title = QStringLiteral("Thêm chức vụ");
    else if (idx == 2) title = QStringLiteral("Thêm mức đánh giá");

    bool ok = false;
    const QString val = QInputDialog::getText(this, title, QStringLiteral("Nhập tên mục mới:"), QLineEdit::Normal, QString(), &ok);
    if (!ok) return;

    auto &repo = Data::MockRepository::instance();
    Domain::OpResult res;
    if (idx == 0) res = repo.themCapBac(val);
    else if (idx == 1) res = repo.themChucVu(val);
    else res = repo.themMucDanhGia(val);

    if (!res.ok) showOpError(this, QStringLiteral("Không thể thêm"), res.message);
}

} // namespace Ui
