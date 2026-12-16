#include "ui/pages/KeHoachPages.h"
#include "ui_CongViecPage.h"
#include "ui_KeHoachPage.h"
#include "ui_LichDinhKyPage.h"
#include "ui_MauCongViecPage.h"

#include "data/MockRepository.h"
#include "ui/dialogs/KeHoachDialogs.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QMessageBox>

// ============================================================================
// 1. KeHoachPage
// ============================================================================

KeHoachPage::KeHoachPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::KeHoachPage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->donViFilter, true, true, false);
    ui->trangThaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->trangThaiFilter->addItem(QStringLiteral("Chưa trình"), QStringLiteral("Chưa trình"));
    ui->trangThaiFilter->addItem(QStringLiteral("Đang trình"), QStringLiteral("Đang trình"));
    ui->trangThaiFilter->addItem(QStringLiteral("Đã phê duyệt"), QStringLiteral("Đã phê duyệt"));
    ui->trangThaiFilter->addItem(QStringLiteral("Từ chối"), QStringLiteral("Từ chối"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Số kế hoạch"), QStringLiteral("Tên kế hoạch"),
         QStringLiteral("Đơn vị lập"), QStringLiteral("Ngày lập"), QStringLiteral("Người lập"),
         QStringLiteral("Bắt đầu"), QStringLiteral("Kết thúc"), QStringLiteral("Trạng thái hồ sơ")},
        true,
        {34, 100, 260, 145, 90, 175, 92, 92, 120},
        2);

    connect(ui->lapBtn, &QPushButton::clicked, this, &KeHoachPage::onLapKeHoach);
    connect(ui->suaBtn, &QPushButton::clicked, this, &KeHoachPage::onSuaKeHoach);
    connect(ui->xoaBtn, &QPushButton::clicked, this, &KeHoachPage::onXoaKeHoach);
    connect(ui->trinhBtn, &QPushButton::clicked, this, &KeHoachPage::onTrinhHoSo);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &KeHoachPage::onSearch);
    connect(ui->tenFilter, &QLineEdit::returnPressed, this, &KeHoachPage::onSearch);
    connect(ui->donViFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &KeHoachPage::onSearch);
    connect(ui->trangThaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &KeHoachPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &KeHoachPage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, &KeHoachPage::updateActionButtons);
    connect(ui->table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { onSuaKeHoach(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &KeHoachPage::refresh);

    refresh();
}

KeHoachPage::~KeHoachPage() {
    delete ui;
}

void KeHoachPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void KeHoachPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = ui->tenFilter->text().trimmed();
    const int dvId = ui->donViFilter->currentData().toInt();
    const QString stFilter = ui->trangThaiFilter->currentData().toString();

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

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    ui->table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &kh = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);

        const auto st = repo.trangThaiHoSoCuaKeHoach(kh.maKeHoach);
        QColor stColor(QStringLiteral("#334155"));
        if (st.tenTrangThaiHienThi == QStringLiteral("Đã phê duyệt")) stColor = QColor(QStringLiteral("#15803d"));
        else if (st.tenTrangThaiHienThi == QStringLiteral("Đang trình")) stColor = QColor(QStringLiteral("#b45309"));
        else if (st.tenTrangThaiHienThi == QStringLiteral("Từ chối")) stColor = QColor(QStringLiteral("#b91c1c"));

        AppUi::setCheckCell(ui->table, r, kh.maKeHoach);
        AppUi::setTextCell(ui->table, r, 1, kh.soKeHoach);
        AppUi::setTextCell(ui->table, r, 2, kh.tenKeHoach);
        AppUi::setTextCell(ui->table, r, 3, repo.tenDonViDayDu(kh.maDonViLap));
        AppUi::setTextCell(ui->table, r, 4, kh.nhapLuc.date().toString(QStringLiteral("dd/MM/yyyy")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 5, repo.tenNguoiDungTaiKhoan(kh.maNguoiLap));
        AppUi::setTextCell(ui->table, r, 6, kh.batDau.date().toString(QStringLiteral("dd/MM/yyyy")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, kh.ketThuc.date().toString(QStringLiteral("dd/MM/yyyy")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 8, st.tenTrangThaiHienThi, Qt::AlignCenter, stColor);
    }
    AppUi::adjustTableColumns(ui->table, 2, true, 165);
    updateActionButtons();
}

void KeHoachPage::updateActionButtons() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    const auto &repo = Data::MockRepository::instance();
    const bool hasRow = (id > 0);
    const bool frozen = hasRow && repo.isKeHoachFrozen(id);

    ui->suaBtn->setEnabled(hasRow && !frozen);
    ui->xoaBtn->setEnabled(hasRow && !frozen);
    ui->trinhBtn->setEnabled(hasRow && !frozen);
}

void KeHoachPage::onLapKeHoach() {
    KeHoachDialog dlg(std::nullopt, this);
    dlg.exec();
}

void KeHoachPage::onSuaKeHoach() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn bản ghi"), QStringLiteral("Vui lòng chọn kế hoạch cần sửa."));
        return;
    }
    auto &repo = Data::MockRepository::instance();
    if (repo.isKeHoachFrozen(id)) {
        AppUi::showOpError(this, QStringLiteral("Đã đóng băng"), QStringLiteral("Kế hoạch đã trình hồ sơ, không được phép sửa."));
        return;
    }
    if (const auto *kh = repo.findKeHoach(id)) {
        KeHoachDialog dlg(*kh, this);
        dlg.exec();
    }
}

void KeHoachPage::onXoaKeHoach() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn bản ghi"), QStringLiteral("Vui lòng chọn kế hoạch cần xóa."));
        return;
    }
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Bạn có chắc muốn xóa kế hoạch đã chọn?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaKeHoach(id);
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

void KeHoachPage::onTrinhHoSo() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn kế hoạch"), QStringLiteral("Vui lòng chọn kế hoạch để trình hồ sơ."));
        return;
    }
    auto &repo = Data::MockRepository::instance();
    if (repo.isKeHoachFrozen(id)) {
        AppUi::showOpError(this, QStringLiteral("Đã trình"), QStringLiteral("Kế hoạch này đã trình hồ sơ trước đó."));
        return;
    }
    if (repo.congViecsCuaKeHoach(id).isEmpty()) {
        AppUi::showOpError(this, QStringLiteral("Không thể trình hồ sơ"), QStringLiteral("Kế hoạch chưa có công việc nào để trình duyệt."));
        return;
    }
    TrinhHoSoDialog dlg(id, std::nullopt, this);
    dlg.exec();
}

// ============================================================================
// 2. CongViecPage
// ============================================================================

CongViecPage::CongViecPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::CongViecPage) {
    ui->setupUi(this);

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Số công việc"), QStringLiteral("Tên công việc"),
         QStringLiteral("Loại"), QStringLiteral("Đơn vị quản lý"), QStringLiteral("Bắt đầu"),
         QStringLiteral("Kết thúc"), QStringLiteral("Chế độ đánh giá")},
        true,
        {34, 110, 240, 105, 165, 118, 118, 115},
        2);

    AppUi::setupDataTable(
        ui->pcdvTable,
        {QStringLiteral("Đơn vị nhận"), QStringLiteral("Vai trò"), QStringLiteral("Đơn vị giao"),
         QStringLiteral("Người phụ trách"), QStringLiteral("Nội dung phân việc"), QStringLiteral("Thời điểm giao")},
        false, {160, 90, 150, 160, 280, 125}, 4);

    AppUi::setupDataTable(
        ui->viecNhoTable,
        {QStringLiteral("Mã"), QStringLiteral("Đơn vị chia việc"), QStringLiteral("Tên việc nhỏ"),
         QStringLiteral("Việc nhỏ cha"), QStringLiteral("Bắt đầu"), QStringLiteral("Kết thúc"),
         QStringLiteral("Cá nhân thực hiện")},
        false, {55, 145, 200, 150, 115, 115, 220}, 6);

    AppUi::setupDataTable(
        ui->baoCaoTable,
        {QStringLiteral("Đơn vị báo cáo"), QStringLiteral("Lần"), QStringLiteral("Thời điểm thực tế"),
         QStringLiteral("Kết quả"), QStringLiteral("Lý do"), QStringLiteral("Nội dung báo cáo"),
         QStringLiteral("Đánh giá")},
        false, {145, 45, 120, 115, 140, 240, 140}, 5);

    AppUi::setupDataTable(
        ui->duyetTable,
        {QStringLiteral("Bước"), QStringLiteral("Đơn vị xử lý"), QStringLiteral("Người xử lý"),
         QStringLiteral("Hành động"), QStringLiteral("Đơn vị nhận"), QStringLiteral("Thời điểm"),
         QStringLiteral("Ý kiến")},
        false, {50, 145, 165, 115, 140, 120, 240}, 6);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 4);
    ui->splitter->setSizes({430, 220});

    connect(ui->themBtn, &QPushButton::clicked, this, &CongViecPage::onThemCongViec);
    connect(ui->suaBtn, &QPushButton::clicked, this, &CongViecPage::onSuaCongViec);
    connect(ui->xoaBtn, &QPushButton::clicked, this, &CongViecPage::onXoaCongViec);
    connect(ui->phanCongBtn, &QPushButton::clicked, this, &CongViecPage::onPhanCong);
    connect(ui->trinhBtn, &QPushButton::clicked, this, &CongViecPage::onTrinhHoSo);
    connect(ui->csvBtn, &QPushButton::clicked, this, &CongViecPage::onXuatCsv);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &CongViecPage::onSearch);
    connect(ui->keHoachFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CongViecPage::onSearch);
    for (auto *rb : {ui->loaiAllRadio, ui->loaiKeHoachRadio, ui->loaiThuongXuyenRadio, ui->loaiDotXuatRadio}) {
        connect(rb, &QRadioButton::toggled, this, [this](bool checked) {
            if (checked) onSearch();
        });
    }
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &CongViecPage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, [this]() {
        updateActionButtons();
        refreshDetailTabs();
    });
    connect(ui->table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { onSuaCongViec(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &CongViecPage::refresh);

    refresh();
}

CongViecPage::~CongViecPage() {
    delete ui;
}

void CongViecPage::reloadKeHoachFilter() {
    const int prev = ui->keHoachFilter->currentData().toInt();
    ui->keHoachFilter->blockSignals(true);
    ui->keHoachFilter->clear();
    ui->keHoachFilter->addItem(QStringLiteral("-- Tất cả --"), 0);
    for (const auto &kh : Data::MockRepository::instance().keHoachs()) {
        ui->keHoachFilter->addItem(QStringLiteral("%1 - %2").arg(kh.soKeHoach, kh.tenKeHoach), kh.maKeHoach);
    }
    if (prev > 0) {
        const int idx = ui->keHoachFilter->findData(prev);
        if (idx >= 0) ui->keHoachFilter->setCurrentIndex(idx);
    }
    ui->keHoachFilter->blockSignals(false);
}

void CongViecPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void CongViecPage::refresh() {
    reloadKeHoachFilter();
    const auto &repo = Data::MockRepository::instance();
    const int khId = ui->keHoachFilter->currentData().toInt();

    QString loaiFilter;
    if (ui->loaiKeHoachRadio->isChecked()) loaiFilter = QStringLiteral("KEHOACH");
    else if (ui->loaiThuongXuyenRadio->isChecked()) loaiFilter = QStringLiteral("THUONGXUYEN");
    else if (ui->loaiDotXuatRadio->isChecked()) loaiFilter = QStringLiteral("DOTXUAT");

    QList<Domain::CongViec> filtered;
    for (const auto &cv : repo.congViecs()) {
        if (khId > 0 && (!cv.maKeHoach.has_value() || *cv.maKeHoach != khId)) continue;
        if (!loaiFilter.isEmpty() && cv.loai != loaiFilter) continue;
        filtered.push_back(cv);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const int prevSelected = static_cast<int>(AppUi::activeRowId(ui->table));
    ui->table->setRowCount(0);
    int restoreRow = -1;

    for (int i = start; i < end; ++i) {
        const auto &cv = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        if (cv.maCongViec == prevSelected) restoreRow = r;

        AppUi::setCheckCell(ui->table, r, cv.maCongViec);
        AppUi::setTextCell(ui->table, r, 1, cv.soCongViec);
        AppUi::setTextCell(ui->table, r, 2, cv.tenCongViec);
        AppUi::setTextCell(ui->table, r, 3, Domain::formatLoaiCongViec(cv.loai), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 4, repo.tenDonViDayDu(cv.maDonViQuanLy));
        AppUi::setTextCell(ui->table, r, 5, cv.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 6, cv.ketThuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, Domain::formatCheDoDanhGia(cv.cheDoDanhGia), Qt::AlignCenter);
    }

    AppUi::adjustTableColumns(ui->table, 2, true, 165);

    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);

    updateActionButtons();
    refreshDetailTabs();
}

void CongViecPage::updateActionButtons() {
    const int cvId = static_cast<int>(AppUi::activeRowId(ui->table));
    const auto &repo = Data::MockRepository::instance();
    const auto *cv = repo.findCongViec(cvId);
    const bool hasRow = (cv != nullptr);
    const bool frozen = hasRow && repo.isCongViecFrozen(cvId);
    const bool isDotXuat = hasRow && cv->loai == QStringLiteral("DOTXUAT");

    ui->suaBtn->setEnabled(hasRow && !frozen);
    ui->xoaBtn->setEnabled(hasRow && !frozen);
    ui->phanCongBtn->setEnabled(hasRow && repo.isCongViecDuocPhanCong(cvId));
    ui->trinhBtn->setEnabled(hasRow && isDotXuat && !frozen);
}

void CongViecPage::refreshDetailTabs() {
    ui->pcdvTable->setRowCount(0);
    ui->viecNhoTable->setRowCount(0);
    ui->baoCaoTable->setRowCount(0);
    ui->duyetTable->setRowCount(0);

    const int cvId = static_cast<int>(AppUi::activeRowId(ui->table));
    if (cvId <= 0) return;
    const auto &repo = Data::MockRepository::instance();

    for (const auto &pc : repo.phanCongCuaCongViec(cvId)) {
        const int r = ui->pcdvTable->rowCount();
        ui->pcdvTable->insertRow(r);
        QString phuTrach = QStringLiteral("--");
        if (pc.maNguoiPhuTrach.has_value()) {
            if (const auto *qn = repo.findQuanNhan(*pc.maNguoiPhuTrach)) phuTrach = qn->hoTen;
        }
        AppUi::setTextCell(ui->pcdvTable, r, 0, repo.tenDonViDayDu(pc.maDonVi));
        AppUi::setTextCell(ui->pcdvTable, r, 1, Domain::formatVaiTro(pc.vaiTro), Qt::AlignCenter);
        AppUi::setTextCell(ui->pcdvTable, r, 2, pc.maDonViGiao.has_value() ? repo.tenDonViDayDu(*pc.maDonViGiao) : QStringLiteral("--"));
        AppUi::setTextCell(ui->pcdvTable, r, 3, phuTrach);
        AppUi::setTextCell(ui->pcdvTable, r, 4, pc.noiDungPhanViec);
        AppUi::setTextCell(ui->pcdvTable, r, 5, pc.giaoLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
    }

    for (const auto &vn : repo.viecNhoCuaCongViec(cvId)) {
        const int r = ui->viecNhoTable->rowCount();
        ui->viecNhoTable->insertRow(r);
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
        AppUi::setTextCell(ui->viecNhoTable, r, 0, QString::number(vn.maViecNho), Qt::AlignCenter);
        AppUi::setTextCell(ui->viecNhoTable, r, 1, repo.tenDonViDayDu(vn.maDonVi));
        AppUi::setTextCell(ui->viecNhoTable, r, 2, vn.tenViecNho);
        AppUi::setTextCell(ui->viecNhoTable, r, 3, chaTen);
        AppUi::setTextCell(ui->viecNhoTable, r, 4, vn.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->viecNhoTable, r, 5, vn.ketThuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->viecNhoTable, r, 6, assignees.isEmpty() ? QStringLiteral("Chưa giao cá nhân") : assignees.join(QStringLiteral(", ")));
    }

    for (const auto &bc : repo.baoCaoCuaCongViec(cvId)) {
        const int r = ui->baoCaoTable->rowCount();
        ui->baoCaoTable->insertRow(r);
        QString dgText = QStringLiteral("Chưa đánh giá");
        if (const auto *dg = repo.danhGiaTapTheMoiNhat(bc.maBaoCao)) {
            if (dg->hoanThanh) {
                const auto *muc = dg->maMuc.has_value() ? repo.findMucDanhGia(*dg->maMuc) : nullptr;
                dgText = muc ? QStringLiteral("Hoàn thành (%1)").arg(muc->tenMuc) : QStringLiteral("Hoàn thành");
            } else {
                dgText = QStringLiteral("Không hoàn thành");
            }
        }
        AppUi::setTextCell(ui->baoCaoTable, r, 0, repo.tenDonViDayDu(bc.maDonVi));
        AppUi::setTextCell(ui->baoCaoTable, r, 1, QString::number(bc.lanBaoCao), Qt::AlignCenter);
        AppUi::setTextCell(ui->baoCaoTable, r, 2, bc.thucTeLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->baoCaoTable, r, 3, Domain::formatKetQuaBaoCao(bc.ketQua), Qt::AlignCenter);
        AppUi::setTextCell(ui->baoCaoTable, r, 4, bc.lyDo);
        AppUi::setTextCell(ui->baoCaoTable, r, 5, bc.noiDung);
        AppUi::setTextCell(ui->baoCaoTable, r, 6, dgText);
    }

    if (const auto *hs = repo.findEffectiveHoSoForCongViec(cvId)) {
        for (const auto &ls : repo.lichSuCuaHoSo(hs->maHoSo)) {
            const int r = ui->duyetTable->rowCount();
            ui->duyetTable->insertRow(r);
            AppUi::setTextCell(ui->duyetTable, r, 0, QString::number(ls.soBuoc), Qt::AlignCenter);
            AppUi::setTextCell(ui->duyetTable, r, 1, repo.tenDonViDayDu(ls.maDonViXuLy));
            AppUi::setTextCell(ui->duyetTable, r, 2, repo.tenNguoiDungTaiKhoan(ls.maNguoiXuLy));
            AppUi::setTextCell(ui->duyetTable, r, 3, Domain::formatHanhDongDuyet(ls.hanhDong), Qt::AlignCenter);
            AppUi::setTextCell(ui->duyetTable, r, 4, ls.maDonViNhan.has_value() ? repo.tenDonViDayDu(*ls.maDonViNhan) : QStringLiteral("--"));
            AppUi::setTextCell(ui->duyetTable, r, 5, ls.thoiDiem.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
            AppUi::setTextCell(ui->duyetTable, r, 6, ls.yKien);
        }
    }

    AppUi::adjustTableColumns(ui->pcdvTable, 4, false, 160);
    AppUi::adjustTableColumns(ui->viecNhoTable, 6, false, 180);
    AppUi::adjustTableColumns(ui->baoCaoTable, 5, false, 150);
    AppUi::adjustTableColumns(ui->duyetTable, 6, false, 160);
}

void CongViecPage::onThemCongViec() {
    const int khVal = ui->keHoachFilter->currentData().toInt();
    std::optional<int> defKh = khVal > 0 ? std::optional<int>(khVal) : std::nullopt;
    CongViecDialog dlg(std::nullopt, defKh, this);
    dlg.exec();
}

void CongViecPage::onSuaCongViec() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn công việc"), QStringLiteral("Vui lòng chọn công việc cần sửa."));
        return;
    }
    auto &repo = Data::MockRepository::instance();
    if (repo.isCongViecFrozen(id)) {
        AppUi::showOpError(this, QStringLiteral("Đã đóng băng"), QStringLiteral("Công việc thuộc nội dung đã trình hồ sơ, không được phép sửa."));
        return;
    }
    if (const auto *cv = repo.findCongViec(id)) {
        CongViecDialog dlg(*cv, std::nullopt, this);
        dlg.exec();
    }
}

void CongViecPage::onXoaCongViec() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) return;
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Bạn có chắc muốn xóa công việc đã chọn?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaCongViec(id);
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

void CongViecPage::onPhanCong() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn công việc"), QStringLiteral("Vui lòng chọn công việc cần phân công."));
        return;
    }
    if (!Data::MockRepository::instance().isCongViecDuocPhanCong(id)) {
        AppUi::showOpError(this, QStringLiteral("Chưa đủ điều kiện"), QStringLiteral("Chỉ được phân công công việc đã được phê duyệt hoặc lịch thường xuyên đang hoạt động."));
        return;
    }
    PhanCongDonViDialog dlg(id, std::nullopt, this);
    dlg.exec();
}

void CongViecPage::onTrinhHoSo() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn công việc"), QStringLiteral("Vui lòng chọn công việc đột xuất cần trình hồ sơ."));
        return;
    }
    const auto &repo = Data::MockRepository::instance();
    const auto *cv = repo.findCongViec(id);
    if (!cv || cv->loai != QStringLiteral("DOTXUAT")) {
        AppUi::showOpError(this, QStringLiteral("Không hợp lệ"), QStringLiteral("Chỉ công việc loại Đột xuất mới được trình hồ sơ độc lập."));
        return;
    }
    if (repo.isCongViecFrozen(id)) {
        AppUi::showOpError(this, QStringLiteral("Đã trình"), QStringLiteral("Công việc này đã được trình hồ sơ trước đó."));
        return;
    }
    TrinhHoSoDialog dlg(std::nullopt, id, this);
    dlg.exec();
}

void CongViecPage::onXuatCsv() {
    AppUi::exportTableToCsv(this, ui->table, QStringLiteral("DanhSachCongViec.csv"), true);
}

// ============================================================================
// 3. MauCongViecPage
// ============================================================================

MauCongViecPage::MauCongViecPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::MauCongViecPage) {
    ui->setupUi(this);

    ui->cheDoFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->cheDoFilter->addItem(QStringLiteral("Xác nhận"), QStringLiteral("XACNHAN"));
    ui->cheDoFilter->addItem(QStringLiteral("Chất lượng"), QStringLiteral("CHATLUONG"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã mẫu"), QStringLiteral("Tên mẫu"),
         QStringLiteral("Nội dung mẫu"), QStringLiteral("Chế độ đánh giá")},
        true,
        {34, 95, 220, 480, 140},
        3);

    connect(ui->themBtn, &QPushButton::clicked, this, &MauCongViecPage::onThemMau);
    connect(ui->suaBtn, &QPushButton::clicked, this, &MauCongViecPage::onSuaMau);
    connect(ui->xoaBtn, &QPushButton::clicked, this, &MauCongViecPage::onXoaMau);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &MauCongViecPage::onSearch);
    connect(ui->tenFilter, &QLineEdit::returnPressed, this, &MauCongViecPage::onSearch);
    connect(ui->cheDoFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MauCongViecPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &MauCongViecPage::refresh);
    connect(ui->table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { onSuaMau(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &MauCongViecPage::refresh);

    refresh();
}

MauCongViecPage::~MauCongViecPage() {
    delete ui;
}

void MauCongViecPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void MauCongViecPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = ui->tenFilter->text().trimmed();
    const QString cheDo = ui->cheDoFilter->currentData().toString();

    QList<Domain::MauCongViec> filtered;
    for (const auto &m : repo.mauCongViecs()) {
        if (!key.isEmpty() && !m.tenMau.contains(key, Qt::CaseInsensitive) && !m.noiDungMau.contains(key, Qt::CaseInsensitive)) {
            continue;
        }
        if (!cheDo.isEmpty() && m.cheDoDanhGia != cheDo) continue;
        filtered.push_back(m);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    ui->table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &m = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);

        const QString code = QStringLiteral("MCV-%1").arg(m.maMau, 3, 10, QLatin1Char('0'));
        const QColor modeColor = (m.cheDoDanhGia == QStringLiteral("CHATLUONG"))
            ? QColor(QStringLiteral("#0d3273"))
            : QColor(QStringLiteral("#166534"));

        AppUi::setCheckCell(ui->table, r, m.maMau);
        AppUi::setTextCell(ui->table, r, 1, code, Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, m.tenMau);
        AppUi::setTextCell(ui->table, r, 3, m.noiDungMau);
        AppUi::setTextCell(ui->table, r, 4, Domain::formatCheDoDanhGia(m.cheDoDanhGia), Qt::AlignCenter, modeColor);
    }
    AppUi::adjustTableColumns(ui->table, 3, true, 210);
}

void MauCongViecPage::onThemMau() {
    MauCongViecDialog dlg(std::nullopt, this);
    dlg.exec();
}

void MauCongViecPage::onSuaMau() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn mẫu"), QStringLiteral("Vui lòng chọn mẫu công việc cần sửa."));
        return;
    }
    if (const auto *m = Data::MockRepository::instance().findMauCongViec(id)) {
        MauCongViecDialog dlg(*m, this);
        dlg.exec();
    }
}

void MauCongViecPage::onXoaMau() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) return;
    if (QMessageBox::question(this, QStringLiteral("Xác nhận xóa"), QStringLiteral("Bạn có chắc muốn xóa mẫu công việc này?")) != QMessageBox::Yes) {
        return;
    }
    const auto res = Data::MockRepository::instance().xoaMauCongViec(id);
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể xóa"), res.message);
}

// ============================================================================
// 4. LichDinhKyPage
// ============================================================================

LichDinhKyPage::LichDinhKyPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::LichDinhKyPage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->donViFilter, true, false, false);
    ui->hoatDongFilter->addItem(QStringLiteral("-- Tất cả --"), -1);
    ui->hoatDongFilter->addItem(QStringLiteral("Đang hoạt động"), 1);
    ui->hoatDongFilter->addItem(QStringLiteral("Ngừng hoạt động"), 0);

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã lịch"), QStringLiteral("Tên mẫu"), QStringLiteral("Đơn vị"),
         QStringLiteral("Thứ"), QStringLiteral("Giờ bắt đầu"), QStringLiteral("Giờ kết thúc"),
         QStringLiteral("Từ ngày"), QStringLiteral("Đến ngày"), QStringLiteral("Hoạt động")},
        true,
        {34, 80, 195, 165, 85, 90, 90, 95, 100, 120},
        2);

    connect(ui->themBtn, &QPushButton::clicked, this, &LichDinhKyPage::onThemLich);
    connect(ui->suaBtn, &QPushButton::clicked, this, &LichDinhKyPage::onSuaLich);
    connect(ui->toggleBtn, &QPushButton::clicked, this, &LichDinhKyPage::onDaoTrangThai);
    connect(ui->sinhBtn, &QPushButton::clicked, this, &LichDinhKyPage::onSinhCongViec);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &LichDinhKyPage::onSearch);
    connect(ui->donViFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LichDinhKyPage::onSearch);
    connect(ui->hoatDongFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LichDinhKyPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &LichDinhKyPage::refresh);
    connect(ui->table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { onSuaLich(); });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &LichDinhKyPage::refresh);

    refresh();
}

LichDinhKyPage::~LichDinhKyPage() {
    delete ui;
}

void LichDinhKyPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void LichDinhKyPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const int dvId = ui->donViFilter->currentData().toInt();
    const int hdFilter = ui->hoatDongFilter->currentData().toInt();

    QList<Domain::LichDinhKy> filtered;
    for (const auto &l : repo.lichDinhKys()) {
        if (dvId > 0 && l.maDonVi != dvId) continue;
        if (hdFilter == 1 && !l.hoatDong) continue;
        if (hdFilter == 0 && l.hoatDong) continue;
        filtered.push_back(l);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    ui->table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &l = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);

        const auto *mau = repo.findMauCongViec(l.maMau);
        const QString code = QStringLiteral("LĐK-%1").arg(l.maLich, 3, 10, QLatin1Char('0'));

        AppUi::setCheckCell(ui->table, r, l.maLich);
        AppUi::setTextCell(ui->table, r, 1, code, Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, mau ? mau->tenMau : QString());
        AppUi::setTextCell(ui->table, r, 3, repo.tenDonViDayDu(l.maDonVi));
        AppUi::setTextCell(ui->table, r, 4, Domain::formatThuTrongTuan(l.thuTrongTuan), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 5, l.gioBatDau.toString(QStringLiteral("HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 6, l.gioKetThuc.toString(QStringLiteral("HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, l.tuNgay.toString(QStringLiteral("dd/MM/yyyy")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 8, l.denNgay.has_value() ? l.denNgay->toString(QStringLiteral("dd/MM/yyyy")) : QStringLiteral("Không giới hạn"), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 9, l.hoatDong ? QStringLiteral("Đang hoạt động") : QStringLiteral("Ngừng hoạt động"),
                           Qt::AlignCenter, l.hoatDong ? QColor(QStringLiteral("#15803d")) : QColor(QStringLiteral("#b91c1c")));
    }
    AppUi::adjustTableColumns(ui->table, 2, true, 170);
}

void LichDinhKyPage::onThemLich() {
    LichDinhKyDialog dlg(std::nullopt, this);
    dlg.exec();
}

void LichDinhKyPage::onSuaLich() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn lịch"), QStringLiteral("Vui lòng chọn lịch định kỳ cần sửa."));
        return;
    }
    if (const auto *l = Data::MockRepository::instance().findLichDinhKy(id)) {
        LichDinhKyDialog dlg(*l, this);
        dlg.exec();
    }
}

void LichDinhKyPage::onDaoTrangThai() {
    const int id = static_cast<int>(AppUi::activeRowId(ui->table));
    if (id <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn lịch"), QStringLiteral("Vui lòng chọn lịch định kỳ."));
        return;
    }
    const auto res = Data::MockRepository::instance().daoTrangThaiLichDinhKy(id);
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể đổi trạng thái"), res.message);
}

void LichDinhKyPage::onSinhCongViec() {
    SinhLichDialog dlg(this);
    dlg.exec();
}
