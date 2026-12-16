#include "ui/dialogs/HeThongDialogs.h"
#include "ui_CapQuyenDialog.h"
#include "ui_DieuChuyenDialog.h"
#include "ui_DoiMatKhauDialog.h"
#include "ui_DonViDialog.h"
#include "ui_GioiThieuDialog.h"
#include "ui_HuongDanDialog.h"
#include "ui_LoginDialog.h"
#include "ui_QuanNhanDialog.h"
#include "ui_SaoLuuDialog.h"
#include "ui_TaiKhoanDialog.h"

#include "data/MockRepository.h"
#include "ui/widgets/TableHelpers.h"

#include <QMessageBox>
#include <algorithm>

// ============================================================================
// LoginDialog
// ============================================================================

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::LoginDialog) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    for (const auto &tk : repo.taiKhoans()) {
        if (tk.khoa) continue;
        const auto *qn = repo.findQuanNhan(tk.maQuanNhan);
        const int dvId = qn ? repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan) : 0;
        ui->quickAccountCombo->addItem(
            QStringLiteral("%1 - %2 (%3)").arg(tk.tenDangNhap, qn ? qn->hoTen : QString(), repo.tenDonViDayDu(dvId)),
            tk.tenDangNhap);
    }

    connect(ui->quickAccountCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LoginDialog::onQuickSelectChanged);
    connect(ui->okBtn, &QPushButton::clicked, this, &LoginDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    onQuickSelectChanged();
}

LoginDialog::~LoginDialog() { delete ui; }

void LoginDialog::onQuickSelectChanged() {
    ui->userEdit->setText(ui->quickAccountCombo->currentData().toString());
}

void LoginDialog::onAccept() {
    const auto res = Data::MockRepository::instance().dangNhap(ui->userEdit->text(), ui->passEdit->text());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Đăng nhập không thành công"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// DoiMatKhauDialog
// ============================================================================

DoiMatKhauDialog::DoiMatKhauDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::DoiMatKhauDialog) {
    ui->setupUi(this);
    connect(ui->okBtn, &QPushButton::clicked, this, &DoiMatKhauDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

DoiMatKhauDialog::~DoiMatKhauDialog() { delete ui; }

void DoiMatKhauDialog::onAccept() {
    if (ui->newEdit->text() != ui->confirmEdit->text()) {
        AppUi::showOpError(this, QStringLiteral("Mật khẩu không khớp"), QStringLiteral("Mật khẩu mới và xác nhận mật khẩu không trùng nhau."));
        return;
    }
    const auto res = Data::MockRepository::instance().doiMatKhau(ui->oldEdit->text(), ui->newEdit->text());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể đổi mật khẩu"), res.message);
        return;
    }
    QMessageBox::information(this, QStringLiteral("Thành công"), res.message);
    accept();
}

// ============================================================================
// GioiThieuDialog & HuongDanDialog
// ============================================================================

GioiThieuDialog::GioiThieuDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::GioiThieuDialog) {
    ui->setupUi(this);
    connect(ui->closeBtn, &QPushButton::clicked, this, &QDialog::accept);
}

GioiThieuDialog::~GioiThieuDialog() { delete ui; }

HuongDanDialog::HuongDanDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::HuongDanDialog) {
    ui->setupUi(this);
    connect(ui->closeBtn, &QPushButton::clicked, this, &QDialog::accept);
}

HuongDanDialog::~HuongDanDialog() { delete ui; }

// ============================================================================
// DonViDialog
// ============================================================================

DonViDialog::DonViDialog(std::optional<Domain::DonVi> editItem, QWidget *parent)
    : QDialog(parent), ui(new Ui::DonViDialog), m_editItem(std::move(editItem)) {
    ui->setupUi(this);
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật thông tin đơn vị")
                                          : QStringLiteral("Thêm đơn vị mới"));

    ui->capCombo->addItem(QStringLiteral("Tiểu đoàn"), QStringLiteral("TIEUDOAN"));
    ui->capCombo->addItem(QStringLiteral("Đại đội"), QStringLiteral("DAIDOI"));
    ui->capCombo->addItem(QStringLiteral("Trung đội"), QStringLiteral("TRUNGDOI"));
    ui->capCombo->addItem(QStringLiteral("Lớp chuyên ngành"), QStringLiteral("LOPCN"));
    ui->capCombo->addItem(QStringLiteral("Tiểu đội"), QStringLiteral("TIEUDOI"));
    ui->capCombo->setCurrentIndex(3);

    ui->chaCombo->addItem(QStringLiteral("-- Cấp cao nhất (không có cha) --"), 0);
    const auto &repo = Data::MockRepository::instance();
    for (const auto &d : repo.donVis()) {
        ui->chaCombo->addItem(repo.tenDonViDayDu(d.maDonVi), d.maDonVi);
    }

    if (m_editItem.has_value()) {
        ui->kyHieuEdit->setText(m_editItem->kyHieu);
        ui->tenEdit->setText(m_editItem->tenDonVi);
        ui->capCombo->setCurrentIndex(std::max(0, ui->capCombo->findData(m_editItem->capDonVi)));
        if (m_editItem->maDonViCha.has_value()) {
            ui->chaCombo->setCurrentIndex(std::max(0, ui->chaCombo->findData(*m_editItem->maDonViCha)));
        }
        ui->hoatDongCheck->setChecked(m_editItem->hoatDong);
    }

    connect(ui->okBtn, &QPushButton::clicked, this, &DonViDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

DonViDialog::~DonViDialog() { delete ui; }

void DonViDialog::onAccept() {
    Domain::DonVi dv = m_editItem.value_or(Domain::DonVi{});
    dv.kyHieu = ui->kyHieuEdit->text();
    dv.tenDonVi = ui->tenEdit->text();
    dv.capDonVi = ui->capCombo->currentData().toString();
    const int chaId = ui->chaCombo->currentData().toInt();
    dv.maDonViCha = (chaId > 0) ? std::optional<int>(chaId) : std::nullopt;
    dv.hoatDong = ui->hoatDongCheck->isChecked();

    auto &repo = Data::MockRepository::instance();
    const auto res = m_editItem.has_value() ? repo.suaDonVi(dv) : repo.themDonVi(dv);
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể lưu đơn vị"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// QuanNhanDialog
// ============================================================================

QuanNhanDialog::QuanNhanDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::QuanNhanDialog) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    for (const auto &c : repo.capBacs()) ui->capBacCombo->addItem(c.tenCapBac, c.maCapBac);
    for (const auto &c : repo.chucVus()) ui->chucVuCombo->addItem(c.tenChucVu, c.maChucVu);
    AppUi::populateDonViCombo(ui->donViCombo, false, false, true);
    ui->tuLucEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(8, 0)));

    connect(ui->okBtn, &QPushButton::clicked, this, &QuanNhanDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

QuanNhanDialog::~QuanNhanDialog() { delete ui; }

void QuanNhanDialog::onAccept() {
    Domain::QuanNhan qn;
    qn.soHieu = ui->soHieuEdit->text();
    qn.hoTen = ui->hoTenEdit->text();
    qn.maCapBac = ui->capBacCombo->currentData().toInt();
    qn.maChucVu = ui->chucVuCombo->currentData().toInt();
    qn.hoatDong = true;

    const auto res = Data::MockRepository::instance().themQuanNhan(
        qn, ui->donViCombo->currentData().toInt(), ui->tuLucEdit->dateTime());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể thêm quân nhân"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// DieuChuyenDialog
// ============================================================================

DieuChuyenDialog::DieuChuyenDialog(int maQuanNhan, QWidget *parent)
    : QDialog(parent), ui(new Ui::DieuChuyenDialog), m_maQuanNhan(maQuanNhan) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    const auto *qn = repo.findQuanNhan(maQuanNhan);
    const int curDv = repo.donViHienTaiCuaQuanNhan(maQuanNhan);

    ui->qnLabel->setText(qn ? QStringLiteral("%1 - %2").arg(qn->soHieu, qn->hoTen) : QString());
    ui->curLabel->setText(repo.tenDonViDayDu(curDv));
    AppUi::populateDonViCombo(ui->donViMoiCombo, false, false, true);
    ui->thoiDiemEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(8, 0)));

    connect(ui->okBtn, &QPushButton::clicked, this, &DieuChuyenDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

DieuChuyenDialog::~DieuChuyenDialog() { delete ui; }

void DieuChuyenDialog::onAccept() {
    const auto res = Data::MockRepository::instance().dieuChuyenQuanNhan(
        m_maQuanNhan, ui->donViMoiCombo->currentData().toInt(), ui->thoiDiemEdit->dateTime());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể điều chuyển"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// TaiKhoanDialog
// ============================================================================

TaiKhoanDialog::TaiKhoanDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::TaiKhoanDialog) {
    ui->setupUi(this);
    onFilterPersonnel(QString());

    connect(ui->searchEdit, &QLineEdit::textChanged, this, &TaiKhoanDialog::onFilterPersonnel);
    connect(ui->okBtn, &QPushButton::clicked, this, &TaiKhoanDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

TaiKhoanDialog::~TaiKhoanDialog() { delete ui; }

void TaiKhoanDialog::onFilterPersonnel(const QString &keyword) {
    ui->quanNhanCombo->clear();
    const auto &repo = Data::MockRepository::instance();
    const QString key = keyword.trimmed();
    int added = 0;
    for (const auto &qn : repo.quanNhans()) {
        if (!qn.hoatDong) continue;
        const QString lbl = QStringLiteral("%1 - %2 (%3)")
                                .arg(qn.soHieu, qn.hoTen, repo.tenDonViDayDu(repo.donViHienTaiCuaQuanNhan(qn.maQuanNhan)));
        if (!key.isEmpty() && !lbl.contains(key, Qt::CaseInsensitive)) continue;
        ui->quanNhanCombo->addItem(lbl, qn.maQuanNhan);
        if (++added >= 100 && key.isEmpty()) break;
    }
}

void TaiKhoanDialog::onAccept() {
    const auto res = Data::MockRepository::instance().themTaiKhoan(
        ui->quanNhanCombo->currentData().toInt(), ui->userEdit->text(), ui->passEdit->text());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể tạo tài khoản"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// CapQuyenDialog
// ============================================================================

CapQuyenDialog::CapQuyenDialog(int maTaiKhoan, QWidget *parent)
    : QDialog(parent), ui(new Ui::CapQuyenDialog), m_maTaiKhoan(maTaiKhoan) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    const auto *tk = repo.findTaiKhoan(maTaiKhoan);
    ui->tkLabel->setText(tk ? tk->tenDangNhap : QString());
    for (const auto &cn : repo.chucNangs()) {
        ui->chucNangCombo->addItem(QStringLiteral("%1 - %2").arg(cn.maChucNang, cn.tenChucNang), cn.maChucNang);
    }
    AppUi::populateDonViCombo(ui->donViCombo, false, false, true);

    connect(ui->okBtn, &QPushButton::clicked, this, &CapQuyenDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

CapQuyenDialog::~CapQuyenDialog() { delete ui; }

void CapQuyenDialog::onAccept() {
    Domain::CapQuyen cq;
    cq.maTaiKhoan = m_maTaiKhoan;
    cq.maChucNang = ui->chucNangCombo->currentData().toString();
    cq.maDonViPhamVi = ui->donViCombo->currentData().toInt();
    cq.baoGomCapDuoi = ui->baoGomCapDuoiCheck->isChecked();

    const auto res = Data::MockRepository::instance().capQuyen(cq);
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể cấp quyền"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// SaoLuuDialog
// ============================================================================

SaoLuuDialog::SaoLuuDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::SaoLuuDialog) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    ui->loaiCombo->addItem(QStringLiteral("FULL (Sao lưu toàn phần)"), QStringLiteral("FULL"));
    ui->loaiCombo->addItem(QStringLiteral("DIFF (Sao lưu khác biệt)"), QStringLiteral("DIFF"));
    ui->loaiCombo->addItem(QStringLiteral("LOG (Sao lưu nhật ký giao dịch)"), QStringLiteral("LOG"));
    ui->loaiCombo->addItem(QStringLiteral("RESTORE (Phục hồi dữ liệu)"), QStringLiteral("RESTORE"));
    ui->batDauEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(22, 0)));
    ui->ketThucEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(22, 5)));
    ui->viTriEdit->setText(QStringLiteral("D:/Backup/QLKeHoachCongTac_%1.bak")
                               .arg(repo.currentSystemDate().toString("yyyyMMdd")));

    connect(ui->okBtn, &QPushButton::clicked, this, &SaoLuuDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

SaoLuuDialog::~SaoLuuDialog() { delete ui; }

void SaoLuuDialog::onAccept() {
    const auto res = Data::MockRepository::instance().ghiNhanSaoLuu(
        ui->loaiCombo->currentData().toString(), ui->batDauEdit->dateTime(), ui->ketThucEdit->dateTime(),
        ui->thanhCongCheck->isChecked(), ui->viTriEdit->text(), ui->maKiemTraEdit->text());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể ghi nhận sao lưu"), res.message);
        return;
    }
    accept();
}
