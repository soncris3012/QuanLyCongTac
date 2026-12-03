#include "ui/pages/DanhGiaPages.h"

#include "data/MockRepository.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QLabel>
#include <QSplitter>
#include <QTabWidget>
#include <QVBoxLayout>

namespace Ui {

// ============================================================================
// DanhGiaTapThePage
// ============================================================================

DanhGiaTapThePage::DanhGiaTapThePage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("ĐÁNH GIÁ TẬP THỂ"));

    auto *dgBtn = makeActionButton(QStringLiteral("Đánh giá kết quả (lần mới)"), this);
    shell.actionLayout->addWidget(dgBtn);

    m_dvFilter = new QComboBox(this);
    populateDonViCombo(m_dvFilter, true, false, false);
    m_cheDoFilter = new QComboBox(this);
    m_cheDoFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_cheDoFilter->addItem(QStringLiteral("Xác nhận"), QStringLiteral("XACNHAN"));
    m_cheDoFilter->addItem(QStringLiteral("Chất lượng"), QStringLiteral("CHATLUONG"));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị báo cáo:"), this));
    shell.filterLayout->addWidget(m_dvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Chế độ đánh giá:"), this));
    shell.filterLayout->addWidget(m_cheDoFilter);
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
        {QString(), QStringLiteral("Mã BC"), QStringLiteral("Công việc"), QStringLiteral("Đơn vị báo cáo"),
         QStringLiteral("Lần BC"), QStringLiteral("Chế độ"), QStringLiteral("Kết quả báo cáo"),
         QStringLiteral("Đánh giá mới nhất"), QStringLiteral("Mức chất lượng")},
        true, {34, 70, 225, 155, 65, 95, 125, 140, 120}, 2);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    auto *tabs = new QTabWidget(splitter);
    m_historyTable = new QTableWidget(tabs);
    setupDataTable(
        m_historyTable,
        {QStringLiteral("Lần ĐG"), QStringLiteral("Đơn vị đánh giá"), QStringLiteral("Kết quả"),
         QStringLiteral("Mức đánh giá"), QStringLiteral("Lý do (nếu KHT)"), QStringLiteral("Nhận xét"),
         QStringLiteral("Người đánh giá"), QStringLiteral("Thời điểm")},
        false, {60, 150, 120, 110, 150, 220, 150, 120}, 5);
    tabs->addTab(m_historyTable, QStringLiteral("Lịch sử các lần đánh giá tập thể"));

    splitter->addWidget(topPane);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    shell.bodyLayout->addWidget(splitter, 1);

    connect(dgBtn, &QPushButton::clicked, this, &DanhGiaTapThePage::onDanhGia);
    connect(searchBtn, &QPushButton::clicked, this, &DanhGiaTapThePage::onSearch);
    connect(m_dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DanhGiaTapThePage::onSearch);
    connect(m_cheDoFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DanhGiaTapThePage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &DanhGiaTapThePage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &DanhGiaTapThePage::refreshHistory);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &DanhGiaTapThePage::refresh);

    refresh();
}

void DanhGiaTapThePage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void DanhGiaTapThePage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int dvId = m_dvFilter->currentData().toInt();
    const QString cheDo = m_cheDoFilter->currentData().toString();

    QList<Domain::BaoCaoTapThe> filtered;
    for (const auto &bc : repo.baoCaoTapThes()) {
        if (dvId > 0 && bc.maDonVi != dvId) continue;
        const auto *cv = repo.findCongViec(bc.maCongViec);
        if (!cheDo.isEmpty() && (!cv || cv->cheDoDanhGia != cheDo)) continue;
        filtered.push_back(bc);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const qint64 prev = activeRowId(m_table);
    m_table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &bc = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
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

        setCheckCell(m_table, r, bc.maBaoCao);
        setTextCell(m_table, r, 1, QStringLiteral("BC-%1").arg(bc.maBaoCao, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        setTextCell(m_table, r, 2, cv ? QStringLiteral("%1 - %2").arg(cv->soCongViec, cv->tenCongViec) : QString());
        setTextCell(m_table, r, 3, repo.tenDonViDayDu(bc.maDonVi));
        setTextCell(m_table, r, 4, QString::number(bc.lanBaoCao), Qt::AlignCenter);
        setTextCell(m_table, r, 5, cv ? Domain::formatCheDoDanhGia(cv->cheDoDanhGia) : QString(), Qt::AlignCenter);
        setTextCell(m_table, r, 6, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
        setTextCell(m_table, r, 7, dgKetQua, Qt::AlignCenter, dgColor);
        setTextCell(m_table, r, 8, dgMuc, Qt::AlignCenter);
    }

    adjustTableColumns(m_table, 2, true, 165);
    if (restoreRow >= 0) m_table->selectRow(restoreRow);
    else if (m_table->rowCount() > 0) m_table->selectRow(0);
    refreshHistory();
}

void DanhGiaTapThePage::refreshHistory() {
    m_historyTable->setRowCount(0);
    const qint64 bcId = activeRowId(m_table);
    if (bcId <= 0) return;
    const auto &repo = Data::MockRepository::instance();
    for (const auto &dg : repo.danhGiaTapThes()) {
        if (dg.maBaoCao != bcId) continue;
        const int r = m_historyTable->rowCount();
        m_historyTable->insertRow(r);
        const auto *muc = dg.maMuc.has_value() ? repo.findMucDanhGia(*dg.maMuc) : nullptr;
        setTextCell(m_historyTable, r, 0, QString::number(dg.lanDanhGia), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 1, repo.tenDonViDayDu(dg.maDonViDanhGia));
        setTextCell(m_historyTable, r, 2, dg.hoanThanh ? QStringLiteral("Hoàn thành") : QStringLiteral("Không hoàn thành"), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 3, muc ? muc->tenMuc : QStringLiteral("--"), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 4, dg.lyDo);
        setTextCell(m_historyTable, r, 5, dg.nhanXet);
        setTextCell(m_historyTable, r, 6, repo.tenNguoiDungTaiKhoan(dg.maNguoiDanhGia));
        setTextCell(m_historyTable, r, 7, dg.danhGiaLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }
}

void DanhGiaTapThePage::onDanhGia() {
    const qint64 bcId = activeRowId(m_table);
    if (bcId <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn báo cáo"), QStringLiteral("Vui lòng chọn báo cáo tập thể cần đánh giá."));
        return;
    }
    DanhGiaDialog dlg(DanhGiaDialog::TapThe, bcId, this);
    dlg.exec();
}

// ============================================================================
// DanhGiaCaNhanPage
// ============================================================================

DanhGiaCaNhanPage::DanhGiaCaNhanPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("ĐÁNH GIÁ CÁ NHÂN"));

    auto *dgBtn = makeActionButton(QStringLiteral("Đánh giá cá nhân (lần mới)"), this);
    shell.actionLayout->addWidget(dgBtn);

    m_cheDoFilter = new QComboBox(this);
    m_cheDoFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_cheDoFilter->addItem(QStringLiteral("Xác nhận"), QStringLiteral("XACNHAN"));
    m_cheDoFilter->addItem(QStringLiteral("Chất lượng"), QStringLiteral("CHATLUONG"));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Chế độ đánh giá:"), this));
    shell.filterLayout->addWidget(m_cheDoFilter);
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
        {QString(), QStringLiteral("Mã BC"), QStringLiteral("Việc nhỏ"), QStringLiteral("Quân nhân"),
         QStringLiteral("Lần BC"), QStringLiteral("Chế độ"), QStringLiteral("Kết quả báo cáo"),
         QStringLiteral("Đánh giá mới nhất"), QStringLiteral("Mức chất lượng")},
        true, {34, 70, 220, 175, 65, 95, 125, 140, 120}, 2);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    auto *tabs = new QTabWidget(splitter);
    m_historyTable = new QTableWidget(tabs);
    setupDataTable(
        m_historyTable,
        {QStringLiteral("Lần ĐG"), QStringLiteral("Đơn vị đánh giá"), QStringLiteral("Kết quả"),
         QStringLiteral("Mức đánh giá"), QStringLiteral("Lý do (nếu KHT)"), QStringLiteral("Nhận xét"),
         QStringLiteral("Người đánh giá"), QStringLiteral("Thời điểm")},
        false, {60, 150, 120, 110, 150, 220, 150, 120}, 5);
    tabs->addTab(m_historyTable, QStringLiteral("Lịch sử các lần đánh giá cá nhân"));

    splitter->addWidget(topPane);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    shell.bodyLayout->addWidget(splitter, 1);

    connect(dgBtn, &QPushButton::clicked, this, &DanhGiaCaNhanPage::onDanhGia);
    connect(searchBtn, &QPushButton::clicked, this, &DanhGiaCaNhanPage::onSearch);
    connect(m_cheDoFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &DanhGiaCaNhanPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &DanhGiaCaNhanPage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &DanhGiaCaNhanPage::refreshHistory);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &DanhGiaCaNhanPage::refresh);

    refresh();
}

void DanhGiaCaNhanPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void DanhGiaCaNhanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString cheDo = m_cheDoFilter->currentData().toString();

    QList<Domain::BaoCaoCaNhan> filtered;
    for (const auto &bc : repo.baoCaoCaNhans()) {
        const auto *vn = repo.findViecNho(bc.maViecNho);
        const auto *cv = vn ? repo.findCongViec(vn->maCongViec) : nullptr;
        if (!cheDo.isEmpty() && (!cv || cv->cheDoDanhGia != cheDo)) continue;
        filtered.push_back(bc);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const qint64 prev = activeRowId(m_table);
    m_table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &bc = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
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

        setCheckCell(m_table, r, bc.maBaoCaoCaNhan);
        setTextCell(m_table, r, 1, QStringLiteral("BCN-%1").arg(bc.maBaoCaoCaNhan, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        setTextCell(m_table, r, 2, vn ? vn->tenViecNho : QString());
        setTextCell(m_table, r, 3, qn ? QStringLiteral("%1 (%2)").arg(qn->hoTen, qn->soHieu) : QString());
        setTextCell(m_table, r, 4, QString::number(bc.lanBaoCao), Qt::AlignCenter);
        setTextCell(m_table, r, 5, cv ? Domain::formatCheDoDanhGia(cv->cheDoDanhGia) : QString(), Qt::AlignCenter);
        setTextCell(m_table, r, 6, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
        setTextCell(m_table, r, 7, dgKetQua, Qt::AlignCenter);
        setTextCell(m_table, r, 8, dgMuc, Qt::AlignCenter);
    }

    adjustTableColumns(m_table, 2, true, 165);
    if (restoreRow >= 0) m_table->selectRow(restoreRow);
    else if (m_table->rowCount() > 0) m_table->selectRow(0);
    refreshHistory();
}

void DanhGiaCaNhanPage::refreshHistory() {
    m_historyTable->setRowCount(0);
    const qint64 bcId = activeRowId(m_table);
    if (bcId <= 0) return;
    const auto &repo = Data::MockRepository::instance();
    for (const auto &dg : repo.danhGiaCaNhans()) {
        if (dg.maBaoCaoCaNhan != bcId) continue;
        const int r = m_historyTable->rowCount();
        m_historyTable->insertRow(r);
        const auto *muc = dg.maMuc.has_value() ? repo.findMucDanhGia(*dg.maMuc) : nullptr;
        setTextCell(m_historyTable, r, 0, QString::number(dg.lanDanhGia), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 1, repo.tenDonViDayDu(dg.maDonViDanhGia));
        setTextCell(m_historyTable, r, 2, dg.hoanThanh ? QStringLiteral("Hoàn thành") : QStringLiteral("Không hoàn thành"), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 3, muc ? muc->tenMuc : QStringLiteral("--"), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 4, dg.lyDo);
        setTextCell(m_historyTable, r, 5, dg.nhanXet);
        setTextCell(m_historyTable, r, 6, repo.tenNguoiDungTaiKhoan(dg.maNguoiDanhGia));
        setTextCell(m_historyTable, r, 7, dg.danhGiaLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }
}

void DanhGiaCaNhanPage::onDanhGia() {
    const qint64 bcId = activeRowId(m_table);
    if (bcId <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn báo cáo"), QStringLiteral("Vui lòng chọn báo cáo cá nhân cần đánh giá."));
        return;
    }
    DanhGiaDialog dlg(DanhGiaDialog::CaNhan, bcId, this);
    dlg.exec();
}

} // namespace Ui
