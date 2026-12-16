#include "ui/pages/PhanCongPages.h"
#include "ui_LichBanPage.h"
#include "ui_PhanCongDonViPage.h"
#include "ui_ViecNhoCaNhanPage.h"

#include "data/MockRepository.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QMessageBox>

// ============================================================================
// PhanCongDonViPage
// ============================================================================

PhanCongDonViPage::PhanCongDonViPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::PhanCongDonViPage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->dvFilter, true, false, false);
    ui->vaiTroFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->vaiTroFilter->addItem(QStringLiteral("Chủ trì"), QStringLiteral("CHUTRI"));
    ui->vaiTroFilter->addItem(QStringLiteral("Phối hợp"), QStringLiteral("PHOIHOP"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Số công việc"), QStringLiteral("Tên công việc"),
         QStringLiteral("Đơn vị nhận"), QStringLiteral("Vai trò"), QStringLiteral("Đơn vị giao"),
         QStringLiteral("Người phụ trách"), QStringLiteral("Nội dung phân việc"), QStringLiteral("Thời điểm giao")},
        true, {34, 95, 190, 145, 80, 140, 145, 250, 120}, 7);

    connect(ui->themBtn, &QPushButton::clicked, this, &PhanCongDonViPage::onThem);
    connect(ui->suaBtn, &QPushButton::clicked, this, &PhanCongDonViPage::onSua);
    connect(ui->xoaBtn, &QPushButton::clicked, this, &PhanCongDonViPage::onXoa);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &PhanCongDonViPage::onSearch);
    connect(ui->cvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PhanCongDonViPage::onSearch);
    connect(ui->dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PhanCongDonViPage::onSearch);
    connect(ui->vaiTroFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PhanCongDonViPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &PhanCongDonViPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &PhanCongDonViPage::refresh);

    refresh();
}

PhanCongDonViPage::~PhanCongDonViPage() { delete ui; }

void PhanCongDonViPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void PhanCongDonViPage::refresh() {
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
    const QString vt = ui->vaiTroFilter->currentData().toString();

    QList<Domain::PhanCongDonVi> filtered;
    for (const auto &pc : repo.phanCongDonVis()) {
        if (cvId > 0 && pc.maCongViec != cvId) continue;
        if (dvId > 0 && pc.maDonVi != dvId) continue;
        if (!vt.isEmpty() && pc.vaiTro != vt) continue;
        filtered.push_back(pc);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    ui->table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &pc = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);

        const auto *cv = repo.findCongViec(pc.maCongViec);
        QString phuTrach = QStringLiteral("--");
        if (pc.maNguoiPhuTrach.has_value()) {
            if (const auto *qn = repo.findQuanNhan(*pc.maNguoiPhuTrach)) phuTrach = qn->hoTen;
        }
        const QString key = QStringLiteral("%1:%2").arg(pc.maCongViec).arg(pc.maDonVi);
        AppUi::setCheckCell(ui->table, r, r + 1, key);
        AppUi::setTextCell(ui->table, r, 1, cv ? cv->soCongViec : QString());
        AppUi::setTextCell(ui->table, r, 2, cv ? cv->tenCongViec : QString());
        AppUi::setTextCell(ui->table, r, 3, repo.tenDonViDayDu(pc.maDonVi));
        AppUi::setTextCell(ui->table, r, 4, Domain::formatVaiTro(pc.vaiTro), Qt::AlignCenter,
                           pc.vaiTro == QStringLiteral("CHUTRI") ? QColor(QStringLiteral("#0d3273")) : QColor(QStringLiteral("#334155")));
        AppUi::setTextCell(ui->table, r, 5, pc.maDonViGiao.has_value() ? repo.tenDonViDayDu(*pc.maDonViGiao) : QStringLiteral("--"));
        AppUi::setTextCell(ui->table, r, 6, phuTrach);
        AppUi::setTextCell(ui->table, r, 7, pc.noiDungPhanViec);
        AppUi::setTextCell(ui->table, r, 8, pc.giaoLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }
    AppUi::adjustTableColumns(ui->table, 7, true, 165);
}

void PhanCongDonViPage::onThem() {
    PhanCongDonViDialog dlg(ui->cvFilter->currentData().toInt(), std::nullopt, this);
    dlg.exec();
}

void PhanCongDonViPage::onSua() {
    const QString key = AppUi::activeRowStrId(ui->table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn phân công"), QStringLiteral("Vui lòng chọn dòng phân công đơn vị cần sửa."));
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
    const QString key = AppUi::activeRowStrId(ui->table);
    const QStringList parts = key.split(QLatin1Char(':'));
    if (parts.size() != 2) return;
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Xóa phân công đơn vị đã chọn?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaPhanCongDonVi(parts[0].toInt(), parts[1].toInt());
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

// ============================================================================
// ViecNhoCaNhanPage
// ============================================================================

ViecNhoCaNhanPage::ViecNhoCaNhanPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::ViecNhoCaNhanPage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->dvFilter, true, false, false);
    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã"), QStringLiteral("Công việc gốc"),
         QStringLiteral("Đơn vị chia việc"), QStringLiteral("Tên việc nhỏ"), QStringLiteral("Việc nhỏ cha"),
         QStringLiteral("Bắt đầu"), QStringLiteral("Kết thúc"), QStringLiteral("Số cá nhân")},
        true, {34, 55, 195, 145, 220, 150, 118, 118, 90}, 4);

    AppUi::setupDataTable(
        ui->assigneeTable,
        {QString(), QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"),
         QStringLiteral("Cấp bậc"), QStringLiteral("Chức vụ"), QStringLiteral("Đơn vị"),
         QStringLiteral("Thời điểm giao"), QStringLiteral("Cảnh báo lịch")},
        true, {34, 85, 195, 110, 110, 165, 120, 220}, 7);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 4);

    connect(ui->chiaBtn, &QPushButton::clicked, this, &ViecNhoCaNhanPage::onChiaViecNho);
    connect(ui->giaoBtn, &QPushButton::clicked, this, &ViecNhoCaNhanPage::onGiaoCaNhan);
    connect(ui->goBtn, &QPushButton::clicked, this, &ViecNhoCaNhanPage::onGoCaNhan);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &ViecNhoCaNhanPage::onSearch);
    connect(ui->tenFilter, &QLineEdit::returnPressed, this, &ViecNhoCaNhanPage::onSearch);
    connect(ui->cvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViecNhoCaNhanPage::onSearch);
    connect(ui->dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViecNhoCaNhanPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &ViecNhoCaNhanPage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, &ViecNhoCaNhanPage::refreshAssignees);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &ViecNhoCaNhanPage::refresh);

    refresh();
}

ViecNhoCaNhanPage::~ViecNhoCaNhanPage() { delete ui; }

void ViecNhoCaNhanPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void ViecNhoCaNhanPage::refresh() {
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
    const QString key = ui->tenFilter->text().trimmed();

    QList<Domain::ViecNho> filtered;
    for (const auto &vn : repo.viecNhos()) {
        if (cvId > 0 && vn.maCongViec != cvId) continue;
        if (dvId > 0 && vn.maDonVi != dvId) continue;
        if (!key.isEmpty() && !vn.tenViecNho.contains(key, Qt::CaseInsensitive)) continue;
        filtered.push_back(vn);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const int prevVn = static_cast<int>(AppUi::activeRowId(ui->table));
    ui->table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &vn = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        if (vn.maViecNho == prevVn) restoreRow = r;

        const auto *cv = repo.findCongViec(vn.maCongViec);
        const auto *cha = vn.maViecNhoCha.has_value() ? repo.findViecNho(*vn.maViecNhoCha) : nullptr;
        const int countCN = repo.caNhanCuaViecNho(vn.maViecNho).size();

        AppUi::setCheckCell(ui->table, r, vn.maViecNho);
        AppUi::setTextCell(ui->table, r, 1, QStringLiteral("VN-%1").arg(vn.maViecNho, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, cv ? QStringLiteral("%1 - %2").arg(cv->soCongViec, cv->tenCongViec) : QString());
        AppUi::setTextCell(ui->table, r, 3, repo.tenDonViDayDu(vn.maDonVi));
        AppUi::setTextCell(ui->table, r, 4, vn.tenViecNho);
        AppUi::setTextCell(ui->table, r, 5, cha ? cha->tenViecNho : QStringLiteral("--"));
        AppUi::setTextCell(ui->table, r, 6, vn.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, vn.ketThuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 8, QString::number(countCN), Qt::AlignCenter);
    }

    AppUi::adjustTableColumns(ui->table, 4, true, 165);
    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);
    refreshAssignees();
}

void ViecNhoCaNhanPage::refreshAssignees() {
    ui->assigneeTable->setRowCount(0);
    const int vnId = static_cast<int>(AppUi::activeRowId(ui->table));
    if (vnId <= 0) return;

    const auto &repo = Data::MockRepository::instance();
    const auto *vn = repo.findViecNho(vnId);
    if (!vn) return;

    for (const auto &p : repo.caNhanCuaViecNho(vnId)) {
        const auto *qn = repo.findQuanNhan(p.maQuanNhan);
        if (!qn) continue;
        const int r = ui->assigneeTable->rowCount();
        ui->assigneeTable->insertRow(r);

        const auto *cb = repo.findCapBac(qn->maCapBac);
        const auto *cv = repo.findChucVu(qn->maChucVu);
        const int dvId = repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan);
        const auto xd = repo.kiemTraXungDot(qn->maQuanNhan, vn->batDau, vn->ketThuc, vnId);

        AppUi::setCheckCell(ui->assigneeTable, r, qn->maQuanNhan);
        AppUi::setTextCell(ui->assigneeTable, r, 1, qn->soHieu, Qt::AlignCenter);
        AppUi::setTextCell(ui->assigneeTable, r, 2, qn->hoTen);
        AppUi::setTextCell(ui->assigneeTable, r, 3, cb ? cb->tenCapBac : QString());
        AppUi::setTextCell(ui->assigneeTable, r, 4, cv ? cv->tenChucVu : QString());
        AppUi::setTextCell(ui->assigneeTable, r, 5, repo.tenDonViDayDu(dvId));
        AppUi::setTextCell(ui->assigneeTable, r, 6, p.giaoLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->assigneeTable, r, 7, xd.chiTiet.isEmpty() ? QStringLiteral("Không xung đột") : xd.chiTiet);
    }
    AppUi::adjustTableColumns(ui->assigneeTable, 7, true, 165);
}

void ViecNhoCaNhanPage::onChiaViecNho() {
    ViecNhoDialog dlg(ui->cvFilter->currentData().toInt(), ui->dvFilter->currentData().toInt(), this);
    dlg.exec();
}

void ViecNhoCaNhanPage::onGiaoCaNhan() {
    const int vnId = static_cast<int>(AppUi::activeRowId(ui->table));
    if (vnId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn việc nhỏ"), QStringLiteral("Vui lòng chọn việc nhỏ cần giao quân nhân."));
        return;
    }
    PhanCongCaNhanDialog dlg(vnId, this);
    dlg.exec();
}

void ViecNhoCaNhanPage::onGoCaNhan() {
    const int vnId = static_cast<int>(AppUi::activeRowId(ui->table));
    const int qnId = static_cast<int>(AppUi::activeRowId(ui->assigneeTable));
    if (vnId <= 0 || qnId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn quân nhân"), QStringLiteral("Vui lòng chọn quân nhân trong danh sách phía dưới."));
        return;
    }
    const auto res = Data::MockRepository::instance().xoaPhanCongCaNhan(vnId, qnId);
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể gỡ"), res.message);
}

// ============================================================================
// LichBanPage
// ============================================================================

LichBanPage::LichBanPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::LichBanPage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->dvFilter, true, false, false);
    ui->loaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->loaiFilter->addItem(QStringLiteral("Bận cứng"), QStringLiteral("CUNG"));
    ui->loaiFilter->addItem(QStringLiteral("Bận mềm"), QStringLiteral("MEM"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã"), QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"),
         QStringLiteral("Đơn vị"), QStringLiteral("Loại bận"), QStringLiteral("Bắt đầu"),
         QStringLiteral("Kết thúc"), QStringLiteral("Lý do"), QStringLiteral("Người nhập")},
        true, {34, 65, 85, 175, 150, 95, 120, 120, 260, 150}, 8);

    connect(ui->themBtn, &QPushButton::clicked, this, &LichBanPage::onThem);
    connect(ui->xoaBtn, &QPushButton::clicked, this, &LichBanPage::onXoa);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &LichBanPage::onSearch);
    connect(ui->qnFilter, &QLineEdit::returnPressed, this, &LichBanPage::onSearch);
    connect(ui->dvFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LichBanPage::onSearch);
    connect(ui->loaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LichBanPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &LichBanPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &LichBanPage::refresh);

    refresh();
}

LichBanPage::~LichBanPage() { delete ui; }

void LichBanPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void LichBanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int dvFilter = ui->dvFilter->currentData().toInt();
    const QList<int> dvScope = dvFilter > 0 ? repo.layConChauDonVi(dvFilter, true) : QList<int>{};
    const QString loai = ui->loaiFilter->currentData().toString();
    const QString key = ui->qnFilter->text().trimmed();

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

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    ui->table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &lb = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        const auto *qn = repo.findQuanNhan(lb.maQuanNhan);
        const int qnDv = repo.donViHienTaiCuaQuanNhan(lb.maQuanNhan);

        AppUi::setCheckCell(ui->table, r, lb.maLichBan);
        AppUi::setTextCell(ui->table, r, 1, QStringLiteral("LB-%1").arg(lb.maLichBan, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, qn ? qn->soHieu : QString(), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 3, qn ? qn->hoTen : QString());
        AppUi::setTextCell(ui->table, r, 4, repo.tenDonViDayDu(qnDv));
        AppUi::setTextCell(ui->table, r, 5, Domain::formatLoaiLichBan(lb.loaiBan), Qt::AlignCenter,
                           lb.loaiBan == QStringLiteral("CUNG") ? QColor(QStringLiteral("#b91c1c")) : QColor(QStringLiteral("#b45309")));
        AppUi::setTextCell(ui->table, r, 6, lb.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, lb.ketThuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 8, lb.lyDo);
        AppUi::setTextCell(ui->table, r, 9, repo.tenNguoiDungTaiKhoan(lb.maNguoiNhap));
    }
    AppUi::adjustTableColumns(ui->table, 8, true, 165);
}

void LichBanPage::onThem() {
    LichBanDialog dlg(0, this);
    dlg.exec();
}

void LichBanPage::onXoa() {
    const qint64 id = AppUi::activeRowId(ui->table);
    if (id <= 0) return;
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Xóa lịch bận đã chọn?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaLichBan(id);
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}
