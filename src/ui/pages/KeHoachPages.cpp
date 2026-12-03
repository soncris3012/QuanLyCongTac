#include "ui/pages/KeHoachPages.h"

#include "data/MockRepository.h"
#include "ui/dialogs/KeHoachDialogs.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QButtonGroup>
#include <QLabel>
#include <QMessageBox>
#include <QSplitter>
#include <QVBoxLayout>

namespace Ui {

// ============================================================================
// 1. KeHoachPage
// ============================================================================

KeHoachPage::KeHoachPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("KẾ HOẠCH CÔNG TÁC"));

    auto *lapBtn = makeActionButton(QStringLiteral("Lập kế hoạch"), this);
    m_suaBtn = makeActionButton(QStringLiteral("Sửa"), this);
    m_xoaBtn = makeActionButton(QStringLiteral("Xóa"), this);
    m_trinhBtn = makeActionButton(QStringLiteral("Trình hồ sơ"), this);

    shell.actionLayout->addWidget(lapBtn);
    shell.actionLayout->addWidget(m_suaBtn);
    shell.actionLayout->addWidget(m_xoaBtn);
    shell.actionLayout->addWidget(m_trinhBtn);

    m_tenFilter = new QLineEdit(this);
    m_tenFilter->setPlaceholderText(QStringLiteral("Nhập tên hoặc số kế hoạch..."));
    m_tenFilter->setMinimumWidth(190);

    m_donViFilter = new QComboBox(this);
    populateDonViCombo(m_donViFilter, true, true, false);
    m_donViFilter->setMinimumWidth(160);

    m_trangThaiFilter = new QComboBox(this);
    m_trangThaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_trangThaiFilter->addItem(QStringLiteral("Chưa trình"), QStringLiteral("Chưa trình"));
    m_trangThaiFilter->addItem(QStringLiteral("Đang trình"), QStringLiteral("Đang trình"));
    m_trangThaiFilter->addItem(QStringLiteral("Đã phê duyệt"), QStringLiteral("Đã phê duyệt"));
    m_trangThaiFilter->addItem(QStringLiteral("Từ chối"), QStringLiteral("Từ chối"));

    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Tên kế hoạch:"), this));
    shell.filterLayout->addWidget(m_tenFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị lập:"), this));
    shell.filterLayout->addWidget(m_donViFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Trạng thái:"), this));
    shell.filterLayout->addWidget(m_trangThaiFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_table = new QTableWidget(this);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Số kế hoạch"), QStringLiteral("Tên kế hoạch"),
         QStringLiteral("Đơn vị lập"), QStringLiteral("Ngày lập"), QStringLiteral("Người lập"),
         QStringLiteral("Bắt đầu"), QStringLiteral("Kết thúc"), QStringLiteral("Trạng thái hồ sơ")},
        true,
        {34, 100, 260, 145, 90, 175, 92, 92, 120},
        2);

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_table, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(lapBtn, &QPushButton::clicked, this, &KeHoachPage::onLapKeHoach);
    connect(m_suaBtn, &QPushButton::clicked, this, &KeHoachPage::onSuaKeHoach);
    connect(m_xoaBtn, &QPushButton::clicked, this, &KeHoachPage::onXoaKeHoach);
    connect(m_trinhBtn, &QPushButton::clicked, this, &KeHoachPage::onTrinhHoSo);
    connect(searchBtn, &QPushButton::clicked, this, &KeHoachPage::onSearch);
    connect(m_tenFilter, &QLineEdit::returnPressed, this, &KeHoachPage::onSearch);
    connect(m_donViFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &KeHoachPage::onSearch);
    connect(m_trangThaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &KeHoachPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &KeHoachPage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &KeHoachPage::updateActionButtons);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { onSuaKeHoach(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &KeHoachPage::refresh);

    refresh();
}

void KeHoachPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void KeHoachPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = m_tenFilter->text().trimmed();
    const int dvId = m_donViFilter->currentData().toInt();
    const QString stFilter = m_trangThaiFilter->currentData().toString();

    QList<Domain::KeHoach> filtered;
    for (const auto &kh : repo.keHoachs()) {
        if (!key.isEmpty() &&
            !kh.tenKeHoach.contains(key, Qt::CaseInsensitive) &&
            !kh.soKeHoach.contains(key, Qt::CaseInsensitive)) {
            continue;
        }
        if (dvId > 0 && kh.maDonViLap != dvId) continue;
        const auto st = repo.trangThaiHoSoCuaKeHoach(kh.maKeHoach);
        if (!stFilter.isEmpty() && st.tenTrangThaiHienThi != stFilter) continue;
        filtered.push_back(kh);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    m_table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &kh = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);

        const auto st = repo.trangThaiHoSoCuaKeHoach(kh.maKeHoach);
        QColor stColor(QStringLiteral("#334155"));
        if (st.tenTrangThaiHienThi == QStringLiteral("Đã phê duyệt")) stColor = QColor(QStringLiteral("#15803d"));
        else if (st.tenTrangThaiHienThi == QStringLiteral("Đang trình")) stColor = QColor(QStringLiteral("#b45309"));
        else if (st.tenTrangThaiHienThi == QStringLiteral("Từ chối")) stColor = QColor(QStringLiteral("#b91c1c"));

        setCheckCell(m_table, r, kh.maKeHoach);
        setTextCell(m_table, r, 1, kh.soKeHoach);
        setTextCell(m_table, r, 2, kh.tenKeHoach);
        setTextCell(m_table, r, 3, repo.tenDonViDayDu(kh.maDonViLap));
        setTextCell(m_table, r, 4, kh.nhapLuc.date().toString(QStringLiteral("dd/MM/yyyy")), Qt::AlignCenter);
        setTextCell(m_table, r, 5, repo.tenNguoiDungTaiKhoan(kh.maNguoiLap));
        setTextCell(m_table, r, 6, kh.batDau.date().toString(QStringLiteral("dd/MM/yyyy")), Qt::AlignCenter);
        setTextCell(m_table, r, 7, kh.ketThuc.date().toString(QStringLiteral("dd/MM/yyyy")), Qt::AlignCenter);
        setTextCell(m_table, r, 8, st.tenTrangThaiHienThi, Qt::AlignCenter, stColor);
    }
    adjustTableColumns(m_table, 2, true, 165);
    updateActionButtons();
}

void KeHoachPage::updateActionButtons() {
    const int id = static_cast<int>(activeRowId(m_table));
    const auto &repo = Data::MockRepository::instance();
    const bool hasRow = (id > 0);
    const bool frozen = hasRow && repo.isKeHoachFrozen(id);

    m_suaBtn->setEnabled(hasRow && !frozen);
    m_xoaBtn->setEnabled(hasRow && !frozen);
    m_trinhBtn->setEnabled(hasRow && !frozen);
}

void KeHoachPage::onLapKeHoach() {
    KeHoachDialog dlg(std::nullopt, this);
    dlg.exec();
}

void KeHoachPage::onSuaKeHoach() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn bản ghi"), QStringLiteral("Vui lòng chọn kế hoạch cần sửa."));
        return;
    }
    auto &repo = Data::MockRepository::instance();
    if (repo.isKeHoachFrozen(id)) {
        showOpError(this, QStringLiteral("Đã đóng băng"), QStringLiteral("Kế hoạch đã trình hồ sơ, không được phép sửa."));
        return;
    }
    if (const auto *kh = repo.findKeHoach(id)) {
        KeHoachDialog dlg(*kh, this);
        dlg.exec();
    }
}

void KeHoachPage::onXoaKeHoach() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn bản ghi"), QStringLiteral("Vui lòng chọn kế hoạch cần xóa."));
        return;
    }
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Bạn có chắc muốn xóa kế hoạch đã chọn?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaKeHoach(id);
    if (!res.ok) showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

void KeHoachPage::onTrinhHoSo() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn kế hoạch"), QStringLiteral("Vui lòng chọn kế hoạch để trình hồ sơ."));
        return;
    }
    auto &repo = Data::MockRepository::instance();
    if (repo.isKeHoachFrozen(id)) {
        showOpError(this, QStringLiteral("Đã trình"), QStringLiteral("Kế hoạch này đã trình hồ sơ trước đó."));
        return;
    }
    if (repo.congViecsCuaKeHoach(id).isEmpty()) {
        showOpError(this, QStringLiteral("Không thể trình hồ sơ"), QStringLiteral("Kế hoạch chưa có công việc nào để trình duyệt."));
        return;
    }
    TrinhHoSoDialog dlg(id, std::nullopt, this);
    dlg.exec();
}

// ============================================================================
// 2. CongViecPage
// ============================================================================

CongViecPage::CongViecPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("CÔNG VIỆC"));

    auto *themBtn = makeActionButton(QStringLiteral("Thêm công việc"), this);
    m_suaBtn = makeActionButton(QStringLiteral("Sửa"), this);
    m_xoaBtn = makeActionButton(QStringLiteral("Xóa"), this);
    m_phanCongBtn = makeActionButton(QStringLiteral("Phân công"), this);
    m_trinhBtn = makeActionButton(QStringLiteral("Trình hồ sơ"), this);
    auto *csvBtn = makeActionButton(QStringLiteral("Xuất CSV"), this);

    shell.actionLayout->addWidget(themBtn);
    shell.actionLayout->addWidget(m_suaBtn);
    shell.actionLayout->addWidget(m_xoaBtn);
    shell.actionLayout->addWidget(m_phanCongBtn);
    shell.actionLayout->addWidget(m_trinhBtn);
    shell.actionLayout->addWidget(csvBtn);

    m_keHoachFilter = new QComboBox(this);
    m_keHoachFilter->setMinimumWidth(220);

    m_loaiAllRadio = new QRadioButton(QStringLiteral("Tất cả"), this);
    m_loaiKeHoachRadio = new QRadioButton(QStringLiteral("Kế hoạch"), this);
    m_loaiThuongXuyenRadio = new QRadioButton(QStringLiteral("Thường xuyên"), this);
    m_loaiDotXuatRadio = new QRadioButton(QStringLiteral("Đột xuất"), this);
    m_loaiAllRadio->setChecked(true);

    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Kế hoạch:"), this));
    shell.filterLayout->addWidget(m_keHoachFilter);
    shell.filterLayout->addSpacing(8);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Loại công việc:"), this));
    shell.filterLayout->addWidget(m_loaiAllRadio);
    shell.filterLayout->addWidget(m_loaiKeHoachRadio);
    shell.filterLayout->addWidget(m_loaiThuongXuyenRadio);
    shell.filterLayout->addWidget(m_loaiDotXuatRadio);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    // Splitter doc: tren la bang chinh + pagination, duoi la 4 tab chi tiet
    auto *splitter = new QSplitter(Qt::Vertical, this);
    auto *topPane = new QWidget(splitter);
    auto *topLay = new QVBoxLayout(topPane);
    topLay->setContentsMargins(0, 0, 0, 0);
    topLay->setSpacing(0);

    m_table = new QTableWidget(topPane);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Số công việc"), QStringLiteral("Tên công việc"),
         QStringLiteral("Loại"), QStringLiteral("Đơn vị quản lý"), QStringLiteral("Bắt đầu"),
         QStringLiteral("Kết thúc"), QStringLiteral("Chế độ đánh giá")},
        true,
        {34, 110, 240, 105, 165, 118, 118, 115},
        2);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    m_detailTabs = new QTabWidget(splitter);
    m_pcdvTable = new QTableWidget(m_detailTabs);
    setupDataTable(m_pcdvTable,
                   {QStringLiteral("Đơn vị nhận"), QStringLiteral("Vai trò"), QStringLiteral("Đơn vị giao"),
                    QStringLiteral("Người phụ trách"), QStringLiteral("Nội dung phân việc"), QStringLiteral("Thời điểm giao")},
                   false, {160, 90, 150, 160, 280, 125}, 4);

    m_viecNhoTable = new QTableWidget(m_detailTabs);
    setupDataTable(m_viecNhoTable,
                   {QStringLiteral("Mã"), QStringLiteral("Đơn vị chia việc"), QStringLiteral("Tên việc nhỏ"),
                    QStringLiteral("Việc nhỏ cha"), QStringLiteral("Bắt đầu"), QStringLiteral("Kết thúc"),
                    QStringLiteral("Cá nhân thực hiện")},
                   false, {55, 145, 200, 150, 115, 115, 220}, 6);

    m_baoCaoTable = new QTableWidget(m_detailTabs);
    setupDataTable(m_baoCaoTable,
                   {QStringLiteral("Đơn vị báo cáo"), QStringLiteral("Lần"), QStringLiteral("Thời điểm thực tế"),
                    QStringLiteral("Kết quả"), QStringLiteral("Lý do"), QStringLiteral("Nội dung báo cáo"),
                    QStringLiteral("Đánh giá")},
                   false, {145, 45, 120, 115, 140, 240, 140}, 5);

    m_duyetTable = new QTableWidget(m_detailTabs);
    setupDataTable(m_duyetTable,
                   {QStringLiteral("Bước"), QStringLiteral("Đơn vị xử lý"), QStringLiteral("Người xử lý"),
                    QStringLiteral("Hành động"), QStringLiteral("Đơn vị nhận"), QStringLiteral("Thời điểm"),
                    QStringLiteral("Ý kiến")},
                   false, {50, 145, 165, 115, 140, 120, 240}, 6);

    m_detailTabs->addTab(m_pcdvTable, QStringLiteral("Phân công đơn vị"));
    m_detailTabs->addTab(m_viecNhoTable, QStringLiteral("Việc nhỏ"));
    m_detailTabs->addTab(m_baoCaoTable, QStringLiteral("Báo cáo tập thể"));
    m_detailTabs->addTab(m_duyetTable, QStringLiteral("Lịch sử duyệt"));

    splitter->addWidget(topPane);
    splitter->addWidget(m_detailTabs);
    splitter->setStretchFactor(0, 7);
    splitter->setStretchFactor(1, 4);
    splitter->setSizes({430, 220});

    shell.bodyLayout->addWidget(splitter, 1);

    connect(themBtn, &QPushButton::clicked, this, &CongViecPage::onThemCongViec);
    connect(m_suaBtn, &QPushButton::clicked, this, &CongViecPage::onSuaCongViec);
    connect(m_xoaBtn, &QPushButton::clicked, this, &CongViecPage::onXoaCongViec);
    connect(m_phanCongBtn, &QPushButton::clicked, this, &CongViecPage::onPhanCong);
    connect(m_trinhBtn, &QPushButton::clicked, this, &CongViecPage::onTrinhHoSo);
    connect(csvBtn, &QPushButton::clicked, this, &CongViecPage::onXuatCsv);
    connect(searchBtn, &QPushButton::clicked, this, &CongViecPage::onSearch);
    connect(m_keHoachFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CongViecPage::onSearch);
    for (auto *rb : {m_loaiAllRadio, m_loaiKeHoachRadio, m_loaiThuongXuyenRadio, m_loaiDotXuatRadio}) {
        connect(rb, &QRadioButton::toggled, this, [this](bool checked) {
            if (checked) onSearch();
        });
    }
    connect(m_pagination, &PaginationBar::paginationChanged, this, &CongViecPage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, [this]() {
        updateActionButtons();
        refreshDetailTabs();
    });
    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { onSuaCongViec(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &CongViecPage::refresh);

    refresh();
}

void CongViecPage::reloadKeHoachFilter() {
    const int prev = m_keHoachFilter->currentData().toInt();
    m_keHoachFilter->blockSignals(true);
    m_keHoachFilter->clear();
    m_keHoachFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &kh : Data::MockRepository::instance().keHoachs()) {
        m_keHoachFilter->addItem(QStringLiteral("%1 - %2").arg(kh.soKeHoach, kh.tenKeHoach), kh.maKeHoach);
    }
    if (prev > 0) {
        const int idx = m_keHoachFilter->findData(prev);
        if (idx >= 0) m_keHoachFilter->setCurrentIndex(idx);
    }
    m_keHoachFilter->blockSignals(false);
}

void CongViecPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void CongViecPage::refresh() {
    reloadKeHoachFilter();
    const auto &repo = Data::MockRepository::instance();
    const int khId = m_keHoachFilter->currentData().toInt();

    QString loaiFilter;
    if (m_loaiKeHoachRadio->isChecked()) loaiFilter = QStringLiteral("KEHOACH");
    else if (m_loaiThuongXuyenRadio->isChecked()) loaiFilter = QStringLiteral("THUONGXUYEN");
    else if (m_loaiDotXuatRadio->isChecked()) loaiFilter = QStringLiteral("DOTXUAT");

    QList<Domain::CongViec> filtered;
    for (const auto &cv : repo.congViecs()) {
        if (khId > 0 && (!cv.maKeHoach.has_value() || *cv.maKeHoach != khId)) continue;
        if (!loaiFilter.isEmpty() && cv.loai != loaiFilter) continue;
        filtered.push_back(cv);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const int prevSelected = static_cast<int>(activeRowId(m_table));
    m_table->setRowCount(0);
    int restoreRow = -1;

    for (int i = start; i < end; ++i) {
        const auto &cv = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        if (cv.maCongViec == prevSelected) restoreRow = r;

        setCheckCell(m_table, r, cv.maCongViec);
        setTextCell(m_table, r, 1, cv.soCongViec);
        setTextCell(m_table, r, 2, cv.tenCongViec);
        setTextCell(m_table, r, 3, Domain::formatLoaiCongViec(cv.loai), Qt::AlignCenter);
        setTextCell(m_table, r, 4, repo.tenDonViDayDu(cv.maDonViQuanLy));
        setTextCell(m_table, r, 5, cv.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 6, cv.ketThuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 7, Domain::formatCheDoDanhGia(cv.cheDoDanhGia), Qt::AlignCenter);
    }

    adjustTableColumns(m_table, 2, true, 165);

    if (restoreRow >= 0) {
        m_table->selectRow(restoreRow);
    } else if (m_table->rowCount() > 0) {
        m_table->selectRow(0);
    }

    updateActionButtons();
    refreshDetailTabs();
}

void CongViecPage::updateActionButtons() {
    const int cvId = static_cast<int>(activeRowId(m_table));
    const auto &repo = Data::MockRepository::instance();
    const auto *cv = repo.findCongViec(cvId);
    const bool hasRow = (cv != nullptr);
    const bool frozen = hasRow && repo.isCongViecFrozen(cvId);
    const bool isDotXuat = hasRow && cv->loai == QStringLiteral("DOTXUAT");

    m_suaBtn->setEnabled(hasRow && !frozen);
    m_xoaBtn->setEnabled(hasRow && !frozen);
    m_phanCongBtn->setEnabled(hasRow && repo.isCongViecDuocPhanCong(cvId));
    m_trinhBtn->setEnabled(hasRow && isDotXuat && !frozen);
}

void CongViecPage::refreshDetailTabs() {
    m_pcdvTable->setRowCount(0);
    m_viecNhoTable->setRowCount(0);
    m_baoCaoTable->setRowCount(0);
    m_duyetTable->setRowCount(0);

    const int cvId = static_cast<int>(activeRowId(m_table));
    if (cvId <= 0) return;
    const auto &repo = Data::MockRepository::instance();

    // Tab 1: Phan cong don vi
    for (const auto &pc : repo.phanCongCuaCongViec(cvId)) {
        const int r = m_pcdvTable->rowCount();
        m_pcdvTable->insertRow(r);
        QString phuTrach = QStringLiteral("--");
        if (pc.maNguoiPhuTrach.has_value()) {
            if (const auto *qn = repo.findQuanNhan(*pc.maNguoiPhuTrach)) phuTrach = qn->hoTen;
        }
        setTextCell(m_pcdvTable, r, 0, repo.tenDonViDayDu(pc.maDonVi));
        setTextCell(m_pcdvTable, r, 1, Domain::formatVaiTro(pc.vaiTro), Qt::AlignCenter);
        setTextCell(m_pcdvTable, r, 2, pc.maDonViGiao.has_value() ? repo.tenDonViDayDu(*pc.maDonViGiao) : QStringLiteral("--"));
        setTextCell(m_pcdvTable, r, 3, phuTrach);
        setTextCell(m_pcdvTable, r, 4, pc.noiDungPhanViec);
        setTextCell(m_pcdvTable, r, 5, pc.giaoLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }

    // Tab 2: Viec nho
    for (const auto &vn : repo.viecNhoCuaCongViec(cvId)) {
        const int r = m_viecNhoTable->rowCount();
        m_viecNhoTable->insertRow(r);
        QString chaTen = QStringLiteral("--");
        if (vn.maViecNhoCha.has_value()) {
            if (const auto *cha = repo.findViecNho(*vn.maViecNhoCha)) chaTen = cha->tenViecNho;
        }
        QStringList assignees;
        for (const auto &p : repo.caNhanCuaViecNho(vn.maViecNho)) {
            if (const auto *qn = repo.findQuanNhan(p.maQuanNhan)) {
                assignees << QStringLiteral("%1 (%2)").arg(qn->hoTen, qn->soHieu);
            }
        }
        setTextCell(m_viecNhoTable, r, 0, QString::number(vn.maViecNho), Qt::AlignCenter);
        setTextCell(m_viecNhoTable, r, 1, repo.tenDonViDayDu(vn.maDonVi));
        setTextCell(m_viecNhoTable, r, 2, vn.tenViecNho);
        setTextCell(m_viecNhoTable, r, 3, chaTen);
        setTextCell(m_viecNhoTable, r, 4, vn.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_viecNhoTable, r, 5, vn.ketThuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_viecNhoTable, r, 6, assignees.isEmpty() ? QStringLiteral("Chưa giao cá nhân") : assignees.join(QStringLiteral(", ")));
    }

    // Tab 3: Bao cao tap the
    for (const auto &bc : repo.baoCaoCuaCongViec(cvId)) {
        const int r = m_baoCaoTable->rowCount();
        m_baoCaoTable->insertRow(r);
        QString dgText = QStringLiteral("Chưa đánh giá");
        if (const auto *dg = repo.danhGiaTapTheMoiNhat(bc.maBaoCao)) {
            if (dg->hoanThanh) {
                const auto *muc = dg->maMuc.has_value() ? repo.findMucDanhGia(*dg->maMuc) : nullptr;
                dgText = muc ? QStringLiteral("Hoàn thành (%1)").arg(muc->tenMuc) : QStringLiteral("Hoàn thành");
            } else {
                dgText = QStringLiteral("Không hoàn thành");
            }
        }
        setTextCell(m_baoCaoTable, r, 0, repo.tenDonViDayDu(bc.maDonVi));
        setTextCell(m_baoCaoTable, r, 1, QString::number(bc.lanBaoCao), Qt::AlignCenter);
        setTextCell(m_baoCaoTable, r, 2, bc.thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_baoCaoTable, r, 3, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
        setTextCell(m_baoCaoTable, r, 4, bc.lyDo);
        setTextCell(m_baoCaoTable, r, 5, bc.noiDung);
        setTextCell(m_baoCaoTable, r, 6, dgText);
    }

    // Tab 4: Lich su duyet
    if (const auto *hs = repo.findEffectiveHoSoForCongViec(cvId)) {
        for (const auto &ls : repo.lichSuCuaHoSo(hs->maHoSo)) {
            const int r = m_duyetTable->rowCount();
            m_duyetTable->insertRow(r);
            setTextCell(m_duyetTable, r, 0, QString::number(ls.soBuoc), Qt::AlignCenter);
            setTextCell(m_duyetTable, r, 1, repo.tenDonViDayDu(ls.maDonViXuLy));
            setTextCell(m_duyetTable, r, 2, repo.tenNguoiDungTaiKhoan(ls.maNguoiXuLy));
            setTextCell(m_duyetTable, r, 3, Domain::formatHanhDongDuyet(ls.hanhDong), Qt::AlignCenter);
            setTextCell(m_duyetTable, r, 4, ls.maDonViNhan.has_value() ? repo.tenDonViDayDu(*ls.maDonViNhan) : QStringLiteral("--"));
            setTextCell(m_duyetTable, r, 5, ls.thoiDiem.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
            setTextCell(m_duyetTable, r, 6, ls.yKien);
        }
    }
    adjustTableColumns(m_pcdvTable, 4, false, 160);
    adjustTableColumns(m_viecNhoTable, 6, false, 180);
    adjustTableColumns(m_baoCaoTable, 5, false, 150);
    adjustTableColumns(m_duyetTable, 6, false, 160);
}

void CongViecPage::onThemCongViec() {
    const int khVal = m_keHoachFilter->currentData().toInt();
    std::optional<int> defKh = khVal > 0 ? std::optional<int>(khVal) : std::nullopt;
    CongViecDialog dlg(std::nullopt, defKh, this);
    dlg.exec();
}

void CongViecPage::onSuaCongViec() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn công việc"), QStringLiteral("Vui lòng chọn công việc cần sửa."));
        return;
    }
    auto &repo = Data::MockRepository::instance();
    if (repo.isCongViecFrozen(id)) {
        showOpError(this, QStringLiteral("Đã đóng băng"), QStringLiteral("Công việc thuộc nội dung đã trình hồ sơ, không được phép sửa."));
        return;
    }
    if (const auto *cv = repo.findCongViec(id)) {
        CongViecDialog dlg(*cv, std::nullopt, this);
        dlg.exec();
    }
}

void CongViecPage::onXoaCongViec() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) return;
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Bạn có chắc muốn xóa công việc đã chọn?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaCongViec(id);
    if (!res.ok) showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

void CongViecPage::onPhanCong() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn công việc"), QStringLiteral("Vui lòng chọn công việc cần phân công."));
        return;
    }
    if (!Data::MockRepository::instance().isCongViecDuocPhanCong(id)) {
        showOpError(this, QStringLiteral("Chưa đủ điều kiện"), QStringLiteral("Chỉ được phân công công việc đã được phê duyệt hoặc lịch thường xuyên đang hoạt động."));
        return;
    }
    PhanCongDonViDialog dlg(id, std::nullopt, this);
    dlg.exec();
}

void CongViecPage::onTrinhHoSo() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn công việc"), QStringLiteral("Vui lòng chọn công việc đột xuất cần trình hồ sơ."));
        return;
    }
    const auto &repo = Data::MockRepository::instance();
    const auto *cv = repo.findCongViec(id);
    if (!cv || cv->loai != QStringLiteral("DOTXUAT")) {
        showOpError(this, QStringLiteral("Không hợp lệ"), QStringLiteral("Chỉ công việc loại Đột xuất mới được trình hồ sơ độc lập."));
        return;
    }
    if (repo.isCongViecFrozen(id)) {
        showOpError(this, QStringLiteral("Đã trình"), QStringLiteral("Công việc này đã được trình hồ sơ trước đó."));
        return;
    }
    TrinhHoSoDialog dlg(std::nullopt, id, this);
    dlg.exec();
}

void CongViecPage::onXuatCsv() {
    exportTableToCsv(this, m_table, QStringLiteral("DanhSachCongViec.csv"), true);
}

// ============================================================================
// 3. MauCongViecPage
// ============================================================================

MauCongViecPage::MauCongViecPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("MẪU CÔNG VIỆC"));

    auto *themBtn = makeActionButton(QStringLiteral("Thêm mẫu"), this);
    auto *suaBtn = makeActionButton(QStringLiteral("Sửa"), this);
    auto *xoaBtn = makeActionButton(QStringLiteral("Xóa"), this);
    shell.actionLayout->addWidget(themBtn);
    shell.actionLayout->addWidget(suaBtn);
    shell.actionLayout->addWidget(xoaBtn);

    m_tenFilter = new QLineEdit(this);
    m_tenFilter->setPlaceholderText(QStringLiteral("Nhập tên hoặc nội dung mẫu..."));
    m_tenFilter->setMinimumWidth(210);

    m_cheDoFilter = new QComboBox(this);
    m_cheDoFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_cheDoFilter->addItem(QStringLiteral("Xác nhận"), QStringLiteral("XACNHAN"));
    m_cheDoFilter->addItem(QStringLiteral("Chất lượng"), QStringLiteral("CHATLUONG"));

    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Tên mẫu:"), this));
    shell.filterLayout->addWidget(m_tenFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Chế độ đánh giá:"), this));
    shell.filterLayout->addWidget(m_cheDoFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_table = new QTableWidget(this);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Mã mẫu"), QStringLiteral("Tên mẫu"),
         QStringLiteral("Nội dung mẫu"), QStringLiteral("Chế độ đánh giá")},
        true,
        {34, 95, 220, 480, 140},
        3);

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_table, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(themBtn, &QPushButton::clicked, this, &MauCongViecPage::onThemMau);
    connect(suaBtn, &QPushButton::clicked, this, &MauCongViecPage::onSuaMau);
    connect(xoaBtn, &QPushButton::clicked, this, &MauCongViecPage::onXoaMau);
    connect(searchBtn, &QPushButton::clicked, this, &MauCongViecPage::onSearch);
    connect(m_tenFilter, &QLineEdit::returnPressed, this, &MauCongViecPage::onSearch);
    connect(m_cheDoFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MauCongViecPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &MauCongViecPage::refresh);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { onSuaMau(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &MauCongViecPage::refresh);

    refresh();
}

void MauCongViecPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void MauCongViecPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = m_tenFilter->text().trimmed();
    const QString cheDo = m_cheDoFilter->currentData().toString();

    QList<Domain::MauCongViec> filtered;
    for (const auto &m : repo.mauCongViecs()) {
        if (!key.isEmpty() && !m.tenMau.contains(key, Qt::CaseInsensitive) && !m.noiDungMau.contains(key, Qt::CaseInsensitive)) {
            continue;
        }
        if (!cheDo.isEmpty() && m.cheDoDanhGia != cheDo) continue;
        filtered.push_back(m);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    m_table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &m = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);

        const QString code = QStringLiteral("MCV-%1").arg(m.maMau, 3, 10, QLatin1Char('0'));
        const QColor modeColor = (m.cheDoDanhGia == QStringLiteral("CHATLUONG"))
            ? QColor(QStringLiteral("#0d3273"))
            : QColor(QStringLiteral("#166534"));

        setCheckCell(m_table, r, m.maMau);
        setTextCell(m_table, r, 1, code, Qt::AlignCenter);
        setTextCell(m_table, r, 2, m.tenMau);
        setTextCell(m_table, r, 3, m.noiDungMau);
        setTextCell(m_table, r, 4, Domain::formatCheDoDanhGia(m.cheDoDanhGia), Qt::AlignCenter, modeColor);
    }
    adjustTableColumns(m_table, 3, true, 210);
}

void MauCongViecPage::onThemMau() {
    MauCongViecDialog dlg(std::nullopt, this);
    dlg.exec();
}

void MauCongViecPage::onSuaMau() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn mẫu"), QStringLiteral("Vui lòng chọn mẫu công việc cần sửa."));
        return;
    }
    if (const auto *m = Data::MockRepository::instance().findMauCongViec(id)) {
        MauCongViecDialog dlg(*m, this);
        dlg.exec();
    }
}

void MauCongViecPage::onXoaMau() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) return;
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Bạn có chắc muốn xóa mẫu công việc này?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaMauCongViec(id);
    if (!res.ok) showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

// ============================================================================
// 4. LichDinhKyPage
// ============================================================================

LichDinhKyPage::LichDinhKyPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("LỊCH ĐỊNH KỲ"));

    auto *themBtn = makeActionButton(QStringLiteral("Thêm lịch"), this);
    auto *suaBtn = makeActionButton(QStringLiteral("Sửa"), this);
    auto *toggleBtn = makeActionButton(QStringLiteral("Bật/Ngừng"), this);
    auto *sinhBtn = makeActionButton(QStringLiteral("Sinh công việc"), this);

    shell.actionLayout->addWidget(themBtn);
    shell.actionLayout->addWidget(suaBtn);
    shell.actionLayout->addWidget(toggleBtn);
    shell.actionLayout->addWidget(sinhBtn);

    m_donViFilter = new QComboBox(this);
    populateDonViCombo(m_donViFilter, true, false, false);
    m_donViFilter->setMinimumWidth(190);

    m_hoatDongFilter = new QComboBox(this);
    m_hoatDongFilter->addItem(QStringLiteral("-- Tất cả --"), -1);
    m_hoatDongFilter->addItem(QStringLiteral("Đang hoạt động"), 1);
    m_hoatDongFilter->addItem(QStringLiteral("Ngừng hoạt động"), 0);

    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị:"), this));
    shell.filterLayout->addWidget(m_donViFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Hoạt động:"), this));
    shell.filterLayout->addWidget(m_hoatDongFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_table = new QTableWidget(this);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Mã lịch"), QStringLiteral("Tên mẫu"), QStringLiteral("Đơn vị"),
         QStringLiteral("Thứ"), QStringLiteral("Giờ bắt đầu"), QStringLiteral("Giờ kết thúc"),
         QStringLiteral("Từ ngày"), QStringLiteral("Đến ngày"), QStringLiteral("Hoạt động")},
        true,
        {34, 80, 195, 165, 85, 90, 90, 95, 100, 120},
        2);

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_table, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(themBtn, &QPushButton::clicked, this, &LichDinhKyPage::onThemLich);
    connect(suaBtn, &QPushButton::clicked, this, &LichDinhKyPage::onSuaLich);
    connect(toggleBtn, &QPushButton::clicked, this, &LichDinhKyPage::onDaoTrangThai);
    connect(sinhBtn, &QPushButton::clicked, this, &LichDinhKyPage::onSinhCongViec);
    connect(searchBtn, &QPushButton::clicked, this, &LichDinhKyPage::onSearch);
    connect(m_donViFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LichDinhKyPage::onSearch);
    connect(m_hoatDongFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LichDinhKyPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &LichDinhKyPage::refresh);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { onSuaLich(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &LichDinhKyPage::refresh);

    refresh();
}

void LichDinhKyPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void LichDinhKyPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int dvId = m_donViFilter->currentData().toInt();
    const int hdFilter = m_hoatDongFilter->currentData().toInt();

    QList<Domain::LichDinhKy> filtered;
    for (const auto &l : repo.lichDinhKys()) {
        if (dvId > 0 && l.maDonVi != dvId) continue;
        if (hdFilter == 1 && !l.hoatDong) continue;
        if (hdFilter == 0 && l.hoatDong) continue;
        filtered.push_back(l);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    m_table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &l = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);

        const auto *mau = repo.findMauCongViec(l.maMau);
        const QString code = QStringLiteral("LĐK-%1").arg(l.maLich, 3, 10, QLatin1Char('0'));

        setCheckCell(m_table, r, l.maLich);
        setTextCell(m_table, r, 1, code, Qt::AlignCenter);
        setTextCell(m_table, r, 2, mau ? mau->tenMau : QString());
        setTextCell(m_table, r, 3, repo.tenDonViDayDu(l.maDonVi));
        setTextCell(m_table, r, 4, Domain::formatThuTrongTuan(l.thuTrongTuan), Qt::AlignCenter);
        setTextCell(m_table, r, 5, l.gioBatDau.toString(QStringLiteral("HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 6, l.gioKetThuc.toString(QStringLiteral("HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 7, l.tuNgay.toString(QStringLiteral("dd/MM/yyyy")), Qt::AlignCenter);
        setTextCell(m_table, r, 8, l.denNgay.has_value() ? l.denNgay->toString(QStringLiteral("dd/MM/yyyy")) : QStringLiteral("Không giới hạn"), Qt::AlignCenter);
        setTextCell(m_table, r, 9, l.hoatDong ? QStringLiteral("Đang hoạt động") : QStringLiteral("Ngừng hoạt động"),
                    Qt::AlignCenter, l.hoatDong ? QColor(QStringLiteral("#15803d")) : QColor(QStringLiteral("#b91c1c")));
    }
    adjustTableColumns(m_table, 2, true, 170);
}

void LichDinhKyPage::onThemLich() {
    LichDinhKyDialog dlg(std::nullopt, this);
    dlg.exec();
}

void LichDinhKyPage::onSuaLich() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn lịch"), QStringLiteral("Vui lòng chọn lịch định kỳ cần sửa."));
        return;
    }
    if (const auto *l = Data::MockRepository::instance().findLichDinhKy(id)) {
        LichDinhKyDialog dlg(*l, this);
        dlg.exec();
    }
}

void LichDinhKyPage::onDaoTrangThai() {
    const int id = static_cast<int>(activeRowId(m_table));
    if (id <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn lịch"), QStringLiteral("Vui lòng chọn lịch định kỳ."));
        return;
    }
    const auto res = Data::MockRepository::instance().daoTrangThaiLichDinhKy(id);
    if (!res.ok) showOpError(this, QStringLiteral("Không thể đổi trạng thái"), res.message);
}

void LichDinhKyPage::onSinhCongViec() {
    SinhLichDialog dlg(this);
    dlg.exec();
}

} // namespace Ui
