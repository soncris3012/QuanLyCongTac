#include "ui/pages/DanhGiaPages.h"
#include "ui_DanhGiaCaNhanPage.h"
#include "ui_DanhGiaTapThePage.h"

#include "data/MockRepository.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

// ============================================================================
// DanhGiaTapThePage
// ============================================================================

DanhGiaTapThePage::DanhGiaTapThePage(QWidget *parent)
    : QWidget(parent), ui(new Ui::DanhGiaTapThePage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->dvFilter, true, false, false);
    ui->cheDoFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->cheDoFilter->addItem(QStringLiteral("Xác nhận"), QStringLiteral("XACNHAN"));
    ui->cheDoFilter->addItem(QStringLiteral("Chất lượng"), QStringLiteral("CHATLUONG"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã BC"), QStringLiteral("Công việc"), QStringLiteral("Đơn vị báo cáo"),
         QStringLiteral("Lần BC"), QStringLiteral("Chế độ"), QStringLiteral("Kết quả báo cáo"),
         QStringLiteral("Đánh giá mới nhất"), QStringLiteral("Mức chất lượng")},
        true, {34, 70, 225, 155, 65, 95, 125, 140, 120}, 2);

    AppUi::setupDataTable(
        ui->historyTable,
        {QStringLiteral("Lần ĐG"), QStringLiteral("Đơn vị đánh giá"), QStringLiteral("Kết quả"),
         QStringLiteral("Mức đánh giá"), QStringLiteral("Lý do (nếu KHT)"), QStringLiteral("Nhận xét"),
         QStringLiteral("Người đánh giá"), QStringLiteral("Thời điểm")},
        false, {60, 150, 120, 110, 150, 220, 150, 120}, 5);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 4);

    connect(ui->dgBtn, &QPushButton::clicked, this, &DanhGiaTapThePage::onDanhGia);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &DanhGiaTapThePage::onSearch);
    connect(ui->dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DanhGiaTapThePage::onSearch);
    connect(ui->cheDoFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DanhGiaTapThePage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &DanhGiaTapThePage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, &DanhGiaTapThePage::refreshHistory);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &DanhGiaTapThePage::refresh);

    refresh();
}

DanhGiaTapThePage::~DanhGiaTapThePage() { delete ui; }

void DanhGiaTapThePage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void DanhGiaTapThePage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int dvId = ui->dvFilter->currentData().toInt();
    const QString cheDo = ui->cheDoFilter->currentData().toString();

    QList<Domain::BaoCaoTapThe> filtered;
    for (const auto &bc : repo.baoCaoTapThes()) {
        if (dvId > 0 && bc.maDonVi != dvId) continue;
        const auto *cv = repo.findCongViec(bc.maCongViec);
        if (!cheDo.isEmpty() && (!cv || cv->cheDoDanhGia != cheDo)) continue;
        filtered.push_back(bc);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const qint64 prev = AppUi::activeRowId(ui->table);
    ui->table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &bc = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        if (bc.maBaoCao == prev) restoreRow = r;

        const auto *cv = repo.findCongViec(bc.maCongViec);
        const auto *latestDG = repo.danhGiaTapTheMoiNhat(bc.maBaoCao);
        QString dgKetQua = QStringLiteral("Chưa đánh giá");
        QString dgMuc = QStringLiteral("--");
        QColor dgColor(QStringLiteral("#64748b"));
        if (latestDG) {
            dgKetQua = latestDG->hoanThanh ? QStringLiteral("Hoàn thành") : QStringLiteral("Không hoàn thành");
            dgColor = latestDG->hoanThanh ? QColor(QStringLiteral("#15803d")) : QColor(QStringLiteral("#b91c1c"));
            if (latestDG->maMuc.has_value()) {
                if (const auto *muc = repo.findMucDanhGia(*latestDG->maMuc)) dgMuc = muc->tenMuc;
            }
        }

        AppUi::setCheckCell(ui->table, r, bc.maBaoCao);
        AppUi::setTextCell(ui->table, r, 1, QStringLiteral("BC-%1").arg(bc.maBaoCao, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, cv ? QStringLiteral("%1 - %2").arg(cv->soCongViec, cv->tenCongViec) : QString());
        AppUi::setTextCell(ui->table, r, 3, repo.tenDonViDayDu(bc.maDonVi));
        AppUi::setTextCell(ui->table, r, 4, QString::number(bc.lanBaoCao), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 5, cv ? Domain::formatCheDoDanhGia(cv->cheDoDanhGia) : QString(), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 6, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, dgKetQua, Qt::AlignCenter, dgColor);
        AppUi::setTextCell(ui->table, r, 8, dgMuc, Qt::AlignCenter);
    }

    AppUi::adjustTableColumns(ui->table, 2, true, 165);
    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);
    refreshHistory();
}

void DanhGiaTapThePage::refreshHistory() {
    ui->historyTable->setRowCount(0);
    const qint64 bcId = AppUi::activeRowId(ui->table);
    if (bcId <= 0) return;
    const auto &repo = Data::MockRepository::instance();
    for (const auto &dg : repo.danhGiaTapThes()) {
        if (dg.maBaoCao != bcId) continue;
        const int r = ui->historyTable->rowCount();
        ui->historyTable->insertRow(r);
        const auto *muc = dg.maMuc.has_value() ? repo.findMucDanhGia(*dg.maMuc) : nullptr;
        AppUi::setTextCell(ui->historyTable, r, 0, QString::number(dg.lanDanhGia), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 1, repo.tenDonViDayDu(dg.maDonViDanhGia));
        AppUi::setTextCell(ui->historyTable, r, 2, dg.hoanThanh ? QStringLiteral("Hoàn thành") : QStringLiteral("Không hoàn thành"), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 3, muc ? muc->tenMuc : QStringLiteral("--"), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 4, dg.lyDo);
        AppUi::setTextCell(ui->historyTable, r, 5, dg.nhanXet);
        AppUi::setTextCell(ui->historyTable, r, 6, repo.tenNguoiDungTaiKhoan(dg.maNguoiDanhGia));
        AppUi::setTextCell(ui->historyTable, r, 7, dg.danhGiaLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }
    AppUi::adjustTableColumns(ui->historyTable, 5, false, 165);
}

void DanhGiaTapThePage::onDanhGia() {
    const qint64 bcId = AppUi::activeRowId(ui->table);
    if (bcId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn báo cáo"), QStringLiteral("Vui lòng chọn báo cáo tập thể cần đánh giá."));
        return;
    }
    DanhGiaDialog dlg(DanhGiaDialog::TapThe, bcId, this);
    dlg.exec();
}

// ============================================================================
// DanhGiaCaNhanPage
// ============================================================================

DanhGiaCaNhanPage::DanhGiaCaNhanPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::DanhGiaCaNhanPage) {
    ui->setupUi(this);

    ui->cheDoFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->cheDoFilter->addItem(QStringLiteral("Xác nhận"), QStringLiteral("XACNHAN"));
    ui->cheDoFilter->addItem(QStringLiteral("Chất lượng"), QStringLiteral("CHATLUONG"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã BC"), QStringLiteral("Việc nhỏ"), QStringLiteral("Quân nhân"),
         QStringLiteral("Lần BC"), QStringLiteral("Chế độ"), QStringLiteral("Kết quả báo cáo"),
         QStringLiteral("Đánh giá mới nhất"), QStringLiteral("Mức chất lượng")},
        true, {34, 70, 220, 175, 65, 95, 125, 140, 120}, 2);

    AppUi::setupDataTable(
        ui->historyTable,
        {QStringLiteral("Lần ĐG"), QStringLiteral("Đơn vị đánh giá"), QStringLiteral("Kết quả"),
         QStringLiteral("Mức đánh giá"), QStringLiteral("Lý do (nếu KHT)"), QStringLiteral("Nhận xét"),
         QStringLiteral("Người đánh giá"), QStringLiteral("Thời điểm")},
        false, {60, 150, 120, 110, 150, 220, 150, 120}, 5);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 4);

    connect(ui->dgBtn, &QPushButton::clicked, this, &DanhGiaCaNhanPage::onDanhGia);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &DanhGiaCaNhanPage::onSearch);
    connect(ui->cheDoFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DanhGiaCaNhanPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &DanhGiaCaNhanPage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, &DanhGiaCaNhanPage::refreshHistory);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &DanhGiaCaNhanPage::refresh);

    refresh();
}

DanhGiaCaNhanPage::~DanhGiaCaNhanPage() { delete ui; }

void DanhGiaCaNhanPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void DanhGiaCaNhanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString cheDo = ui->cheDoFilter->currentData().toString();

    QList<Domain::BaoCaoCaNhan> filtered;
    for (const auto &bc : repo.baoCaoCaNhans()) {
        const auto *vn = repo.findViecNho(bc.maViecNho);
        const auto *cv = vn ? repo.findCongViec(vn->maCongViec) : nullptr;
        if (!cheDo.isEmpty() && (!cv || cv->cheDoDanhGia != cheDo)) continue;
        filtered.push_back(bc);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const qint64 prev = AppUi::activeRowId(ui->table);
    ui->table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &bc = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        if (bc.maBaoCaoCaNhan == prev) restoreRow = r;

        const auto *vn = repo.findViecNho(bc.maViecNho);
        const auto *cv = vn ? repo.findCongViec(vn->maCongViec) : nullptr;
        const auto *qn = repo.findQuanNhan(bc.maQuanNhan);
        const auto *latestDG = repo.danhGiaCaNhanMoiNhat(bc.maBaoCaoCaNhan);
        QString dgKetQua = QStringLiteral("Chưa đánh giá");
        QString dgMuc = QStringLiteral("--");
        if (latestDG) {
            dgKetQua = latestDG->hoanThanh ? QStringLiteral("Hoàn thành") : QStringLiteral("Không hoàn thành");
            if (latestDG->maMuc.has_value()) {
                if (const auto *muc = repo.findMucDanhGia(*latestDG->maMuc)) dgMuc = muc->tenMuc;
            }
        }

        AppUi::setCheckCell(ui->table, r, bc.maBaoCaoCaNhan);
        AppUi::setTextCell(ui->table, r, 1, QStringLiteral("BCN-%1").arg(bc.maBaoCaoCaNhan, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, vn ? vn->tenViecNho : QString());
        AppUi::setTextCell(ui->table, r, 3, qn ? QStringLiteral("%1 (%2)").arg(qn->hoTen, qn->soHieu) : QString());
        AppUi::setTextCell(ui->table, r, 4, QString::number(bc.lanBaoCao), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 5, cv ? Domain::formatCheDoDanhGia(cv->cheDoDanhGia) : QString(), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 6, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, dgKetQua, Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 8, dgMuc, Qt::AlignCenter);
    }

    AppUi::adjustTableColumns(ui->table, 2, true, 165);
    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);
    refreshHistory();
}

void DanhGiaCaNhanPage::refreshHistory() {
    ui->historyTable->setRowCount(0);
    const qint64 bcId = AppUi::activeRowId(ui->table);
    if (bcId <= 0) return;
    const auto &repo = Data::MockRepository::instance();
    for (const auto &dg : repo.danhGiaCaNhans()) {
        if (dg.maBaoCaoCaNhan != bcId) continue;
        const int r = ui->historyTable->rowCount();
        ui->historyTable->insertRow(r);
        const auto *muc = dg.maMuc.has_value() ? repo.findMucDanhGia(*dg.maMuc) : nullptr;
        AppUi::setTextCell(ui->historyTable, r, 0, QString::number(dg.lanDanhGia), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 1, repo.tenDonViDayDu(dg.maDonViDanhGia));
        AppUi::setTextCell(ui->historyTable, r, 2, dg.hoanThanh ? QStringLiteral("Hoàn thành") : QStringLiteral("Không hoàn thành"), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 3, muc ? muc->tenMuc : QStringLiteral("--"), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 4, dg.lyDo);
        AppUi::setTextCell(ui->historyTable, r, 5, dg.nhanXet);
        AppUi::setTextCell(ui->historyTable, r, 6, repo.tenNguoiDungTaiKhoan(dg.maNguoiDanhGia));
        AppUi::setTextCell(ui->historyTable, r, 7, dg.danhGiaLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }
    AppUi::adjustTableColumns(ui->historyTable, 5, false, 165);
}

void DanhGiaCaNhanPage::onDanhGia() {
    const qint64 bcId = AppUi::activeRowId(ui->table);
    if (bcId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn báo cáo"), QStringLiteral("Vui lòng chọn báo cáo cá nhân cần đánh giá."));
        return;
    }
    DanhGiaDialog dlg(DanhGiaDialog::CaNhan, bcId, this);
    dlg.exec();
}
