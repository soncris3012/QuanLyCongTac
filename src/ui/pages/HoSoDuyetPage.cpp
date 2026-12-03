#include "ui/pages/HoSoDuyetPage.h"
#include "ui_HoSoDuyetPage.h"

#include "data/MockRepository.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

HoSoDuyetPage::HoSoDuyetPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::HoSoDuyetPage) {
    ui->setupUi(this);

    AppUi::populateDonViCombo(ui->dvChoFilter, true, true, false);
    ui->trangThaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->trangThaiFilter->addItem(QStringLiteral("Đang trình"), QStringLiteral("Đang trình"));
    ui->trangThaiFilter->addItem(QStringLiteral("Đã phê duyệt"), QStringLiteral("Đã phê duyệt"));
    ui->trangThaiFilter->addItem(QStringLiteral("Từ chối"), QStringLiteral("Từ chối"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã hồ sơ"), QStringLiteral("Loại đối tượng"),
         QStringLiteral("Số & Tên đối tượng"), QStringLiteral("Người trình"),
         QStringLiteral("Đơn vị nhận đầu"), QStringLiteral("Đơn vị đang chờ"),
         QStringLiteral("Thời điểm trình"), QStringLiteral("Trạng thái")},
        true, {34, 80, 125, 250, 165, 145, 145, 120, 115}, 3);

    AppUi::setupDataTable(
        ui->historyTable,
        {QStringLiteral("Bước"), QStringLiteral("Đơn vị xử lý"), QStringLiteral("Người xử lý"),
         QStringLiteral("Hành động"), QStringLiteral("Đơn vị nhận"), QStringLiteral("Thời điểm"),
         QStringLiteral("Ý kiến xử lý")},
        false, {55, 150, 175, 120, 150, 125, 280}, 6);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 4);

    connect(ui->tiepNhanBtn, &QPushButton::clicked, this, [this]() { onAction(QStringLiteral("TIEPNHAN")); });
    connect(ui->chuyenBtn, &QPushButton::clicked, this, [this]() { onAction(QStringLiteral("CHUYEN")); });
    connect(ui->duyetBtn, &QPushButton::clicked, this, [this]() { onAction(QStringLiteral("DUYET")); });
    connect(ui->tuChoiBtn, &QPushButton::clicked, this, [this]() { onAction(QStringLiteral("TUCHOI")); });
    connect(ui->SearchBtn, &QPushButton::clicked, this, &HoSoDuyetPage::onSearch);
    connect(ui->keyFilter, &QLineEdit::returnPressed, this, &HoSoDuyetPage::onSearch);
    connect(ui->dvChoFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &HoSoDuyetPage::onSearch);
    connect(ui->trangThaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &HoSoDuyetPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &HoSoDuyetPage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, [this]() {
        updateActionButtons();
        refreshHistory();
    });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &HoSoDuyetPage::refresh);

    refresh();
}

HoSoDuyetPage::~HoSoDuyetPage() { delete ui; }

void HoSoDuyetPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void HoSoDuyetPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = ui->keyFilter->text().trimmed();
    const int dvChoFilter = ui->dvChoFilter->currentData().toInt();
    const QString stFilter = ui->trangThaiFilter->currentData().toString();

    QList<Domain::HoSoDeXuat> filtered;
    for (const auto &hs : repo.hoSoDeXuats()) {
        const auto st = repo.trangThaiHoSoCuaHoSo(hs.maHoSo);
        if (dvChoFilter > 0 && st.maDonViDangCho != dvChoFilter) continue;
        if (!stFilter.isEmpty() && st.tenTrangThaiHienThi != stFilter) continue;

        QString targetName;
        if (hs.maKeHoach.has_value()) {
            if (const auto *kh = repo.findKeHoach(*hs.maKeHoach)) {
                targetName = QStringLiteral("%1 - %2").arg(kh->soKeHoach, kh->tenKeHoach);
            }
        } else if (hs.maCongViec.has_value()) {
            if (const auto *cv = repo.findCongViec(*hs.maCongViec)) {
                targetName = QStringLiteral("%1 - %2").arg(cv->soCongViec, cv->tenCongViec);
            }
        }
        if (!key.isEmpty() && !targetName.contains(key, Qt::CaseInsensitive)) continue;
        filtered.push_back(hs);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const qint64 prev = AppUi::activeRowId(ui->table);
    ui->table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &hs = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        if (hs.maHoSo == prev) restoreRow = r;

        const auto st = repo.trangThaiHoSoCuaHoSo(hs.maHoSo);
        QString loaiObj = hs.maKeHoach.has_value() ? QStringLiteral("Kế hoạch") : QStringLiteral("Công việc đột xuất");
        QString objDesc;
        if (hs.maKeHoach.has_value()) {
            if (const auto *kh = repo.findKeHoach(*hs.maKeHoach)) objDesc = QStringLiteral("%1 - %2").arg(kh->soKeHoach, kh->tenKeHoach);
        } else if (hs.maCongViec.has_value()) {
            if (const auto *cv = repo.findCongViec(*hs.maCongViec)) objDesc = QStringLiteral("%1 - %2").arg(cv->soCongViec, cv->tenCongViec);
        }

        QColor stColor(QStringLiteral("#b45309"));
        if (st.tenTrangThaiHienThi == QStringLiteral("Đã phê duyệt")) stColor = QColor(QStringLiteral("#15803d"));
        else if (st.tenTrangThaiHienThi == QStringLiteral("Từ chối")) stColor = QColor(QStringLiteral("#b91c1c"));

        AppUi::setCheckCell(ui->table, r, hs.maHoSo);
        AppUi::setTextCell(ui->table, r, 1, QStringLiteral("HS-%1").arg(hs.maHoSo, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, loaiObj, Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 3, objDesc);
        AppUi::setTextCell(ui->table, r, 4, repo.tenNguoiDungTaiKhoan(hs.maNguoiTrinh));
        AppUi::setTextCell(ui->table, r, 5, repo.tenDonViDayDu(hs.maDonViNhanDau));
        AppUi::setTextCell(ui->table, r, 6, st.maDonViDangCho > 0 ? repo.tenDonViDayDu(st.maDonViDangCho) : QStringLiteral("--"));
        AppUi::setTextCell(ui->table, r, 7, hs.trinhLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 8, st.tenTrangThaiHienThi, Qt::AlignCenter, stColor);
    }

    AppUi::adjustTableColumns(ui->table, 3, true, 165);
    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);
    updateActionButtons();
    refreshHistory();
}

void HoSoDuyetPage::updateActionButtons() {
    const qint64 hsId = AppUi::activeRowId(ui->table);
    if (hsId <= 0) {
        ui->tiepNhanBtn->setEnabled(false);
        ui->chuyenBtn->setEnabled(false);
        ui->duyetBtn->setEnabled(false);
        ui->tuChoiBtn->setEnabled(false);
        return;
    }
    const auto &repo = Data::MockRepository::instance();
    const auto st = repo.trangThaiHoSoCuaHoSo(hsId);
    const bool closed = (st.hanhDongCuoi == QStringLiteral("DUYET") || st.hanhDongCuoi == QStringLiteral("TUCHOI"));
    const auto *dvCho = repo.findDonVi(st.maDonViDangCho);
    const bool hasParent = dvCho && dvCho->maDonViCha.has_value();

    ui->tiepNhanBtn->setEnabled(!closed && st.hanhDongCuoi != QStringLiteral("TIEPNHAN"));
    ui->chuyenBtn->setEnabled(!closed && hasParent);
    ui->duyetBtn->setEnabled(!closed);
    ui->tuChoiBtn->setEnabled(!closed);
}

void HoSoDuyetPage::refreshHistory() {
    ui->historyTable->setRowCount(0);
    const qint64 hsId = AppUi::activeRowId(ui->table);
    if (hsId <= 0) return;

    const auto &repo = Data::MockRepository::instance();
    for (const auto &ls : repo.lichSuCuaHoSo(hsId)) {
        const int r = ui->historyTable->rowCount();
        ui->historyTable->insertRow(r);
        AppUi::setTextCell(ui->historyTable, r, 0, QString::number(ls.soBuoc), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 1, repo.tenDonViDayDu(ls.maDonViXuLy));
        AppUi::setTextCell(ui->historyTable, r, 2, repo.tenNguoiDungTaiKhoan(ls.maNguoiXuLy));
        AppUi::setTextCell(ui->historyTable, r, 3, Domain::formatHanhDongDuyet(ls.hanhDong), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 4, ls.maDonViNhan.has_value() ? repo.tenDonViDayDu(*ls.maDonViNhan) : QStringLiteral("--"));
        AppUi::setTextCell(ui->historyTable, r, 5, ls.thoiDiem.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->historyTable, r, 6, ls.yKien);
    }
    AppUi::adjustTableColumns(ui->historyTable, 6, false, 165);
}

void HoSoDuyetPage::onAction(const QString &actionCode) {
    const qint64 hsId = AppUi::activeRowId(ui->table);
    if (hsId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn hồ sơ"), QStringLiteral("Vui lòng chọn hồ sơ cần xử lý."));
        return;
    }
    XuLyHoSoDialog dlg(hsId, actionCode, this);
    dlg.exec();
}
