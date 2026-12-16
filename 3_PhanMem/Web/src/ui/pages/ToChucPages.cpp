#include "ui/pages/ToChucPages.h"
#include "ui_DanhMucPage.h"
#include "ui_DonViPage.h"
#include "ui_QuanNhanPage.h"

#include "data/MockRepository.h"
#include "ui/dialogs/HeThongDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QHeaderView>
#include <QInputDialog>
#include <QMap>

// ============================================================================
// DonViPage
// ============================================================================

DonViPage::DonViPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::DonViPage) {
    ui->setupUi(this);

    ui->capFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->capFilter->addItem(QStringLiteral("Tiểu đoàn"), QStringLiteral("TIEUDOAN"));
    ui->capFilter->addItem(QStringLiteral("Đại đội"), QStringLiteral("DAIDOI"));
    ui->capFilter->addItem(QStringLiteral("Lớp chuyên ngành"), QStringLiteral("LOPCN"));

    ui->OrgTree->setColumnCount(5);
    ui->OrgTree->setHeaderLabels({QStringLiteral("Đơn vị (Cây tổ chức)"), QStringLiteral("Ký hiệu"),
                                  QStringLiteral("Cấp đơn vị"), QStringLiteral("Quân số hiện tại"),
                                  QStringLiteral("Trạng thái")});
    ui->OrgTree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->OrgTree->setColumnWidth(1, 145);
    ui->OrgTree->setColumnWidth(2, 150);
    ui->OrgTree->setColumnWidth(3, 125);
    ui->OrgTree->setColumnWidth(4, 130);

    connect(ui->themBtn, &QPushButton::clicked, this, &DonViPage::onThem);
    connect(ui->suaBtn, &QPushButton::clicked, this, &DonViPage::onSua);
    connect(ui->toggleBtn, &QPushButton::clicked, this, &DonViPage::onDaoTrangThai);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &DonViPage::refresh);
    connect(ui->searchFilter, &QLineEdit::returnPressed, this, &DonViPage::refresh);
    connect(ui->capFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DonViPage::refresh);
    connect(ui->OrgTree, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem *, int) { onSua(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &DonViPage::refresh);

    refresh();
}

DonViPage::~DonViPage() { delete ui; }

void DonViPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = ui->searchFilter->text().trimmed();
    const QString cap = ui->capFilter->currentData().toString();

    ui->OrgTree->clear();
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
            ui->OrgTree->addTopLevelItem(item);
        }
        nodeMap.insert(dv.maDonVi, item);
    }

    ui->OrgTree->expandAll();
    ui->pagination->setTotalRecords(totalMatched);
}

void DonViPage::onThem() {
    DonViDialog dlg(std::nullopt, this);
    dlg.exec();
}

void DonViPage::onSua() {
    auto *item = ui->OrgTree->currentItem();
    if (!item) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn đơn vị"), QStringLiteral("Vui lòng chọn đơn vị cần sửa."));
        return;
    }
    const int dvId = item->data(0, Qt::UserRole).toInt();
    if (const auto *dv = Data::MockRepository::instance().findDonVi(dvId)) {
        DonViDialog dlg(*dv, this);
        dlg.exec();
    }
}

void DonViPage::onDaoTrangThai() {
    auto *item = ui->OrgTree->currentItem();
    if (!item) return;
    const int dvId = item->data(0, Qt::UserRole).toInt();
    const auto res = Data::MockRepository::instance().daoTrangThaiDonVi(dvId);
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Lỗi"), res.message);
}

// ============================================================================
// QuanNhanPage
// ============================================================================

QuanNhanPage::QuanNhanPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::QuanNhanPage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->dvFilter, true, false, false);
    const auto &repo = Data::MockRepository::instance();
    ui->cbFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &c : repo.capBacs()) ui->cbFilter->addItem(c.tenCapBac, c.maCapBac);

    ui->cvFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &c : repo.chucVus()) ui->cvFilter->addItem(c.tenChucVu, c.maChucVu);

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"), QStringLiteral("Cấp bậc"),
         QStringLiteral("Chức vụ"), QStringLiteral("Đơn vị hiện tại"), QStringLiteral("Trạng thái")},
        true, {34, 90, 230, 125, 145, 220, 130}, 5);

    AppUi::setupDataTable(
        ui->qtTable,
        {QStringLiteral("Đơn vị công tác"), QStringLiteral("Ký hiệu"), QStringLiteral("Từ thời điểm"),
         QStringLiteral("Đến thời điểm"), QStringLiteral("Trạng thái")},
        false, {260, 140, 140, 140, 140}, 0);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 3);

    connect(ui->themBtn, &QPushButton::clicked, this, &QuanNhanPage::onThem);
    connect(ui->dcBtn, &QPushButton::clicked, this, &QuanNhanPage::onDieuChuyen);
    connect(ui->csvBtn, &QPushButton::clicked, this, [this]() {
        AppUi::exportTableToCsv(this, ui->table, QStringLiteral("DanhSachQuanNhan.csv"), true);
    });
    connect(ui->SearchBtn, &QPushButton::clicked, this, &QuanNhanPage::onSearch);
    connect(ui->keyFilter, &QLineEdit::returnPressed, this, &QuanNhanPage::onSearch);
    connect(ui->dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QuanNhanPage::onSearch);
    connect(ui->cbFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QuanNhanPage::onSearch);
    connect(ui->cvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QuanNhanPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &QuanNhanPage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, &QuanNhanPage::refreshQuaTrinh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &QuanNhanPage::refresh);

    refresh();
}

QuanNhanPage::~QuanNhanPage() { delete ui; }

void QuanNhanPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void QuanNhanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = ui->keyFilter->text().trimmed();
    const int dvFilter = ui->dvFilter->currentData().toInt();
    const QList<int> dvScope = dvFilter > 0 ? repo.layConChauDonVi(dvFilter, true) : QList<int>{};
    const int cbFilter = ui->cbFilter->currentData().toInt();
    const int cvFilter = ui->cvFilter->currentData().toInt();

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

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const int prev = static_cast<int>(AppUi::activeRowId(ui->table));
    ui->table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &qn = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        if (qn.maQuanNhan == prev) restoreRow = r;

        const auto *cb = repo.findCapBac(qn.maCapBac);
        const auto *cv = repo.findChucVu(qn.maChucVu);
        const int dvId = repo.donViHienTaiCuaQuanNhan(qn.maQuanNhan);

        AppUi::setCheckCell(ui->table, r, qn.maQuanNhan);
        AppUi::setTextCell(ui->table, r, 1, qn.soHieu, Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, qn.hoTen);
        AppUi::setTextCell(ui->table, r, 3, cb ? cb->tenCapBac : QString());
        AppUi::setTextCell(ui->table, r, 4, cv ? cv->tenChucVu : QString());
        AppUi::setTextCell(ui->table, r, 5, repo.tenDonViDayDu(dvId));
        AppUi::setTextCell(ui->table, r, 6, qn.hoatDong ? QStringLiteral("Đang công tác") : QStringLiteral("Ngừng hoạt động"),
                           Qt::AlignCenter, qn.hoatDong ? QColor(QStringLiteral("#15803d")) : QColor(QStringLiteral("#b91c1c")));
    }

    AppUi::adjustTableColumns(ui->table, 5, true, 185);
    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);
    refreshQuaTrinh();
}

void QuanNhanPage::refreshQuaTrinh() {
    ui->qtTable->setRowCount(0);
    const int qnId = static_cast<int>(AppUi::activeRowId(ui->table));
    if (qnId <= 0) return;

    const auto &repo = Data::MockRepository::instance();
    for (const auto &qt : repo.quaTrinhDonVis()) {
        if (qt.maQuanNhan != qnId) continue;
        const int r = ui->qtTable->rowCount();
        ui->qtTable->insertRow(r);
        const auto *dv = repo.findDonVi(qt.maDonVi);
        AppUi::setTextCell(ui->qtTable, r, 0, repo.tenDonViDayDu(qt.maDonVi));
        AppUi::setTextCell(ui->qtTable, r, 1, dv ? dv->kyHieu : QString(), Qt::AlignCenter);
        AppUi::setTextCell(ui->qtTable, r, 2, qt.tuLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->qtTable, r, 3, qt.denLuc.has_value() ? qt.denLuc->toString(QStringLiteral("dd/MM/yyyy HH:mm")) : QStringLiteral("--"), Qt::AlignCenter);
        AppUi::setTextCell(ui->qtTable, r, 4, qt.denLuc.has_value() ? QStringLiteral("Đã chuyển") : QStringLiteral("Hiện tại"), Qt::AlignCenter);
    }
    AppUi::adjustTableColumns(ui->qtTable, 0, false, 165);
}

void QuanNhanPage::onThem() {
    QuanNhanDialog dlg(this);
    dlg.exec();
}

void QuanNhanPage::onDieuChuyen() {
    const int qnId = static_cast<int>(AppUi::activeRowId(ui->table));
    if (qnId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn quân nhân"), QStringLiteral("Vui lòng chọn quân nhân cần điều chuyển đơn vị."));
        return;
    }
    DieuChuyenDialog dlg(qnId, this);
    dlg.exec();
}

// ============================================================================
// DanhMucPage
// ============================================================================

DanhMucPage::DanhMucPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::DanhMucPage) {
    ui->setupUi(this);

    AppUi::setupDataTable(ui->capBacTable, {QString(), QStringLiteral("Mã"), QStringLiteral("Tên cấp bậc")}, true, {34, 80, 400}, 2);
    AppUi::setupDataTable(ui->chucVuTable, {QString(), QStringLiteral("Mã"), QStringLiteral("Tên chức vụ")}, true, {34, 80, 400}, 2);
    AppUi::setupDataTable(ui->mucDgTable, {QString(), QStringLiteral("Mã"), QStringLiteral("Tên mức đánh giá")}, true, {34, 80, 400}, 2);
    AppUi::setupDataTable(ui->chucNangTable, {QString(), QStringLiteral("Mã chức năng"), QStringLiteral("Tên chức năng")}, true, {34, 180, 400}, 2);

    connect(ui->themBtn, &QPushButton::clicked, this, &DanhMucPage::onThemDanhMuc);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &DanhMucPage::refresh);
    connect(ui->searchFilter, &QLineEdit::returnPressed, this, &DanhMucPage::refresh);
    connect(ui->tabs, &QTabWidget::currentChanged, this, &DanhMucPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &DanhMucPage::refresh);

    refresh();
}

DanhMucPage::~DanhMucPage() { delete ui; }

void DanhMucPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = ui->searchFilter->text().trimmed();

    ui->capBacTable->setRowCount(0);
    for (const auto &c : repo.capBacs()) {
        if (!key.isEmpty() && !c.tenCapBac.contains(key, Qt::CaseInsensitive)) continue;
        const int r = ui->capBacTable->rowCount();
        ui->capBacTable->insertRow(r);
        AppUi::setCheckCell(ui->capBacTable, r, c.maCapBac);
        AppUi::setTextCell(ui->capBacTable, r, 1, QString::number(c.maCapBac), Qt::AlignCenter);
        AppUi::setTextCell(ui->capBacTable, r, 2, c.tenCapBac);
    }

    ui->chucVuTable->setRowCount(0);
    for (const auto &c : repo.chucVus()) {
        if (!key.isEmpty() && !c.tenChucVu.contains(key, Qt::CaseInsensitive)) continue;
        const int r = ui->chucVuTable->rowCount();
        ui->chucVuTable->insertRow(r);
        AppUi::setCheckCell(ui->chucVuTable, r, c.maChucVu);
        AppUi::setTextCell(ui->chucVuTable, r, 1, QString::number(c.maChucVu), Qt::AlignCenter);
        AppUi::setTextCell(ui->chucVuTable, r, 2, c.tenChucVu);
    }

    ui->mucDgTable->setRowCount(0);
    for (const auto &m : repo.mucDanhGias()) {
        if (!key.isEmpty() && !m.tenMuc.contains(key, Qt::CaseInsensitive)) continue;
        const int r = ui->mucDgTable->rowCount();
        ui->mucDgTable->insertRow(r);
        AppUi::setCheckCell(ui->mucDgTable, r, m.maMuc);
        AppUi::setTextCell(ui->mucDgTable, r, 1, QString::number(m.maMuc), Qt::AlignCenter);
        AppUi::setTextCell(ui->mucDgTable, r, 2, m.tenMuc);
    }

    ui->chucNangTable->setRowCount(0);
    for (const auto &cn : repo.chucNangs()) {
        if (!key.isEmpty() && !cn.tenChucNang.contains(key, Qt::CaseInsensitive) && !cn.maChucNang.contains(key, Qt::CaseInsensitive)) continue;
        const int r = ui->chucNangTable->rowCount();
        ui->chucNangTable->insertRow(r);
        AppUi::setCheckCell(ui->chucNangTable, r, r + 1, cn.maChucNang);
        AppUi::setTextCell(ui->chucNangTable, r, 1, cn.maChucNang);
        AppUi::setTextCell(ui->chucNangTable, r, 2, cn.tenChucNang);
    }

    const int idx = ui->tabs->currentIndex();
    int total = 0;
    if (idx == 0) total = ui->capBacTable->rowCount();
    else if (idx == 1) total = ui->chucVuTable->rowCount();
    else if (idx == 2) total = ui->mucDgTable->rowCount();
    else total = ui->chucNangTable->rowCount();
    ui->pagination->setTotalRecords(total);
}

void DanhMucPage::onThemDanhMuc() {
    const int idx = ui->tabs->currentIndex();
    if (idx == 3) {
        AppUi::showOpError(this, QStringLiteral("Danh mục cố định"), QStringLiteral("Danh mục chức năng gắn với quy trình hệ thống, không thêm mới."));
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

    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể thêm"), res.message);
}
