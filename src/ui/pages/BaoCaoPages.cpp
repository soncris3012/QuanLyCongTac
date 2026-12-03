#include "ui/pages/BaoCaoPages.h"
#include "ui_BaoCaoCaNhanPage.h"
#include "ui_BaoCaoTapThePage.h"

#include "data/MockRepository.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

// ============================================================================
// BaoCaoTapThePage
// ============================================================================

BaoCaoTapThePage::BaoCaoTapThePage(QWidget *parent)
    : QWidget(parent), ui(new Ui::BaoCaoTapThePage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->dvFilter, true, false, false);
    ui->kqFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->kqFilter->addItem(QStringLiteral("Chưa báo cáo"), QStringLiteral("CHUA_BAO_CAO"));
    ui->kqFilter->addItem(QStringLiteral("Đang thực hiện"), QStringLiteral("DANG_LAM"));
    ui->kqFilter->addItem(QStringLiteral("Hoàn thành"), QStringLiteral("HOAN_THANH"));
    ui->kqFilter->addItem(QStringLiteral("Không hoàn thành"), QStringLiteral("KHONG_HOAN_THANH"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Số công việc"), QStringLiteral("Tên công việc"),
         QStringLiteral("Đơn vị thực hiện"), QStringLiteral("Vai trò"), QStringLiteral("Lần mới nhất"),
         QStringLiteral("Thời điểm thực tế"), QStringLiteral("Kết quả"), QStringLiteral("Nội dung báo cáo")},
        true, {34, 95, 210, 145, 80, 85, 120, 120, 240}, 8);

    AppUi::setupDataTable(
        ui->historyTable,
        {QStringLiteral("Lần BC"), QStringLiteral("Thời điểm thực tế"), QStringLiteral("Kết quả"),
         QStringLiteral("Lý do"), QStringLiteral("Nội dung"), QStringLiteral("Người nhập"),
         QStringLiteral("Thời điểm nhập")},
        false, {60, 125, 120, 160, 260, 160, 125}, 4);

    AppUi::setupDataTable(
        ui->thamGiaTable,
        {QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"), QStringLiteral("Đơn vị"),
         QStringLiteral("Trạng thái"), QStringLiteral("Lý do (Vắng/Miễn)")},
        false, {90, 200, 175, 100, 300}, 4);

    AppUi::setupDataTable(
        ui->nhanXetTable,
        {QStringLiteral("Quân nhân"), QStringLiteral("Loại nhận xét"), QStringLiteral("Nội dung"),
         QStringLiteral("Người nhận xét"), QStringLiteral("Thời điểm")},
        false, {180, 140, 320, 160, 125}, 2);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 4);

    connect(ui->nopBtn, &QPushButton::clicked, this, &BaoCaoTapThePage::onNopBaoCao);
    connect(ui->tgBtn, &QPushButton::clicked, this, &BaoCaoTapThePage::onGhiNhanThamGia);
    connect(ui->nxBtn, &QPushButton::clicked, this, &BaoCaoTapThePage::onThemNhanXet);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &BaoCaoTapThePage::onSearch);
    connect(ui->cvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoTapThePage::onSearch);
    connect(ui->dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoTapThePage::onSearch);
    connect(ui->kqFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoTapThePage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &BaoCaoTapThePage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, &BaoCaoTapThePage::refreshBottomTabs);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &BaoCaoTapThePage::refresh);

    refresh();
}

BaoCaoTapThePage::~BaoCaoTapThePage() { delete ui; }

void BaoCaoTapThePage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void BaoCaoTapThePage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int prevCv = ui->cvFilter->currentData().toInt();
    ui->cvFilter->blockSignals(true);
    ui->cvFilter->clear();
    ui->cvFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &cv : repo.congViecs()) {
        ui->cvFilter->addItem(QStringLiteral("%1 - %2").arg(cv.soCongViec, cv.tenCongViec), cv.maCongViec);
    }
    if (prevCv > 0) {
        const int idx = ui->cvFilter->findData(prevCv);
        if (idx >= 0) ui->cvFilter->setCurrentIndex(idx);
    }
    ui->cvFilter->blockSignals(false);

    const int cvId = ui->cvFilter->currentData().toInt();
    const int dvId = ui->dvFilter->currentData().toInt();
    const QString kqFilter = ui->kqFilter->currentData().toString();

    QList<Domain::PhanCongDonVi> filtered;
    for (const auto &pc : repo.phanCongDonVis()) {
        if (cvId > 0 && pc.maCongViec != cvId) continue;
        if (dvId > 0 && pc.maDonVi != dvId) continue;
        const auto *latest = repo.baoCaoTapTheMoiNhat(pc.maCongViec, pc.maDonVi);
        if (!kqFilter.isEmpty()) {
            if (kqFilter == QStringLiteral("CHUA_BAO_CAO")) {
                if (latest != nullptr) continue;
            } else if (!latest || latest->ketQua != kqFilter) {
                continue;
            }
        }
        filtered.push_back(pc);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const QString prevKey = AppUi::activeRowStrId(ui->table);
    ui->table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &pc = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        const QString key = QStringLiteral("%1:%2").arg(pc.maCongViec).arg(pc.maDonVi);
        if (key == prevKey) restoreRow = r;

        const auto *cv = repo.findCongViec(pc.maCongViec);
        const auto *latest = repo.baoCaoTapTheMoiNhat(pc.maCongViec, pc.maDonVi);

        AppUi::setCheckCell(ui->table, r, latest ? latest->maBaoCao : 0, key);
        AppUi::setTextCell(ui->table, r, 1, cv ? cv->soCongViec : QString());
        AppUi::setTextCell(ui->table, r, 2, cv ? cv->tenCongViec : QString());
        AppUi::setTextCell(ui->table, r, 3, repo.tenDonViDayDu(pc.maDonVi));
        AppUi::setTextCell(ui->table, r, 4, Domain::formatVaiTro(pc.vaiTro), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 5, latest ? QStringLiteral("Lần %1").arg(latest->lanBaoCao) : QStringLiteral("Chưa nộp"), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 6, latest ? latest->thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")) : QStringLiteral("--"), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, latest ? Domain::formatKetQuaBaoCao(latest->ketQua) : QStringLiteral("Chưa báo cáo"), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 8, latest ? latest->noiDung : QString());
    }

    AppUi::adjustTableColumns(ui->table, 8, true, 165);
    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);
    refreshBottomTabs();
}

void BaoCaoTapThePage::refreshBottomTabs() {
    ui->historyTable->setRowCount(0);
    ui->thamGiaTable->setRowCount(0);
    ui->nhanXetTable->setRowCount(0);

    const QString key = AppUi::activeRowStrId(ui->table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) return;
    const int cvId = parts[0].toInt();
    const int dvId = parts[1].toInt();
    const auto &repo = Data::MockRepository::instance();

    for (const auto &bc : repo.baoCaoCuaCongViec(cvId, dvId)) {
        const int r = ui->historyTable->rowCount();
        ui->historyTable->insertRow(r);
        AppUi::setTextCell(ui->historyTable, r, 0, QString::number(bc.lanBaoCao), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 1, bc.thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 2, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 3, bc.lyDo);
        AppUi::setTextCell(ui->historyTable, r, 4, bc.noiDung);
        AppUi::setTextCell(ui->historyTable, r, 5, repo.tenNguoiDungTaiKhoan(bc.maNguoiNhap));
        AppUi::setTextCell(ui->historyTable, r, 6, bc.nhapLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }

    const auto *latest = repo.baoCaoTapTheMoiNhat(cvId, dvId);
    if (latest) {
        for (const auto &tg : repo.thamGiaThucTes()) {
            if (tg.maBaoCao != latest->maBaoCao) continue;
            const auto *qn = repo.findQuanNhan(tg.maQuanNhan);
            const int r = ui->thamGiaTable->rowCount();
            ui->thamGiaTable->insertRow(r);
            AppUi::setTextCell(ui->thamGiaTable, r, 0, qn ? qn->soHieu : QString(), Qt::AlignCenter);
            AppUi::setTextCell(ui->thamGiaTable, r, 1, qn ? qn->hoTen : QString());
            AppUi::setTextCell(ui->thamGiaTable, r, 2, qn ? repo.tenDonViDayDu(repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan)) : QString());
            AppUi::setTextCell(ui->thamGiaTable, r, 3, Domain::formatTrangThaiThamGia(tg.trangThai), Qt::AlignCenter);
            AppUi::setTextCell(ui->thamGiaTable, r, 4, tg.lyDo);
        }

        for (const auto &nx : repo.nhanXetCaNhans()) {
            if (nx.maBaoCao != latest->maBaoCao) continue;
            const auto *qn = repo.findQuanNhan(nx.maQuanNhan);
            const int r = ui->nhanXetTable->rowCount();
            ui->nhanXetTable->insertRow(r);
            AppUi::setTextCell(ui->nhanXetTable, r, 0, qn ? QStringLiteral("%1 (%2)").arg(qn->hoTen, qn->soHieu) : QString());
            AppUi::setTextCell(ui->nhanXetTable, r, 1, Domain::formatLoaiNhanXet(nx.loai), Qt::AlignCenter);
            AppUi::setTextCell(ui->nhanXetTable, r, 2, nx.noiDung);
            AppUi::setTextCell(ui->nhanXetTable, r, 3, repo.tenNguoiDungTaiKhoan(nx.maNguoiNhanXet));
            AppUi::setTextCell(ui->nhanXetTable, r, 4, nx.nhanXetLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        }
    }

    AppUi::adjustTableColumns(ui->historyTable, 4, false, 165);
    AppUi::adjustTableColumns(ui->thamGiaTable, 4, false, 165);
    AppUi::adjustTableColumns(ui->nhanXetTable, 2, false, 165);
}

void BaoCaoTapThePage::onNopBaoCao() {
    const QString key = AppUi::activeRowStrId(ui->table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn phân công"), QStringLiteral("Vui lòng chọn phân công đơn vị cần nộp báo cáo."));
        return;
    }
    BaoCaoTapTheDialog dlg(parts[0].toInt(), parts[1].toInt(), this);
    dlg.exec();
}

void BaoCaoTapThePage::onGhiNhanThamGia() {
    const qint64 bcId = AppUi::activeRowId(ui->table);
    if (bcId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa có báo cáo"), QStringLiteral("Đơn vị cần nộp ít nhất 1 lần báo cáo tập thể trước khi điểm danh tham gia thực tế."));
        return;
    }
    ThamGiaThucTeDialog dlg(bcId, this);
    dlg.exec();
}

void BaoCaoTapThePage::onThemNhanXet() {
    const qint64 bcId = AppUi::activeRowId(ui->table);
    if (bcId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa có báo cáo"), QStringLiteral("Đơn vị cần có báo cáo tập thể và danh sách tham gia thực tế trước."));
        return;
    }
    NhanXetCaNhanDialog dlg(bcId, this);
    dlg.exec();
}

// ============================================================================
// BaoCaoCaNhanPage
// ============================================================================

BaoCaoCaNhanPage::BaoCaoCaNhanPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::BaoCaoCaNhanPage) {
    ui->setupUi(this);

    ui->kqFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->kqFilter->addItem(QStringLiteral("Chưa báo cáo"), QStringLiteral("CHUA_BAO_CAO"));
    ui->kqFilter->addItem(QStringLiteral("Đang thực hiện"), QStringLiteral("DANG_LAM"));
    ui->kqFilter->addItem(QStringLiteral("Hoàn thành"), QStringLiteral("HOAN_THANH"));
    ui->kqFilter->addItem(QStringLiteral("Không hoàn thành"), QStringLiteral("KHONG_HOAN_THANH"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Việc nhỏ"), QStringLiteral("Số hiệu"), QStringLiteral("Quân nhân"),
         QStringLiteral("Đơn vị"), QStringLiteral("Lần mới nhất"), QStringLiteral("Thời điểm thực tế"),
         QStringLiteral("Kết quả"), QStringLiteral("Nội dung")},
        true, {34, 210, 80, 175, 150, 85, 120, 120, 230}, 8);

    AppUi::setupDataTable(
        ui->historyTable,
        {QStringLiteral("Lần BC"), QStringLiteral("Thời điểm thực tế"), QStringLiteral("Kết quả"),
         QStringLiteral("Lý do"), QStringLiteral("Nội dung"), QStringLiteral("Người nhập"),
         QStringLiteral("Thời điểm nhập")},
        false, {60, 125, 120, 160, 260, 160, 125}, 4);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 4);

    connect(ui->nopBtn, &QPushButton::clicked, this, &BaoCaoCaNhanPage::onNopBaoCao);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &BaoCaoCaNhanPage::onSearch);
    connect(ui->vnFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoCaNhanPage::onSearch);
    connect(ui->kqFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoCaNhanPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &BaoCaoCaNhanPage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, &BaoCaoCaNhanPage::refreshHistory);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &BaoCaoCaNhanPage::refresh);

    refresh();
}

BaoCaoCaNhanPage::~BaoCaoCaNhanPage() { delete ui; }

void BaoCaoCaNhanPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void BaoCaoCaNhanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int prevVn = ui->vnFilter->currentData().toInt();
    ui->vnFilter->blockSignals(true);
    ui->vnFilter->clear();
    ui->vnFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &vn : repo.viecNhos()) {
        ui->vnFilter->addItem(vn.tenViecNho, vn.maViecNho);
    }
    if (prevVn > 0) {
        const int idx = ui->vnFilter->findData(prevVn);
        if (idx >= 0) ui->vnFilter->setCurrentIndex(idx);
    }
    ui->vnFilter->blockSignals(false);

    const int vnId = ui->vnFilter->currentData().toInt();
    const QString kqFilter = ui->kqFilter->currentData().toString();

    QList<Domain::PhanCongCaNhan> filtered;
    for (const auto &pc : repo.phanCongCaNhans()) {
        if (vnId > 0 && pc.maViecNho != vnId) continue;
        const auto *latest = repo.baoCaoCaNhanMoiNhat(pc.maViecNho, pc.maQuanNhan);
        if (!kqFilter.isEmpty()) {
            if (kqFilter == QStringLiteral("CHUA_BAO_CAO")) {
                if (latest != nullptr) continue;
            } else if (!latest || latest->ketQua != kqFilter) {
                continue;
            }
        }
        filtered.push_back(pc);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const QString prevKey = AppUi::activeRowStrId(ui->table);
    ui->table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &pc = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        const QString key = QStringLiteral("%1:%2").arg(pc.maViecNho).arg(pc.maQuanNhan);
        if (key == prevKey) restoreRow = r;

        const auto *vn = repo.findViecNho(pc.maViecNho);
        const auto *qn = repo.findQuanNhan(pc.maQuanNhan);
        const auto *latest = repo.baoCaoCaNhanMoiNhat(pc.maViecNho, pc.maQuanNhan);
        const int dvId = qn ? repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan) : 0;

        AppUi::setCheckCell(ui->table, r, latest ? latest->maBaoCaoCaNhan : 0, key);
        AppUi::setTextCell(ui->table, r, 1, vn ? vn->tenViecNho : QString());
        AppUi::setTextCell(ui->table, r, 2, qn ? qn->soHieu : QString(), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 3, qn ? qn->hoTen : QString());
        AppUi::setTextCell(ui->table, r, 4, repo.tenDonViDayDu(dvId));
        AppUi::setTextCell(ui->table, r, 5, latest ? QStringLiteral("Lần %1").arg(latest->lanBaoCao) : QStringLiteral("Chưa nộp"), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 6, latest ? latest->thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")) : QStringLiteral("--"), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, latest ? Domain::formatKetQuaBaoCao(latest->ketQua) : QStringLiteral("Chưa báo cáo"), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 8, latest ? latest->noiDung : QString());
    }

    AppUi::adjustTableColumns(ui->table, 8, true, 165);
    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);
    refreshHistory();
}

void BaoCaoCaNhanPage::refreshHistory() {
    ui->historyTable->setRowCount(0);
    const QString key = AppUi::activeRowStrId(ui->table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) return;
    const int vnId = parts[0].toInt();
    const int qnId = parts[1].toInt();

    const auto &repo = Data::MockRepository::instance();
    for (const auto &bc : repo.baoCaoCaNhans()) {
        if (bc.maViecNho == vnId && bc.maQuanNhan == qnId) {
            const int r = ui->historyTable->rowCount();
            ui->historyTable->insertRow(r);
            AppUi::setTextCell(ui->historyTable, r, 0, QString::number(bc.lanBaoCao), Qt::AlignCenter);
            AppUi::setTextCell(ui->historyTable, r, 1, bc.thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
            AppUi::setTextCell(ui->historyTable, r, 2, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
            AppUi::setTextCell(ui->historyTable, r, 3, bc.lyDo);
            AppUi::setTextCell(ui->historyTable, r, 4, bc.noiDung);
            AppUi::setTextCell(ui->historyTable, r, 5, repo.tenNguoiDungTaiKhoan(bc.maNguoiNhap));
            AppUi::setTextCell(ui->historyTable, r, 6, bc.nhapLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        }
    }
    AppUi::adjustTableColumns(ui->historyTable, 4, false, 165);
}

void BaoCaoCaNhanPage::onNopBaoCao() {
    const QString key = AppUi::activeRowStrId(ui->table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn phân công"), QStringLiteral("Vui lòng chọn quân nhân được giao việc nhỏ cần nộp báo cáo."));
        return;
    }
    BaoCaoCaNhanDialog dlg(parts[0].toInt(), parts[1].toInt(), this);
    dlg.exec();
}
