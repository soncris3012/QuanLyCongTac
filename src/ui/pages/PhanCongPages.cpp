#include "ui/pages/PhanCongPages.h"

#include "data/MockRepository.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QLabel>
#include <QMessageBox>
#include <QSplitter>
#include <QTabWidget>
#include <QVBoxLayout>

namespace Ui {

// ============================================================================
// PhanCongDonViPage
// ============================================================================

PhanCongDonViPage::PhanCongDonViPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("PHÂN CÔNG ĐƠN VỊ"));

    auto *themBtn = makeActionButton(QStringLiteral("Phân công đơn vị"), this);
    auto *suaBtn = makeActionButton(QStringLiteral("Sửa nội dung"), this);
    auto *xoaBtn = makeActionButton(QStringLiteral("Xóa phân công"), this);
    shell.actionLayout->addWidget(themBtn);
    shell.actionLayout->addWidget(suaBtn);
    shell.actionLayout->addWidget(xoaBtn);

    m_cvFilter = new QComboBox(this);
    m_cvFilter->setMinimumWidth(210);
    m_dvFilter = new QComboBox(this);
    populateDonViCombo(m_dvFilter, true, false, false);
    m_vaiTroFilter = new QComboBox(this);
    m_vaiTroFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_vaiTroFilter->addItem(QStringLiteral("Chủ trì"), QStringLiteral("CHUTRI"));
    m_vaiTroFilter->addItem(QStringLiteral("Phối hợp"), QStringLiteral("PHOIHOP"));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Công việc:"), this));
    shell.filterLayout->addWidget(m_cvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị nhận:"), this));
    shell.filterLayout->addWidget(m_dvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Vai trò:"), this));
    shell.filterLayout->addWidget(m_vaiTroFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_table = new QTableWidget(this);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Số công việc"), QStringLiteral("Tên công việc"),
         QStringLiteral("Đơn vị nhận"), QStringLiteral("Vai trò"), QStringLiteral("Đơn vị giao"),
         QStringLiteral("Người phụ trách"), QStringLiteral("Nội dung phân việc"), QStringLiteral("Thời điểm giao")},
        true, {34, 95, 190, 145, 80, 140, 145, 250, 120}, 7);

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_table, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(themBtn, &QPushButton::clicked, this, &PhanCongDonViPage::onThem);
    connect(suaBtn, &QPushButton::clicked, this, &PhanCongDonViPage::onSua);
    connect(xoaBtn, &QPushButton::clicked, this, &PhanCongDonViPage::onXoa);
    connect(searchBtn, &QPushButton::clicked, this, &PhanCongDonViPage::onSearch);
    connect(m_cvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PhanCongDonViPage::onSearch);
    connect(m_dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PhanCongDonViPage::onSearch);
    connect(m_vaiTroFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PhanCongDonViPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &PhanCongDonViPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &PhanCongDonViPage::refresh);

    refresh();
}

void PhanCongDonViPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void PhanCongDonViPage::refresh() {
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
    const QString vt = m_vaiTroFilter->currentData().toString();

    QList<Domain::PhanCongDonVi> filtered;
    for (const auto &pc : repo.phanCongDonVis()) {
        if (cvId > 0 && pc.maCongViec != cvId) continue;
        if (dvId > 0 && pc.maDonVi != dvId) continue;
        if (!vt.isEmpty() && pc.vaiTro != vt) continue;
        filtered.push_back(pc);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    m_table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &pc = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);

        const auto *cv = repo.findCongViec(pc.maCongViec);
        QString phuTrach = QStringLiteral("--");
        if (pc.maNguoiPhuTrach.has_value()) {
            if (const auto *qn = repo.findQuanNhan(*pc.maNguoiPhuTrach)) phuTrach = qn->hoTen;
        }
        const QString key = QStringLiteral("%1:%2").arg(pc.maCongViec).arg(pc.maDonVi);
        setCheckCell(m_table, r, r + 1, key);
        setTextCell(m_table, r, 1, cv ? cv->soCongViec : QString());
        setTextCell(m_table, r, 2, cv ? cv->tenCongViec : QString());
        setTextCell(m_table, r, 3, repo.tenDonViDayDu(pc.maDonVi));
        setTextCell(m_table, r, 4, Domain::formatVaiTro(pc.vaiTro), Qt::AlignCenter,
                    pc.vaiTro == QStringLiteral("CHUTRI") ? QColor(QStringLiteral("#0d3273")) : QColor(QStringLiteral("#334155")));
        setTextCell(m_table, r, 5, pc.maDonViGiao.has_value() ? repo.tenDonViDayDu(*pc.maDonViGiao) : QStringLiteral("--"));
        setTextCell(m_table, r, 6, phuTrach);
        setTextCell(m_table, r, 7, pc.noiDungPhanViec);
        setTextCell(m_table, r, 8, pc.giaoLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }
    adjustTableColumns(m_table, 7, true, 165);
}

void PhanCongDonViPage::onThem() {
    PhanCongDonViDialog dlg(m_cvFilter->currentData().toInt(), std::nullopt, this);
    dlg.exec();
}

void PhanCongDonViPage::onSua() {
    const QString key = activeRowStrId(m_table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) {
        showOpError(this, QStringLiteral("Chưa chọn phân công"), QStringLiteral("Vui lòng chọn dòng phân công đơn vị cần sửa."));
        return;
    }
    const int cvId = parts[0].toInt();
    const int dvId = parts[1].toInt();
    for (const auto &pc : Data::MockRepository::instance().phanCongDonVis()) {
        if (pc.maCongViec == cvId && pc.maDonVi == dvId) {
            PhanCongDonViDialog dlg(cvId, pc, this);
            dlg.exec();
            return;
        }
    }
}

void PhanCongDonViPage::onXoa() {
    const QString key = activeRowStrId(m_table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) return;
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Xóa phân công đơn vị đã chọn?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaPhanCongDonVi(parts[0].toInt(), parts[1].toInt());
    if (!res.ok) showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

// ============================================================================
// ViecNhoCaNhanPage
// ============================================================================

ViecNhoCaNhanPage::ViecNhoCaNhanPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("VIỆC NHỎ & PHÂN CÔNG CÁ NHÂN"));

    auto *chiaBtn = makeActionButton(QStringLiteral("Chia việc nhỏ"), this);
    auto *giaoBtn = makeActionButton(QStringLiteral("Giao cá nhân"), this);
    auto *goBtn = makeActionButton(QStringLiteral("Gỡ cá nhân"), this);
    shell.actionLayout->addWidget(chiaBtn);
    shell.actionLayout->addWidget(giaoBtn);
    shell.actionLayout->addWidget(goBtn);

    m_cvFilter = new QComboBox(this);
    m_cvFilter->setMinimumWidth(200);
    m_dvFilter = new QComboBox(this);
    populateDonViCombo(m_dvFilter, true, false, false);
    m_tenFilter = new QLineEdit(this);
    m_tenFilter->setPlaceholderText(QStringLiteral("Tìm tên việc nhỏ..."));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Công việc:"), this));
    shell.filterLayout->addWidget(m_cvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị:"), this));
    shell.filterLayout->addWidget(m_dvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Tên việc nhỏ:"), this));
    shell.filterLayout->addWidget(m_tenFilter);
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
        {QString(), QStringLiteral("Mã"), QStringLiteral("Công việc gốc"),
         QStringLiteral("Đơn vị chia việc"), QStringLiteral("Tên việc nhỏ"), QStringLiteral("Việc nhỏ cha"),
         QStringLiteral("Bắt đầu"), QStringLiteral("Kết thúc"), QStringLiteral("Số cá nhân")},
        true, {34, 55, 195, 145, 220, 150, 118, 118, 90}, 4);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    auto *tabs = new QTabWidget(splitter);
    m_assigneeTable = new QTableWidget(tabs);
    setupDataTable(
        m_assigneeTable,
        {QString(), QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"),
         QStringLiteral("Cấp bậc"), QStringLiteral("Chức vụ"), QStringLiteral("Đơn vị"),
         QStringLiteral("Thời điểm giao"), QStringLiteral("Cảnh báo lịch")},
        true, {34, 85, 195, 110, 110, 165, 120, 220}, 7);
    tabs->addTab(m_assigneeTable, QStringLiteral("Quân nhân được phân công thực hiện"));

    splitter->addWidget(topPane);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    shell.bodyLayout->addWidget(splitter, 1);

    connect(chiaBtn, &QPushButton::clicked, this, &ViecNhoCaNhanPage::onChiaViecNho);
    connect(giaoBtn, &QPushButton::clicked, this, &ViecNhoCaNhanPage::onGiaoCaNhan);
    connect(goBtn, &QPushButton::clicked, this, &ViecNhoCaNhanPage::onGoCaNhan);
    connect(searchBtn, &QPushButton::clicked, this, &ViecNhoCaNhanPage::onSearch);
    connect(m_tenFilter, &QLineEdit::returnPressed, this, &ViecNhoCaNhanPage::onSearch);
    connect(m_cvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViecNhoCaNhanPage::onSearch);
    connect(m_dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViecNhoCaNhanPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &ViecNhoCaNhanPage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &ViecNhoCaNhanPage::refreshAssignees);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &ViecNhoCaNhanPage::refresh);

    refresh();
}

void ViecNhoCaNhanPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void ViecNhoCaNhanPage::refresh() {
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
    const QString key = m_tenFilter->text().trimmed();

    QList<Domain::ViecNho> filtered;
    for (const auto &vn : repo.viecNhos()) {
        if (cvId > 0 && vn.maCongViec != cvId) continue;
        if (dvId > 0 && vn.maDonVi != dvId) continue;
        if (!key.isEmpty() && !vn.tenViecNho.contains(key, Qt::CaseInsensitive)) continue;
        filtered.push_back(vn);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const int prevVn = static_cast<int>(activeRowId(m_table));
    m_table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &vn = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        if (vn.maViecNho == prevVn) restoreRow = r;

        const auto *cv = repo.findCongViec(vn.maCongViec);
        const auto *cha = vn.maViecNhoCha.has_value() ? repo.findViecNho(*vn.maViecNhoCha) : nullptr;
        const int countCN = repo.caNhanCuaViecNho(vn.maViecNho).size();

        setCheckCell(m_table, r, vn.maViecNho);
        setTextCell(m_table, r, 1, QStringLiteral("VN-%1").arg(vn.maViecNho, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        setTextCell(m_table, r, 2, cv ? QStringLiteral("%1 - %2").arg(cv->soCongViec, cv->tenCongViec) : QString());
        setTextCell(m_table, r, 3, repo.tenDonViDayDu(vn.maDonVi));
        setTextCell(m_table, r, 4, vn.tenViecNho);
        setTextCell(m_table, r, 5, cha ? cha->tenViecNho : QStringLiteral("--"));
        setTextCell(m_table, r, 6, vn.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 7, vn.ketThuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 8, QString::number(countCN), Qt::AlignCenter);
    }

    adjustTableColumns(m_table, 4, true, 165);
    if (restoreRow >= 0) m_table->selectRow(restoreRow);
    else if (m_table->rowCount() > 0) m_table->selectRow(0);
    refreshAssignees();
}

void ViecNhoCaNhanPage::refreshAssignees() {
    m_assigneeTable->setRowCount(0);
    const int vnId = static_cast<int>(activeRowId(m_table));
    if (vnId <= 0) return;

    const auto &repo = Data::MockRepository::instance();
    const auto *vn = repo.findViecNho(vnId);
    if (!vn) return;

    for (const auto &p : repo.caNhanCuaViecNho(vnId)) {
        const auto *qn = repo.findQuanNhan(p.maQuanNhan);
        if (!qn) continue;
        const int r = m_assigneeTable->rowCount();
        m_assigneeTable->insertRow(r);

        const auto *cb = repo.findCapBac(qn->maCapBac);
        const auto *cv = repo.findChucVu(qn->maChucVu);
        const int dvId = repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan);
        const auto xd = repo.kiemTraXungDot(qn->maQuanNhan, vn->batDau, vn->ketThuc, vnId);

        setCheckCell(m_assigneeTable, r, qn->maQuanNhan);
        setTextCell(m_assigneeTable, r, 1, qn->soHieu, Qt::AlignCenter);
        setTextCell(m_assigneeTable, r, 2, qn->hoTen);
        setTextCell(m_assigneeTable, r, 3, cb ? cb->tenCapBac : QString());
        setTextCell(m_assigneeTable, r, 4, cv ? cv->tenChucVu : QString());
        setTextCell(m_assigneeTable, r, 5, repo.tenDonViDayDu(dvId));
        setTextCell(m_assigneeTable, r, 6, p.giaoLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_assigneeTable, r, 7, xd.chiTiet.isEmpty() ? QStringLiteral("Không xung đột") : xd.chiTiet);
    }
}

void ViecNhoCaNhanPage::onChiaViecNho() {
    ViecNhoDialog dlg(m_cvFilter->currentData().toInt(), m_dvFilter->currentData().toInt(), this);
    dlg.exec();
}

void ViecNhoCaNhanPage::onGiaoCaNhan() {
    const int vnId = static_cast<int>(activeRowId(m_table));
    if (vnId <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn việc nhỏ"), QStringLiteral("Vui lòng chọn việc nhỏ cần giao quân nhân."));
        return;
    }
    PhanCongCaNhanDialog dlg(vnId, this);
    dlg.exec();
}

void ViecNhoCaNhanPage::onGoCaNhan() {
    const int vnId = static_cast<int>(activeRowId(m_table));
    const int qnId = static_cast<int>(activeRowId(m_assigneeTable));
    if (vnId <= 0 || qnId <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn quân nhân"), QStringLiteral("Vui lòng chọn quân nhân trong danh sách phía dưới."));
        return;
    }
    const auto res = Data::MockRepository::instance().xoaPhanCongCaNhan(vnId, qnId);
    if (!res.ok) showOpError(this, QStringLiteral("Không thể gỡ"), res.message);
}

// ============================================================================
// LichBanPage
// ============================================================================

LichBanPage::LichBanPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("LỊCH BẬN QUÂN NHÂN"));

    auto *themBtn = makeActionButton(QStringLiteral("Thêm lịch bận"), this);
    auto *xoaBtn = makeActionButton(QStringLiteral("Xóa lịch bận"), this);
    shell.actionLayout->addWidget(themBtn);
    shell.actionLayout->addWidget(xoaBtn);

    m_dvFilter = new QComboBox(this);
    populateDonViCombo(m_dvFilter, true, false, false);
    m_loaiFilter = new QComboBox(this);
    m_loaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_loaiFilter->addItem(QStringLiteral("Bận cứng"), QStringLiteral("CUNG"));
    m_loaiFilter->addItem(QStringLiteral("Bận mềm"), QStringLiteral("MEM"));
    m_qnFilter = new QLineEdit(this);
    m_qnFilter->setPlaceholderText(QStringLiteral("Tìm số hiệu, họ tên hoặc lý do..."));
    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị:"), this));
    shell.filterLayout->addWidget(m_dvFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Loại bận:"), this));
    shell.filterLayout->addWidget(m_loaiFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Từ khóa:"), this));
    shell.filterLayout->addWidget(m_qnFilter);
    shell.filterLayout->addStretch(1);
    shell.filterLayout->addWidget(searchBtn);

    m_table = new QTableWidget(this);
    setupDataTable(
        m_table,
        {QString(), QStringLiteral("Mã"), QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"),
         QStringLiteral("Đơn vị"), QStringLiteral("Loại bận"), QStringLiteral("Bắt đầu"),
         QStringLiteral("Kết thúc"), QStringLiteral("Lý do"), QStringLiteral("Người nhập")},
        true, {34, 65, 85, 175, 150, 95, 120, 120, 260, 150}, 8);

    m_pagination = new PaginationBar(this);
    shell.bodyLayout->addWidget(m_table, 1);
    shell.bodyLayout->addWidget(m_pagination);

    connect(themBtn, &QPushButton::clicked, this, &LichBanPage::onThem);
    connect(xoaBtn, &QPushButton::clicked, this, &LichBanPage::onXoa);
    connect(searchBtn, &QPushButton::clicked, this, &LichBanPage::onSearch);
    connect(m_qnFilter, &QLineEdit::returnPressed, this, &LichBanPage::onSearch);
    connect(m_dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LichBanPage::onSearch);
    connect(m_loaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LichBanPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &LichBanPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &LichBanPage::refresh);

    refresh();
}

void LichBanPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void LichBanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int dvFilter = m_dvFilter->currentData().toInt();
    const QList<int> dvScope = dvFilter > 0 ? repo.layConChauDonVi(dvFilter, true) : QList<int>{};
    const QString loai = m_loaiFilter->currentData().toString();
    const QString key = m_qnFilter->text().trimmed();

    QList<Domain::LichBan> filtered;
    for (const auto &lb : repo.lichBans()) {
        const auto *qn = repo.findQuanNhan(lb.maQuanNhan);
        const int qnDv = repo.donViHienTaiCuaQuanNhan(lb.maQuanNhan);
        if (!dvScope.isEmpty() && !dvScope.contains(qnDv)) continue;
        if (!loai.isEmpty() && lb.loaiBan != loai) continue;
        if (!key.isEmpty()) {
            const QString target = QStringLiteral("%1 %2 %3").arg(qn ? qn->soHieu : QString(), qn ? qn->hoTen : QString(), lb.lyDo);
            if (!target.contains(key, Qt::CaseInsensitive)) continue;
        }
        filtered.push_back(lb);
    }

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    m_table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &lb = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
        const auto *qn = repo.findQuanNhan(lb.maQuanNhan);
        const int qnDv = repo.donViHienTaiCuaQuanNhan(lb.maQuanNhan);

        setCheckCell(m_table, r, lb.maLichBan);
        setTextCell(m_table, r, 1, QStringLiteral("LB-%1").arg(lb.maLichBan, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        setTextCell(m_table, r, 2, qn ? qn->soHieu : QString(), Qt::AlignCenter);
        setTextCell(m_table, r, 3, qn ? qn->hoTen : QString());
        setTextCell(m_table, r, 4, repo.tenDonViDayDu(qnDv));
        setTextCell(m_table, r, 5, Domain::formatLoaiLichBan(lb.loaiBan), Qt::AlignCenter,
                    lb.loaiBan == QStringLiteral("CUNG") ? QColor(QStringLiteral("#b91c1c")) : QColor(QStringLiteral("#b45309")));
        setTextCell(m_table, r, 6, lb.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 7, lb.ketThuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 8, lb.lyDo);
        setTextCell(m_table, r, 9, repo.tenNguoiDungTaiKhoan(lb.maNguoiNhap));
    }
}

void LichBanPage::onThem() {
    LichBanDialog dlg(0, this);
    dlg.exec();
}

void LichBanPage::onXoa() {
    const qint64 id = activeRowId(m_table);
    if (id <= 0) return;
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Xóa lịch bận đã chọn?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaLichBan(id);
    if (!res.ok) showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

} // namespace Ui
