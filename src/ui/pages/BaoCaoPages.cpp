#include "ui/pages/BaoCaoPages.h"

#include "data/MockRepository.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QLabel>
#include <QSplitter>
#include <QTabWidget>
#include <QVBoxLayout>

namespace Ui {

// ============================================================================
// BaoCaoTapThePage
// ============================================================================

BaoCaoTapThePage::BaoCaoTapThePage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("BÁO CÁO TẬP THỂ"));

    auto *nopBtn = makeActionButton(QStringLiteral("Nộp báo cáo (lần mới)"), this);
    auto *tgBtn = makeActionButton(QStringLiteral("Ghi nhận tham gia thực tế"), this);
    auto *nxBtn = makeActionButton(QStringLiteral("Nhận xét cá nhân"), this);
    shell.actionLayout->addWidget(nopBtn);
    shell.actionLayout->addWidget(tgBtn);
    shell.actionLayout->addWidget(nxBtn);

    m_cvFilter = new QComboBox(this);
    m_cvFilter->setMinimumWidth(210);
    m_dvFilter = new QComboBox(this);
    populateDonViCombo(m_dvFilter, true, false, false);
    m_kqFilter = new QComboBox(this);
    m_kqFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_kqFilter->addItem(QStringLiteral("Chưa báo cáo"), QStringLiteral("CHUA_BAO_CAO"));
    m_kqFilter->addItem(QStringLiteral("Đang thực hiện"), QStringLiteral("DANG_LAM"));
    m_kqFilter->addItem(QStringLiteral("Hoàn thành"), QStringLiteral("HOAN_THANH"));
    m_kqFilter->addItem(QStringLiteral("Không hoàn thành"), QStringLiteral("KHONG_HOAN_THANH"));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Công việc:"), this));
    shell.filterLayout->addWidget(m_cvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị:"), this));
    shell.filterLayout->addWidget(m_dvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Kết quả mới nhất:"), this));
    shell.filterLayout->addWidget(m_kqFilter);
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
        {QString(), QStringLiteral("Số công việc"), QStringLiteral("Tên công việc"),
         QStringLiteral("Đơn vị thực hiện"), QStringLiteral("Vai trò"), QStringLiteral("Lần mới nhất"),
         QStringLiteral("Thời điểm thực tế"), QStringLiteral("Kết quả"), QStringLiteral("Nội dung báo cáo")},
        true, {34, 95, 210, 145, 80, 85, 120, 120, 240}, 8);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    auto *tabs = new QTabWidget(splitter);
    m_historyTable = new QTableWidget(tabs);
    setupDataTable(
        m_historyTable,
        {QStringLiteral("Lần BC"), QStringLiteral("Thời điểm thực tế"), QStringLiteral("Kết quả"),
         QStringLiteral("Lý do"), QStringLiteral("Nội dung"), QStringLiteral("Người nhập"),
         QStringLiteral("Thời điểm nhập")},
        false, {60, 125, 120, 160, 260, 160, 125}, 4);

    m_thamGiaTable = new QTableWidget(tabs);
    setupDataTable(
        m_thamGiaTable,
        {QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"), QStringLiteral("Đơn vị"),
         QStringLiteral("Trạng thái"), QStringLiteral("Lý do (Vắng/Miễn)")},
        false, {90, 200, 175, 100, 300}, 4);

    m_nhanXetTable = new QTableWidget(tabs);
    setupDataTable(
        m_nhanXetTable,
        {QStringLiteral("Quân nhân"), QStringLiteral("Loại nhận xét"), QStringLiteral("Nội dung"),
         QStringLiteral("Người nhận xét"), QStringLiteral("Thời điểm")},
        false, {180, 140, 320, 160, 125}, 2);

    tabs->addTab(m_historyTable, QStringLiteral("Lịch sử các lần báo cáo"));
    tabs->addTab(m_thamGiaTable, QStringLiteral("Quân số tham gia thực tế"));
    tabs->addTab(m_nhanXetTable, QStringLiteral("Nhận xét cá nhân"));

    splitter->addWidget(topPane);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    shell.bodyLayout->addWidget(splitter, 1);

    connect(nopBtn, &QPushButton::clicked, this, &BaoCaoTapThePage::onNopBaoCao);
    connect(tgBtn, &QPushButton::clicked, this, &BaoCaoTapThePage::onGhiNhanThamGia);
    connect(nxBtn, &QPushButton::clicked, this, &BaoCaoTapThePage::onThemNhanXet);
    connect(searchBtn, &QPushButton::clicked, this, &BaoCaoTapThePage::onSearch);
    connect(m_cvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoTapThePage::onSearch);
    connect(m_dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoTapThePage::onSearch);
    connect(m_kqFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoTapThePage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &BaoCaoTapThePage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &BaoCaoTapThePage::refreshBottomTabs);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &BaoCaoTapThePage::refresh);

    refresh();
}

void BaoCaoTapThePage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void BaoCaoTapThePage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int prevCv = m_cvFilter->currentData().toInt();
    m_cvFilter->blockSignals(true);
    m_cvFilter->clear();
    m_cvFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &cv : repo.congViecs()) {
        m_cvFilter->addItem(QStringLiteral("%1 - %2").arg(cv.soCongViec, cv.tenCongViec), cv.maCongViec);
    }
    if (prevCv > 0) {
        const int idx = m_cvFilter->findData(prevCv);
        if (idx >= 0) m_cvFilter->setCurrentIndex(idx);
    }
    m_cvFilter->blockSignals(false);

    const int cvId = m_cvFilter->currentData().toInt();
    const int dvId = m_dvFilter->currentData().toInt();
    const QString kqFilter = m_kqFilter->currentData().toString();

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

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const QString prevKey = activeRowStrId(m_table);
    m_table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &pc = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        const QString key = QStringLiteral("%1:%2").arg(pc.maCongViec).arg(pc.maDonVi);
        if (key == prevKey) restoreRow = r;

        const auto *cv = repo.findCongViec(pc.maCongViec);
        const auto *latest = repo.baoCaoTapTheMoiNhat(pc.maCongViec, pc.maDonVi);

        setCheckCell(m_table, r, latest ? latest->maBaoCao : 0, key);
        setTextCell(m_table, r, 1, cv ? cv->soCongViec : QString());
        setTextCell(m_table, r, 2, cv ? cv->tenCongViec : QString());
        setTextCell(m_table, r, 3, repo.tenDonViDayDu(pc.maDonVi));
        setTextCell(m_table, r, 4, Domain::formatVaiTro(pc.vaiTro), Qt::AlignCenter);
        setTextCell(m_table, r, 5, latest ? QStringLiteral("Lần %1").arg(latest->lanBaoCao) : QStringLiteral("Chưa nộp"), Qt::AlignCenter);
        setTextCell(m_table, r, 6, latest ? latest->thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")) : QStringLiteral("--"), Qt::AlignCenter);
        setTextCell(m_table, r, 7, latest ? Domain::formatKetQuaBaoCao(latest->ketQua) : QStringLiteral("Chưa báo cáo"), Qt::AlignCenter);
        setTextCell(m_table, r, 8, latest ? latest->noiDung : QString());
    }

    adjustTableColumns(m_table, 8, true, 165);
    if (restoreRow >= 0) m_table->selectRow(restoreRow);
    else if (m_table->rowCount() > 0) m_table->selectRow(0);
    refreshBottomTabs();
}

void BaoCaoTapThePage::refreshBottomTabs() {
    m_historyTable->setRowCount(0);
    m_thamGiaTable->setRowCount(0);
    m_nhanXetTable->setRowCount(0);

    const QString key = activeRowStrId(m_table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) return;
    const int cvId = parts[0].toInt();
    const int dvId = parts[1].toInt();
    const auto &repo = Data::MockRepository::instance();

    const auto reports = repo.baoCaoCuaCongViec(cvId, dvId);
    for (const auto &bc : reports) {
        const int r = m_historyTable->rowCount();
        m_historyTable->insertRow(r);
        setTextCell(m_historyTable, r, 0, QString::number(bc.lanBaoCao), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 1, bc.thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 2, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 3, bc.lyDo);
        setTextCell(m_historyTable, r, 4, bc.noiDung);
        setTextCell(m_historyTable, r, 5, repo.tenNguoiDungTaiKhoan(bc.maNguoiNhap));
        setTextCell(m_historyTable, r, 6, bc.nhapLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }

    const auto *latest = repo.baoCaoTapTheMoiNhat(cvId, dvId);
    if (!latest) return;

    for (const auto &tg : repo.thamGiaThucTes()) {
        if (tg.maBaoCao != latest->maBaoCao) continue;
        const auto *qn = repo.findQuanNhan(tg.maQuanNhan);
        const int r = m_thamGiaTable->rowCount();
        m_thamGiaTable->insertRow(r);
        setTextCell(m_thamGiaTable, r, 0, qn ? qn->soHieu : QString(), Qt::AlignCenter);
        setTextCell(m_thamGiaTable, r, 1, qn ? qn->hoTen : QString());
        setTextCell(m_thamGiaTable, r, 2, qn ? repo.tenDonViDayDu(repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan)) : QString());
        setTextCell(m_thamGiaTable, r, 3, Domain::formatTrangThaiThamGia(tg.trangThai), Qt::AlignCenter);
        setTextCell(m_thamGiaTable, r, 4, tg.lyDo);
    }

    for (const auto &nx : repo.nhanXetCaNhans()) {
        if (nx.maBaoCao != latest->maBaoCao) continue;
        const auto *qn = repo.findQuanNhan(nx.maQuanNhan);
        const int r = m_nhanXetTable->rowCount();
        m_nhanXetTable->insertRow(r);
        setTextCell(m_nhanXetTable, r, 0, qn ? QStringLiteral("%1 (%2)").arg(qn->hoTen, qn->soHieu) : QString());
        setTextCell(m_nhanXetTable, r, 1, Domain::formatLoaiNhanXet(nx.loai), Qt::AlignCenter);
        setTextCell(m_nhanXetTable, r, 2, nx.noiDung);
        setTextCell(m_nhanXetTable, r, 3, repo.tenNguoiDungTaiKhoan(nx.maNguoiNhanXet));
        setTextCell(m_nhanXetTable, r, 4, nx.nhanXetLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }
}

void BaoCaoTapThePage::onNopBaoCao() {
    const QString key = activeRowStrId(m_table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) {
        showOpError(this, QStringLiteral("Chưa chọn phân công"), QStringLiteral("Vui lòng chọn phân công đơn vị cần nộp báo cáo."));
        return;
    }
    BaoCaoTapTheDialog dlg(parts[0].toInt(), parts[1].toInt(), this);
    dlg.exec();
}

void BaoCaoTapThePage::onGhiNhanThamGia() {
    const qint64 bcId = activeRowId(m_table);
    if (bcId <= 0) {
        showOpError(this, QStringLiteral("Chưa có báo cáo"), QStringLiteral("Đơn vị cần nộp ít nhất 1 lần báo cáo tập thể trước khi điểm danh tham gia thực tế."));
        return;
    }
    ThamGiaThucTeDialog dlg(bcId, this);
    dlg.exec();
}

void BaoCaoTapThePage::onThemNhanXet() {
    const qint64 bcId = activeRowId(m_table);
    if (bcId <= 0) {
        showOpError(this, QStringLiteral("Chưa có báo cáo"), QStringLiteral("Đơn vị cần có báo cáo tập thể và danh sách tham gia thực tế trước."));
        return;
    }
    NhanXetCaNhanDialog dlg(bcId, this);
    dlg.exec();
}

// ============================================================================
// BaoCaoCaNhanPage
// ============================================================================

BaoCaoCaNhanPage::BaoCaoCaNhanPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("BÁO CÁO CÁ NHÂN"));

    auto *nopBtn = makeActionButton(QStringLiteral("Nộp báo cáo cá nhân (lần mới)"), this);
    shell.actionLayout->addWidget(nopBtn);

    m_vnFilter = new QComboBox(this);
    m_vnFilter->setMinimumWidth(240);
    m_kqFilter = new QComboBox(this);
    m_kqFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_kqFilter->addItem(QStringLiteral("Chưa báo cáo"), QStringLiteral("CHUA_BAO_CAO"));
    m_kqFilter->addItem(QStringLiteral("Đang thực hiện"), QStringLiteral("DANG_LAM"));
    m_kqFilter->addItem(QStringLiteral("Hoàn thành"), QStringLiteral("HOAN_THANH"));
    m_kqFilter->addItem(QStringLiteral("Không hoàn thành"), QStringLiteral("KHONG_HOAN_THANH"));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Việc nhỏ:"), this));
    shell.filterLayout->addWidget(m_vnFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Kết quả:"), this));
    shell.filterLayout->addWidget(m_kqFilter);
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
        {QString(), QStringLiteral("Việc nhỏ"), QStringLiteral("Số hiệu"), QStringLiteral("Quân nhân"),
         QStringLiteral("Đơn vị"), QStringLiteral("Lần mới nhất"), QStringLiteral("Thời điểm thực tế"),
         QStringLiteral("Kết quả"), QStringLiteral("Nội dung")},
        true, {34, 210, 80, 175, 150, 85, 120, 120, 230}, 8);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    auto *tabs = new QTabWidget(splitter);
    m_historyTable = new QTableWidget(tabs);
    setupDataTable(
        m_historyTable,
        {QStringLiteral("Lần BC"), QStringLiteral("Thời điểm thực tế"), QStringLiteral("Kết quả"),
         QStringLiteral("Lý do"), QStringLiteral("Nội dung"), QStringLiteral("Người nhập"),
         QStringLiteral("Thời điểm nhập")},
        false, {60, 125, 120, 160, 260, 160, 125}, 4);
    tabs->addTab(m_historyTable, QStringLiteral("Lịch sử các lần báo cáo cá nhân"));

    splitter->addWidget(topPane);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    shell.bodyLayout->addWidget(splitter, 1);

    connect(nopBtn, &QPushButton::clicked, this, &BaoCaoCaNhanPage::onNopBaoCao);
    connect(searchBtn, &QPushButton::clicked, this, &BaoCaoCaNhanPage::onSearch);
    connect(m_vnFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoCaNhanPage::onSearch);
    connect(m_kqFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoCaNhanPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &BaoCaoCaNhanPage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &BaoCaoCaNhanPage::refreshHistory);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &BaoCaoCaNhanPage::refresh);

    refresh();
}

void BaoCaoCaNhanPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void BaoCaoCaNhanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int prevVn = m_vnFilter->currentData().toInt();
    m_vnFilter->blockSignals(true);
    m_vnFilter->clear();
    m_vnFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &vn : repo.viecNhos()) {
        m_vnFilter->addItem(vn.tenViecNho, vn.maViecNho);
    }
    if (prevVn > 0) {
        const int idx = m_vnFilter->findData(prevVn);
        if (idx >= 0) m_vnFilter->setCurrentIndex(idx);
    }
    m_vnFilter->blockSignals(false);

    const int vnId = m_vnFilter->currentData().toInt();
    const QString kqFilter = m_kqFilter->currentData().toString();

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

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const QString prevKey = activeRowStrId(m_table);
    m_table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &pc = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        const QString key = QStringLiteral("%1:%2").arg(pc.maViecNho).arg(pc.maQuanNhan);
        if (key == prevKey) restoreRow = r;

        const auto *vn = repo.findViecNho(pc.maViecNho);
        const auto *qn = repo.findQuanNhan(pc.maQuanNhan);
        const auto *latest = repo.baoCaoCaNhanMoiNhat(pc.maViecNho, pc.maQuanNhan);
        const int dvId = qn ? repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan) : 0;

        setCheckCell(m_table, r, latest ? latest->maBaoCaoCaNhan : 0, key);
        setTextCell(m_table, r, 1, vn ? vn->tenViecNho : QString());
        setTextCell(m_table, r, 2, qn ? qn->soHieu : QString(), Qt::AlignCenter);
        setTextCell(m_table, r, 3, qn ? qn->hoTen : QString());
        setTextCell(m_table, r, 4, repo.tenDonViDayDu(dvId));
        setTextCell(m_table, r, 5, latest ? QStringLiteral("Lần %1").arg(latest->lanBaoCao) : QStringLiteral("Chưa nộp"), Qt::AlignCenter);
        setTextCell(m_table, r, 6, latest ? latest->thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")) : QStringLiteral("--"), Qt::AlignCenter);
        setTextCell(m_table, r, 7, latest ? Domain::formatKetQuaBaoCao(latest->ketQua) : QStringLiteral("Chưa báo cáo"), Qt::AlignCenter);
        setTextCell(m_table, r, 8, latest ? latest->noiDung : QString());
    }

    adjustTableColumns(m_table, 8, true, 165);
    if (restoreRow >= 0) m_table->selectRow(restoreRow);
    else if (m_table->rowCount() > 0) m_table->selectRow(0);
    refreshHistory();
}

void BaoCaoCaNhanPage::refreshHistory() {
    m_historyTable->setRowCount(0);
    const QString key = activeRowStrId(m_table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) return;
    const int vnId = parts[0].toInt();
    const int qnId = parts[1].toInt();

    const auto &repo = Data::MockRepository::instance();
    for (const auto &bc : repo.baoCaoCaNhans()) {
        if (bc.maViecNho == vnId && bc.maQuanNhan == qnId) {
            const int r = m_historyTable->rowCount();
            m_historyTable->insertRow(r);
            setTextCell(m_historyTable, r, 0, QString::number(bc.lanBaoCao), Qt::AlignCenter);
            setTextCell(m_historyTable, r, 1, bc.thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
            setTextCell(m_historyTable, r, 2, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
            setTextCell(m_historyTable, r, 3, bc.lyDo);
            setTextCell(m_historyTable, r, 4, bc.noiDung);
            setTextCell(m_historyTable, r, 5, repo.tenNguoiDungTaiKhoan(bc.maNguoiNhap));
            setTextCell(m_historyTable, r, 6, bc.nhapLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        }
    }
}

void BaoCaoCaNhanPage::onNopBaoCao() {
    const QString key = activeRowStrId(m_table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) {
        showOpError(this, QStringLiteral("Chưa chọn phân công"), QStringLiteral("Vui lòng chọn quân nhân được giao việc nhỏ cần nộp báo cáo."));
        return;
    }
    BaoCaoCaNhanDialog dlg(parts[0].toInt(), parts[1].toInt(), this);
    dlg.exec();
}

} // namespace Ui
