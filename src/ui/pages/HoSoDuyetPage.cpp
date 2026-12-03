#include "ui/pages/HoSoDuyetPage.h"

#include "data/MockRepository.h"
#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui/widgets/TableHelpers.h"

#include <QLabel>
#include <QSplitter>
#include <QTabWidget>
#include <QVBoxLayout>

namespace Ui {

HoSoDuyetPage::HoSoDuyetPage(QWidget *parent)
    : QWidget(parent) {
    auto shell = createStandardPageShell(this, QStringLiteral("HỒ SƠ ĐỀ XUẤT & PHÊ DUYỆT"));

    m_tiepNhanBtn = makeActionButton(QStringLiteral("Tiếp nhận"), this);
    m_chuyenBtn = makeActionButton(QStringLiteral("Chuyển cấp trên"), this);
    m_duyetBtn = makeActionButton(QStringLiteral("Phê duyệt"), this);
    m_tuChoiBtn = makeActionButton(QStringLiteral("Từ chối"), this);
    shell.actionLayout->addWidget(m_tiepNhanBtn);
    shell.actionLayout->addWidget(m_chuyenBtn);
    shell.actionLayout->addWidget(m_duyetBtn);
    shell.actionLayout->addWidget(m_tuChoiBtn);

    m_keyFilter = new QLineEdit(this);
    m_keyFilter->setPlaceholderText(QStringLiteral("Tìm số/tên kế hoạch hoặc công việc..."));
    m_keyFilter->setMinimumWidth(200);

    m_dvChoFilter = new QComboBox(this);
    populateDonViCombo(m_dvChoFilter, true, true, false);

    m_trangThaiFilter = new QComboBox(this);
    m_trangThaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    m_trangThaiFilter->addItem(QStringLiteral("Đang trình"), QStringLiteral("Đang trình"));
    m_trangThaiFilter->addItem(QStringLiteral("Đã phê duyệt"), QStringLiteral("Đã phê duyệt"));
    m_trangThaiFilter->addItem(QStringLiteral("Từ chối"), QStringLiteral("Từ chối"));

    auto *searchBtn = makeSearchButton(this);

    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Nội dung:"), this));
    shell.filterLayout->addWidget(m_keyFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Đơn vị đang chờ:"), this));
    shell.filterLayout->addWidget(m_dvChoFilter);
    shell.filterLayout->addWidget(new QLabel(QStringLiteral("Trạng thái:"), this));
    shell.filterLayout->addWidget(m_trangThaiFilter);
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
        {QString(), QStringLiteral("Mã hồ sơ"), QStringLiteral("Loại đối tượng"),
         QStringLiteral("Số & Tên đối tượng"), QStringLiteral("Người trình"),
         QStringLiteral("Đơn vị nhận đầu"), QStringLiteral("Đơn vị đang chờ"),
         QStringLiteral("Thời điểm trình"), QStringLiteral("Trạng thái")},
        true, {34, 80, 125, 250, 165, 145, 145, 120, 115}, 3);

    m_pagination = new PaginationBar(topPane);
    topLay->addWidget(m_table, 1);
    topLay->addWidget(m_pagination);

    auto *tabs = new QTabWidget(splitter);
    m_historyTable = new QTableWidget(tabs);
    setupDataTable(
        m_historyTable,
        {QStringLiteral("Bước"), QStringLiteral("Đơn vị xử lý"), QStringLiteral("Người xử lý"),
         QStringLiteral("Hành động"), QStringLiteral("Đơn vị nhận"), QStringLiteral("Thời điểm"),
         QStringLiteral("Ý kiến xử lý")},
        false, {55, 150, 175, 120, 150, 125, 280}, 6);
    tabs->addTab(m_historyTable, QStringLiteral("Lịch sử duyệt hồ sơ"));

    splitter->addWidget(topPane);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    shell.bodyLayout->addWidget(splitter, 1);

    connect(m_tiepNhanBtn, &QPushButton::clicked, this, [this]() { onAction(QStringLiteral("TIEPNHAN")); });
    connect(m_chuyenBtn, &QPushButton::clicked, this, [this]() { onAction(QStringLiteral("CHUYEN")); });
    connect(m_duyetBtn, &QPushButton::clicked, this, [this]() { onAction(QStringLiteral("DUYET")); });
    connect(m_tuChoiBtn, &QPushButton::clicked, this, [this]() { onAction(QStringLiteral("TUCHOI")); });
    connect(searchBtn, &QPushButton::clicked, this, &HoSoDuyetPage::onSearch);
    connect(m_keyFilter, &QLineEdit::returnPressed, this, &HoSoDuyetPage::onSearch);
    connect(m_dvChoFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &HoSoDuyetPage::onSearch);
    connect(m_trangThaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &HoSoDuyetPage::onSearch);
    connect(m_pagination, &PaginationBar::paginationChanged, this, &HoSoDuyetPage::refresh);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, [this]() {
        updateActionButtons();
        refreshHistory();
    });
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &HoSoDuyetPage::refresh);

    refresh();
}

void HoSoDuyetPage::onSearch() {
    m_pagination->resetToFirstPage();
    refresh();
}

void HoSoDuyetPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = m_keyFilter->text().trimmed();
    const int dvChoFilter = m_dvChoFilter->currentData().toInt();
    const QString stFilter = m_trangThaiFilter->currentData().toString();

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

    m_pagination->setTotalRecords(filtered.size());
    const int start = m_pagination->startIndex();
    const int end = m_pagination->endIndex(filtered.size());

    const qint64 prev = activeRowId(m_table);
    m_table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &hs = filtered[i];
        const int r = m_table->rowCount();
        m_table->insertRow(r);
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

        setCheckCell(m_table, r, hs.maHoSo);
        setTextCell(m_table, r, 1, QStringLiteral("HS-%1").arg(hs.maHoSo, 3, 10, QLatin1Char('0')), Qt::AlignCenter);
        setTextCell(m_table, r, 2, loaiObj, Qt::AlignCenter);
        setTextCell(m_table, r, 3, objDesc);
        setTextCell(m_table, r, 4, repo.tenNguoiDungTaiKhoan(hs.maNguoiTrinh));
        setTextCell(m_table, r, 5, repo.tenDonViDayDu(hs.maDonViNhanDau));
        setTextCell(m_table, r, 6, st.maDonViDangCho > 0 ? repo.tenDonViDayDu(st.maDonViDangCho) : QStringLiteral("--"));
        setTextCell(m_table, r, 7, hs.trinhLuc.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_table, r, 8, st.tenTrangThaiHienThi, Qt::AlignCenter, stColor);
    }

    adjustTableColumns(m_table, 3, true, 165);
    if (restoreRow >= 0) m_table->selectRow(restoreRow);
    else if (m_table->rowCount() > 0) m_table->selectRow(0);
    updateActionButtons();
    refreshHistory();
}

void HoSoDuyetPage::updateActionButtons() {
    const qint64 hsId = activeRowId(m_table);
    if (hsId <= 0) {
        m_tiepNhanBtn->setEnabled(false);
        m_chuyenBtn->setEnabled(false);
        m_duyetBtn->setEnabled(false);
        m_tuChoiBtn->setEnabled(false);
        return;
    }
    const auto &repo = Data::MockRepository::instance();
    const auto st = repo.trangThaiHoSoCuaHoSo(hsId);
    const bool closed = (st.hanhDongCuoi == QStringLiteral("DUYET") || st.hanhDongCuoi == QStringLiteral("TUCHOI"));
    const auto *dvCho = repo.findDonVi(st.maDonViDangCho);
    const bool hasParent = dvCho && dvCho->maDonViCha.has_value();

    m_tiepNhanBtn->setEnabled(!closed && st.hanhDongCuoi != QStringLiteral("TIEPNHAN"));
    m_chuyenBtn->setEnabled(!closed && hasParent);
    m_duyetBtn->setEnabled(!closed);
    m_tuChoiBtn->setEnabled(!closed);
}

void HoSoDuyetPage::refreshHistory() {
    m_historyTable->setRowCount(0);
    const qint64 hsId = activeRowId(m_table);
    if (hsId <= 0) return;

    const auto &repo = Data::MockRepository::instance();
    for (const auto &ls : repo.lichSuCuaHoSo(hsId)) {
        const int r = m_historyTable->rowCount();
        m_historyTable->insertRow(r);
        setTextCell(m_historyTable, r, 0, QString::number(ls.soBuoc), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 1, repo.tenDonViDayDu(ls.maDonViXuLy));
        setTextCell(m_historyTable, r, 2, repo.tenNguoiDungTaiKhoan(ls.maNguoiXuLy));
        setTextCell(m_historyTable, r, 3, Domain::formatHanhDongDuyet(ls.hanhDong), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 4, ls.maDonViNhan.has_value() ? repo.tenDonViDayDu(*ls.maDonViNhan) : QStringLiteral("--"));
        setTextCell(m_historyTable, r, 5, ls.thoiDiem.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        setTextCell(m_historyTable, r, 6, ls.yKien);
    }
    adjustTableColumns(m_historyTable, 6, false, 165);
}

void HoSoDuyetPage::onAction(const QString &actionCode) {
    const qint64 hsId = activeRowId(m_table);
    if (hsId <= 0) {
        showOpError(this, QStringLiteral("Chưa chọn hồ sơ"), QStringLiteral("Vui lòng chọn hồ sơ cần xử lý."));
        return;
    }
    XuLyHoSoDialog dlg(hsId, actionCode, this);
    dlg.exec();
}

} // namespace Ui
