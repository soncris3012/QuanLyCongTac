#include "ui/pages/QuanTriPages.h"
#include "ui_NhatKyPage.h"
#include "ui_SaoLuuPage.h"
#include "ui_TaiKhoanPage.h"

#include "data/MockRepository.h"
#include "ui/dialogs/HeThongDialogs.h"
#include "ui/widgets/TableHelpers.h"

// ============================================================================
// TaiKhoanPage
// ============================================================================

TaiKhoanPage::TaiKhoanPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::TaiKhoanPage) {
    ui->setupUi(this);

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã TK"), QStringLiteral("Tên đăng nhập"),
         QStringLiteral("Số hiệu"), QStringLiteral("Họ và tên"), QStringLiteral("Đơn vị"),
         QStringLiteral("Số quyền"), QStringLiteral("Trạng thái")},
        true, {34, 65, 140, 85, 200, 180, 80, 120}, 4);

    AppUi::setupDataTable(
        ui->permTable,
        {QString(), QStringLiteral("Mã chức năng"), QStringLiteral("Tên chức năng"),
         QStringLiteral("Đơn vị phạm vi"), QStringLiteral("Bao gồm cấp dưới")},
        true, {34, 155, 290, 210, 140}, 2);

    ui->splitter->setStretchFactor(0, 7);
    ui->splitter->setStretchFactor(1, 4);

    connect(ui->themBtn, &QPushButton::clicked, this, &TaiKhoanPage::onThemTaiKhoan);
    connect(ui->khoaBtn, &QPushButton::clicked, this, &TaiKhoanPage::onDaoKhoa);
    connect(ui->capBtn, &QPushButton::clicked, this, &TaiKhoanPage::onCapQuyen);
    connect(ui->thuHoiBtn, &QPushButton::clicked, this, &TaiKhoanPage::onThuHoiQuyen);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &TaiKhoanPage::onSearch);
    connect(ui->keyFilter, &QLineEdit::returnPressed, this, &TaiKhoanPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &TaiKhoanPage::refresh);
    connect(ui->table, &QTableWidget::itemSelectionChanged, this, &TaiKhoanPage::refreshPermissions);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &TaiKhoanPage::refresh);

    refresh();
}

TaiKhoanPage::~TaiKhoanPage() { delete ui; }

void TaiKhoanPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void TaiKhoanPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = ui->keyFilter->text().trimmed();

    QList<Domain::TaiKhoan> filtered;
    for (const auto &tk : repo.taiKhoans()) {
        const auto *qn = repo.findQuanNhan(tk.maQuanNhan);
        if (!key.isEmpty()) {
            const QString target = QStringLiteral("%1 %2 %3").arg(tk.tenDangNhap, qn ? qn->hoTen : QString(), qn ? qn->soHieu : QString());
            if (!target.contains(key, Qt::CaseInsensitive)) continue;
        }
        filtered.push_back(tk);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    const int prev = static_cast<int>(AppUi::activeRowId(ui->table));
    ui->table->setRowCount(0);
    int restoreRow = -1;
    for (int i = start; i < end; ++i) {
        const auto &tk = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        if (tk.maTaiKhoan == prev) restoreRow = r;

        const auto *qn = repo.findQuanNhan(tk.maQuanNhan);
        const int dvId = qn ? repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan) : 0;
        int permCount = 0;
        for (const auto &cq : repo.capQuyens()) {
            if (cq.maTaiKhoan == tk.maTaiKhoan) ++permCount;
        }

        AppUi::setCheckCell(ui->table, r, tk.maTaiKhoan);
        AppUi::setTextCell(ui->table, r, 1, QString::number(tk.maTaiKhoan), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, tk.tenDangNhap);
        AppUi::setTextCell(ui->table, r, 3, qn ? qn->soHieu : QString(), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 4, qn ? qn->hoTen : QString());
        AppUi::setTextCell(ui->table, r, 5, repo.tenDonViDayDu(dvId));
        AppUi::setTextCell(ui->table, r, 6, QString::number(permCount), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, tk.khoa ? QStringLiteral("Đang khóa") : QStringLiteral("Hoạt động"),
                           Qt::AlignCenter, tk.khoa ? QColor(QStringLiteral("#b91c1c")) : QColor(QStringLiteral("#15803d")));
    }

    AppUi::adjustTableColumns(ui->table, 4, true, 175);
    if (restoreRow >= 0) ui->table->selectRow(restoreRow);
    else if (ui->table->rowCount() > 0) ui->table->selectRow(0);
    refreshPermissions();
}

void TaiKhoanPage::refreshPermissions() {
    ui->permTable->setRowCount(0);
    const int tkId = static_cast<int>(AppUi::activeRowId(ui->table));
    if (tkId <= 0) return;

    const auto &repo = Data::MockRepository::instance();
    for (const auto &cq : repo.capQuyens()) {
        if (cq.maTaiKhoan != tkId) continue;
        const int r = ui->permTable->rowCount();
        ui->permTable->insertRow(r);

        QString tenCN;
        for (const auto &cn : repo.chucNangs()) {
            if (cn.maChucNang == cq.maChucNang) { tenCN = cn.tenChucNang; break; }
        }
        const QString key = QStringLiteral("%1|%2").arg(cq.maChucNang).arg(cq.maDonViPhamVi);
        AppUi::setCheckCell(ui->permTable, r, r + 1, key);
        AppUi::setTextCell(ui->permTable, r, 1, cq.maChucNang);
        AppUi::setTextCell(ui->permTable, r, 2, tenCN);
        AppUi::setTextCell(ui->permTable, r, 3, repo.tenDonViDayDu(cq.maDonViPhamVi));
        AppUi::setTextCell(ui->permTable, r, 4, cq.baoGomCapDuoi ? QStringLiteral("Có") : QStringLiteral("Chỉ đơn vị này"), Qt::AlignCenter);
    }
    AppUi::adjustTableColumns(ui->permTable, 2, true, 180);
}

void TaiKhoanPage::onThemTaiKhoan() {
    TaiKhoanDialog dlg(this);
    dlg.exec();
}

void TaiKhoanPage::onDaoKhoa() {
    const int tkId = static_cast<int>(AppUi::activeRowId(ui->table));
    if (tkId <= 0) return;
    const auto res = Data::MockRepository::instance().daoKhoaTaiKhoan(tkId);
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể thao tác"), res.message);
}

void TaiKhoanPage::onCapQuyen() {
    const int tkId = static_cast<int>(AppUi::activeRowId(ui->table));
    if (tkId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn tài khoản"), QStringLiteral("Vui lòng chọn tài khoản cần cấp quyền."));
        return;
    }
    CapQuyenDialog dlg(tkId, this);
    dlg.exec();
}

void TaiKhoanPage::onThuHoiQuyen() {
    const int tkId = static_cast<int>(AppUi::activeRowId(ui->table));
    const QString key = AppUi::activeRowStrId(ui->permTable);
    const QStringList parts = key.split(QLatin1Char('|'));
    if (tkId <= 0 || parts.size() != 2) {
        AppUi::showOpError(this, QStringLiteral("Chưa chọn quyền"), QStringLiteral("Vui lòng chọn quyền cần thu hồi ở bảng phía dưới."));
        return;
    }
    const auto res = Data::MockRepository::instance().thuHoiQuyen(tkId, parts[0], parts[1].toInt());
    if (!res.ok) AppUi::showOpError(this, QStringLiteral("Không thể thu hồi"), res.message);
}

// ============================================================================
// NhatKyPage
// ============================================================================

NhatKyPage::NhatKyPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::NhatKyPage) {
    ui->setupUi(this);

    ui->loaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->loaiFilter->addItem(QStringLiteral("Kế hoạch / Công việc"), QStringLiteral("KE_HOACH"));
    ui->loaiFilter->addItem(QStringLiteral("Hồ sơ duyệt"), QStringLiteral("HO_SO"));
    ui->loaiFilter->addItem(QStringLiteral("Phân công"), QStringLiteral("PHAN_CONG"));
    ui->loaiFilter->addItem(QStringLiteral("Báo cáo / Đánh giá"), QStringLiteral("BAO_CAO"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã NK"), QStringLiteral("Thời điểm"), QStringLiteral("Tài khoản"),
         QStringLiteral("Loại thao tác"), QStringLiteral("Đối tượng"), QStringLiteral("Mã đối tượng"),
         QStringLiteral("Chi tiết")},
        true, {34, 65, 130, 145, 135, 145, 95, 320}, 7);

    connect(ui->csvBtn, &QPushButton::clicked, this, [this]() {
        AppUi::exportTableToCsv(this, ui->table, QStringLiteral("NhatKyThaoTac.csv"), true);
    });
    connect(ui->SearchBtn, &QPushButton::clicked, this, &NhatKyPage::onSearch);
    connect(ui->keyFilter, &QLineEdit::returnPressed, this, &NhatKyPage::onSearch);
    connect(ui->loaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &NhatKyPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &NhatKyPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &NhatKyPage::refresh);

    refresh();
}

NhatKyPage::~NhatKyPage() { delete ui; }

void NhatKyPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void NhatKyPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString key = ui->keyFilter->text().trimmed();
    const QString group = ui->loaiFilter->currentData().toString();

    const auto &allLogs = repo.nhatKys();
    QList<Domain::NhatKyThaoTac> filtered;
    for (int i = allLogs.size() - 1; i >= 0; --i) {
        const auto &nk = allLogs[i];
        if (!group.isEmpty() && !nk.doiTuong.contains(group, Qt::CaseInsensitive)) continue;
        const QString user = nk.maTaiKhoan.has_value() ? repo.tenNguoiDungTaiKhoan(*nk.maTaiKhoan) : QStringLiteral("Hệ thống");
        if (!key.isEmpty()) {
            const QString combined = QStringLiteral("%1 %2 %3 %4 %5").arg(user, nk.loaiThaoTac, nk.doiTuong, nk.maDoiTuong, nk.chiTiet);
            if (!combined.contains(key, Qt::CaseInsensitive)) continue;
        }
        filtered.push_back(nk);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    ui->table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &nk = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        const QString user = nk.maTaiKhoan.has_value() ? repo.tenNguoiDungTaiKhoan(*nk.maTaiKhoan) : QStringLiteral("Hệ thống");

        AppUi::setCheckCell(ui->table, r, nk.maNhatKy);
        AppUi::setTextCell(ui->table, r, 1, QString::number(nk.maNhatKy), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, nk.thoiDiem.toString(QStringLiteral("dd/MM/yyyy HH:mm:ss")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 3, user);
        AppUi::setTextCell(ui->table, r, 4, nk.loaiThaoTac, Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 5, nk.doiTuong);
        AppUi::setTextCell(ui->table, r, 6, nk.maDoiTuong, Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 7, nk.chiTiet);
    }
    AppUi::adjustTableColumns(ui->table, 7, true, 165);
}

// ============================================================================
// SaoLuuPage
// ============================================================================

SaoLuuPage::SaoLuuPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::SaoLuuPage) {
    ui->setupUi(this);

    ui->loaiFilter->addItem(QStringLiteral("-- Tất cả --"), QString());
    ui->loaiFilter->addItem(QStringLiteral("FULL"), QStringLiteral("FULL"));
    ui->loaiFilter->addItem(QStringLiteral("DIFF"), QStringLiteral("DIFF"));
    ui->loaiFilter->addItem(QStringLiteral("LOG"), QStringLiteral("LOG"));
    ui->loaiFilter->addItem(QStringLiteral("RESTORE"), QStringLiteral("RESTORE"));

    AppUi::setupDataTable(
        ui->table,
        {QString(), QStringLiteral("Mã lần"), QStringLiteral("Loại"), QStringLiteral("Người thực hiện"),
         QStringLiteral("Bắt đầu"), QStringLiteral("Kết thúc"), QStringLiteral("Kết quả"),
         QStringLiteral("Vị trí tệp"), QStringLiteral("Mã kiểm tra")},
        true, {34, 70, 80, 165, 125, 125, 105, 290, 145}, 7);

    connect(ui->ghiBtn, &QPushButton::clicked, this, &SaoLuuPage::onGhiNhan);
    connect(ui->SearchBtn, &QPushButton::clicked, this, &SaoLuuPage::onSearch);
    connect(ui->loaiFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SaoLuuPage::onSearch);
    connect(ui->pagination, &PaginationBar::paginationChanged, this, &SaoLuuPage::refresh);
    connect(&Data::MockRepository::instance(), &Data::MockRepository::dataChanged, this, &SaoLuuPage::refresh);

    refresh();
}

SaoLuuPage::~SaoLuuPage() { delete ui; }

void SaoLuuPage::onSearch() {
    ui->pagination->resetToFirstPage();
    refresh();
}

void SaoLuuPage::refresh() {
    const auto &repo = Data::MockRepository::instance();
    const QString loai = ui->loaiFilter->currentData().toString();

    QList<Domain::LichSuSaoLuu> filtered;
    for (int i = repo.lichSuSaoLuus().size() - 1; i >= 0; --i) {
        const auto &sl = repo.lichSuSaoLuus()[i];
        if (!loai.isEmpty() && sl.loai != loai) continue;
        filtered.push_back(sl);
    }

    ui->pagination->setTotalRecords(filtered.size());
    const int start = ui->pagination->startIndex();
    const int end = ui->pagination->endIndex(filtered.size());

    ui->table->setRowCount(0);
    for (int i = start; i < end; ++i) {
        const auto &sl = filtered[i];
        const int r = ui->table->rowCount();
        ui->table->insertRow(r);
        const bool ok = sl.thanhCong.value_or(true);
        AppUi::setCheckCell(ui->table, r, sl.maLan);
        AppUi::setTextCell(ui->table, r, 1, QString::number(sl.maLan), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 2, sl.loai, Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 3, sl.maTaiKhoan.has_value() ? repo.tenNguoiDungTaiKhoan(*sl.maTaiKhoan) : QStringLiteral("--"));
        AppUi::setTextCell(ui->table, r, 4, sl.batDau.toString(QStringLiteral("dd/MM/yyyy HH:mm")), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 5, sl.ketThuc.has_value() ? sl.ketThuc->toString(QStringLiteral("dd/MM/yyyy HH:mm")) : QStringLiteral("--"), Qt::AlignCenter);
        AppUi::setTextCell(ui->table, r, 6, ok ? QStringLiteral("Thành công") : QStringLiteral("Thất bại"),
                           Qt::AlignCenter, ok ? QColor(QStringLiteral("#15803d")) : QColor(QStringLiteral("#b91c1c")));
        AppUi::setTextCell(ui->table, r, 7, sl.viTriTep);
        AppUi::setTextCell(ui->table, r, 8, sl.maKiemTra);
    }
    AppUi::adjustTableColumns(ui->table, 7, true, 165);
}

void SaoLuuPage::onGhiNhan() {
    SaoLuuDialog dlg(this);
    dlg.exec();
}
