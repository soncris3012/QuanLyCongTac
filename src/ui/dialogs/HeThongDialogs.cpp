#include "ui/dialogs/HeThongDialogs.h"

#include "data/MockRepository.h"
#include "ui/widgets/TableHelpers.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>

namespace Ui {

namespace {

QHBoxLayout *createFooter(QDialog *dlg, const QString &okText, QPushButton **outOk = nullptr) {
    auto *lay = new QHBoxLayout();
    lay->addStretch(1);
    auto *okBtn = makeActionButton(okText, dlg, QStringLiteral("primary"));
    auto *cancelBtn = makeActionButton(QStringLiteral("Hủy bỏ"), dlg);
    QObject::connect(cancelBtn, &QPushButton::clicked, dlg, &QDialog::reject);
    lay->addWidget(okBtn);
    lay->addWidget(cancelBtn);
    if (outOk) *outOk = okBtn;
    return lay;
}

} // namespace

// ============================================================================
// LoginDialog
// ============================================================================

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Đăng nhập hệ thống"));
    setMinimumWidth(420);

    const auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *header = new QLabel(QStringLiteral("QUẢN LÝ CÔNG TÁC - TIỂU ĐOÀN 1"), this);
    header->setStyleSheet(QStringLiteral("color: #0d3273; font-size: 14px; font-weight: 700; padding-bottom: 4px;"));
    root->addWidget(header);

    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_quickAccountCombo = new QComboBox(this);
    for (const auto &tk : repo.taiKhoans()) {
        if (tk.khoa) continue;
        const auto *qn = repo.findQuanNhan(tk.maQuanNhan);
        const int dvId = qn ? repo.donViHienTaiCuaQuanNhan(qn->maQuanNhan) : 0;
        m_quickAccountCombo->addItem(
            QStringLiteral("%1 - %2 (%3)").arg(tk.tenDangNhap, qn ? qn->hoTen : QString(), repo.tenDonViDayDu(dvId)),
            tk.tenDangNhap);
    }

    m_userEdit = new QLineEdit(this);
    m_passEdit = new QLineEdit(this);
    m_passEdit->setEchoMode(QLineEdit::Password);
    m_passEdit->setText(QStringLiteral("123456"));

    form->addRow(QStringLiteral("Chọn nhanh tài khoản:"), m_quickAccountCombo);
    form->addRow(QStringLiteral("Tên đăng nhập (*):"), m_userEdit);
    form->addRow(QStringLiteral("Mật khẩu (*):"), m_passEdit);

    connect(m_quickAccountCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LoginDialog::onQuickSelectChanged);
    onQuickSelectChanged();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createFooter(this, QStringLiteral("Đăng nhập"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &LoginDialog::onAccept);
}

void LoginDialog::onQuickSelectChanged() {
    m_userEdit->setText(m_quickAccountCombo->currentData().toString());
}

void LoginDialog::onAccept() {
    const auto res = Data::MockRepository::instance().dangNhap(m_userEdit->text(), m_passEdit->text());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Đăng nhập không thành công"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// DoiMatKhauDialog
// ============================================================================

DoiMatKhauDialog::DoiMatKhauDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Đổi mật khẩu"));
    setMinimumWidth(400);

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_oldEdit = new QLineEdit(this);
    m_oldEdit->setEchoMode(QLineEdit::Password);
    m_newEdit = new QLineEdit(this);
    m_newEdit->setEchoMode(QLineEdit::Password);
    m_confirmEdit = new QLineEdit(this);
    m_confirmEdit->setEchoMode(QLineEdit::Password);

    form->addRow(QStringLiteral("Mật khẩu hiện tại (*):"), m_oldEdit);
    form->addRow(QStringLiteral("Mật khẩu mới (*):"), m_newEdit);
    form->addRow(QStringLiteral("Xác nhận mật khẩu (*):"), m_confirmEdit);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createFooter(this, QStringLiteral("Cập nhật"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &DoiMatKhauDialog::onAccept);
}

void DoiMatKhauDialog::onAccept() {
    if (m_newEdit->text() != m_confirmEdit->text()) {
        showOpError(this, QStringLiteral("Mật khẩu không khớp"), QStringLiteral("Mật khẩu mới và xác nhận mật khẩu không trùng nhau."));
        return;
    }
    const auto res = Data::MockRepository::instance().doiMatKhau(m_oldEdit->text(), m_newEdit->text());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể đổi mật khẩu"), res.message);
        return;
    }
    QMessageBox::information(this, QStringLiteral("Thành công"), res.message);
    accept();
}

// ============================================================================
// GioiThieuDialog & HuongDanDialog
// ============================================================================

GioiThieuDialog::GioiThieuDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Giới thiệu phần mềm"));
    setMinimumWidth(460);

    auto *root = new QVBoxLayout(this);
    root->setSpacing(10);

    auto *title = new QLabel(QStringLiteral("HỆ THỐNG QUẢN LÝ CÔNG TÁC\nTIỂU ĐOÀN 1 - HỌC VIỆN KỸ THUẬT QUÂN SỰ"), this);
    title->setStyleSheet(QStringLiteral("color: #0d3273; font-size: 14px; font-weight: 700;"));
    title->setAlignment(Qt::AlignCenter);

    auto *desc = new QLabel(QStringLiteral(
        "Phần mềm hỗ trợ quản lý kế hoạch công tác, giao việc định kỳ và đột xuất,\n"
        "điều phối phân công đơn vị - cá nhân, trình duyệt hồ sơ, báo cáo và đánh giá kết quả thực hiện.\n\n"
        "Phiên bản: 1.0.0\n"
        "Đơn vị sử dụng: Tiểu đoàn 1, Học viện Kỹ thuật quân sự."),
        this);
    desc->setWordWrap(true);
    desc->setAlignment(Qt::AlignCenter);

    auto *closeBtn = makeActionButton(QStringLiteral("Đóng"), this, QStringLiteral("primary"));
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    auto *btnRow = new QHBoxLayout();
    btnRow->addStretch(1);
    btnRow->addWidget(closeBtn);
    btnRow->addStretch(1);

    root->addWidget(title);
    root->addWidget(desc);
    root->addLayout(btnRow);
}

HuongDanDialog::HuongDanDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Hướng dẫn nghiệp vụ"));
    setMinimumSize(560, 380);

    auto *root = new QVBoxLayout(this);
    auto *txt = new QPlainTextEdit(this);
    txt->setReadOnly(true);
    txt->setPlainText(QStringLiteral(
        "1. Quy trình lập và trình duyệt Kế hoạch:\n"
        "   - Lập kế hoạch công tác và thêm các công việc thuộc kế hoạch.\n"
        "   - Kế hoạch phải có ít nhất 1 công việc trước khi trình hồ sơ.\n"
        "   - Sau khi trình hồ sơ, nội dung kế hoạch và công việc thuộc kế hoạch được đóng băng.\n\n"
        "2. Công việc thường xuyên và đột xuất:\n"
        "   - Công việc thường xuyên được sinh tự động từ Mẫu công việc và Lịch định kỳ.\n"
        "   - Chỉ công việc Đột xuất được trình hồ sơ đề xuất phê duyệt độc lập.\n\n"
        "3. Phân công đơn vị và cá nhân:\n"
        "   - Công việc phải ở trạng thái Đã phê duyệt (hoặc lịch thường xuyên đang hoạt động).\n"
        "   - Phải chỉ định đúng 1 đơn vị Chủ trì trước khi phân công các đơn vị Phối hợp.\n"
        "   - Khi giao quân nhân vào việc nhỏ, hệ thống tự kiểm tra xung đột lịch bận Cứng / Mềm.\n\n"
        "4. Báo cáo và Đánh giá:\n"
        "   - Báo cáo và đánh giá lưu vết theo từng lần mới, không sửa xóa lần cũ.\n"
        "   - Công việc chế độ Chất lượng khi đánh giá Hoàn thành bắt buộc chọn Mức đánh giá."));

    auto *closeBtn = makeActionButton(QStringLiteral("Đóng"), this, QStringLiteral("primary"));
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    auto *btnRow = new QHBoxLayout();
    btnRow->addStretch(1);
    btnRow->addWidget(closeBtn);

    root->addWidget(txt);
    root->addLayout(btnRow);
}

// ============================================================================
// DonViDialog
// ============================================================================

DonViDialog::DonViDialog(std::optional<Domain::DonVi> editItem, QWidget *parent)
    : QDialog(parent), m_editItem(std::move(editItem)) {
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật thông tin đơn vị")
                                          : QStringLiteral("Thêm đơn vị mới"));
    setMinimumWidth(460);

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_kyHieuEdit = new QLineEdit(this);
    m_tenEdit = new QLineEdit(this);

    m_capCombo = new QComboBox(this);
    m_capCombo->addItem(QStringLiteral("Tiểu đoàn"), QStringLiteral("TIEUDOAN"));
    m_capCombo->addItem(QStringLiteral("Đại đội"), QStringLiteral("DAIDOI"));
    m_capCombo->addItem(QStringLiteral("Trung đội"), QStringLiteral("TRUNGDOI"));
    m_capCombo->addItem(QStringLiteral("Lớp chuyên ngành"), QStringLiteral("LOPCN"));
    m_capCombo->addItem(QStringLiteral("Tiểu đội"), QStringLiteral("TIEUDOI"));
    m_capCombo->setCurrentIndex(3);

    m_chaCombo = new QComboBox(this);
    m_chaCombo->addItem(QStringLiteral("-- Cấp cao nhất (không có cha) --"), 0);
    const auto &repo = Data::MockRepository::instance();
    for (const auto &d : repo.donVis()) {
        m_chaCombo->addItem(repo.tenDonViDayDu(d.maDonVi), d.maDonVi);
    }

    m_hoatDongCheck = new QCheckBox(QStringLiteral("Đang hoạt động"), this);
    m_hoatDongCheck->setChecked(true);

    form->addRow(QStringLiteral("Ký hiệu (*):"), m_kyHieuEdit);
    form->addRow(QStringLiteral("Tên đơn vị (*):"), m_tenEdit);
    form->addRow(QStringLiteral("Cấp đơn vị (*):"), m_capCombo);
    form->addRow(QStringLiteral("Đơn vị cha:"), m_chaCombo);
    form->addRow(QStringLiteral("Trạng thái:"), m_hoatDongCheck);

    if (m_editItem.has_value()) {
        m_kyHieuEdit->setText(m_editItem->kyHieu);
        m_tenEdit->setText(m_editItem->tenDonVi);
        m_capCombo->setCurrentIndex(std::max(0, m_capCombo->findData(m_editItem->capDonVi)));
        if (m_editItem->maDonViCha.has_value()) {
            m_chaCombo->setCurrentIndex(std::max(0, m_chaCombo->findData(*m_editItem->maDonViCha)));
        }
        m_hoatDongCheck->setChecked(m_editItem->hoatDong);
    }

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createFooter(this, QStringLiteral("Lưu đơn vị"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &DonViDialog::onAccept);
}

void DonViDialog::onAccept() {
    Domain::DonVi dv = m_editItem.value_or(Domain::DonVi{});
    dv.kyHieu = m_kyHieuEdit->text();
    dv.tenDonVi = m_tenEdit->text();
    dv.capDonVi = m_capCombo->currentData().toString();
    const int chaId = m_chaCombo->currentData().toInt();
    dv.maDonViCha = (chaId > 0) ? std::optional<int>(chaId) : std::nullopt;
    dv.hoatDong = m_hoatDongCheck->isChecked();

    auto &repo = Data::MockRepository::instance();
    const auto res = m_editItem.has_value() ? repo.suaDonVi(dv) : repo.themDonVi(dv);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể lưu đơn vị"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// QuanNhanDialog
// ============================================================================

QuanNhanDialog::QuanNhanDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Thêm quân nhân mới"));
    setMinimumWidth(470);

    const auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_soHieuEdit = new QLineEdit(this);
    m_hoTenEdit = new QLineEdit(this);

    m_capBacCombo = new QComboBox(this);
    for (const auto &c : repo.capBacs()) m_capBacCombo->addItem(c.tenCapBac, c.maCapBac);

    m_chucVuCombo = new QComboBox(this);
    for (const auto &c : repo.chucVus()) m_chucVuCombo->addItem(c.tenChucVu, c.maChucVu);

    m_donViCombo = new QComboBox(this);
    populateDonViCombo(m_donViCombo, false, false, true);

    m_tuLucEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(8, 0)), this);
    m_tuLucEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_tuLucEdit->setCalendarPopup(true);

    form->addRow(QStringLiteral("Số hiệu (*):"), m_soHieuEdit);
    form->addRow(QStringLiteral("Họ và tên (*):"), m_hoTenEdit);
    form->addRow(QStringLiteral("Cấp bậc (*):"), m_capBacCombo);
    form->addRow(QStringLiteral("Chức vụ (*):"), m_chucVuCombo);
    form->addRow(QStringLiteral("Đơn vị công tác (*):"), m_donViCombo);
    form->addRow(QStringLiteral("Ngày bắt đầu (*):"), m_tuLucEdit);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createFooter(this, QStringLiteral("Thêm quân nhân"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &QuanNhanDialog::onAccept);
}

void QuanNhanDialog::onAccept() {
    Domain::QuanNhan qn;
    qn.soHieu = m_soHieuEdit->text();
    qn.hoTen = m_hoTenEdit->text();
    qn.maCapBac = m_capBacCombo->currentData().toInt();
    qn.maChucVu = m_chucVuCombo->currentData().toInt();
    qn.hoatDong = true;

    const auto res = Data::MockRepository::instance().themQuanNhan(
        qn, m_donViCombo->currentData().toInt(), m_tuLucEdit->dateTime());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể thêm quân nhân"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// DieuChuyenDialog
// ============================================================================

DieuChuyenDialog::DieuChuyenDialog(int maQuanNhan, QWidget *parent)
    : QDialog(parent), m_maQuanNhan(maQuanNhan) {
    setWindowTitle(QStringLiteral("Điều chuyển đơn vị công tác"));
    setMinimumWidth(460);

    const auto &repo = Data::MockRepository::instance();
    const auto *qn = repo.findQuanNhan(maQuanNhan);
    const int curDv = repo.donViHienTaiCuaQuanNhan(maQuanNhan);

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    auto *qnLbl = new QLabel(qn ? QStringLiteral("%1 - %2").arg(qn->soHieu, qn->hoTen) : QString(), this);
    qnLbl->setStyleSheet(QStringLiteral("font-weight: 600; color: #0d3273;"));

    auto *curLbl = new QLabel(repo.tenDonViDayDu(curDv), this);

    m_donViMoiCombo = new QComboBox(this);
    populateDonViCombo(m_donViMoiCombo, false, false, true);

    m_thoiDiemEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(8, 0)), this);
    m_thoiDiemEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_thoiDiemEdit->setCalendarPopup(true);

    form->addRow(QStringLiteral("Quân nhân:"), qnLbl);
    form->addRow(QStringLiteral("Đơn vị hiện tại:"), curLbl);
    form->addRow(QStringLiteral("Đơn vị mới (*):"), m_donViMoiCombo);
    form->addRow(QStringLiteral("Thời điểm điều chuyển (*):"), m_thoiDiemEdit);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createFooter(this, QStringLiteral("Xác nhận điều chuyển"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &DieuChuyenDialog::onAccept);
}

void DieuChuyenDialog::onAccept() {
    const auto res = Data::MockRepository::instance().dieuChuyenQuanNhan(
        m_maQuanNhan, m_donViMoiCombo->currentData().toInt(), m_thoiDiemEdit->dateTime());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể điều chuyển"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// TaiKhoanDialog
// ============================================================================

TaiKhoanDialog::TaiKhoanDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Tạo tài khoản mới"));
    setMinimumWidth(470);

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("Tìm số hiệu hoặc họ tên..."));
    m_quanNhanCombo = new QComboBox(this);
    onFilterPersonnel(QString());

    m_userEdit = new QLineEdit(this);
    m_passEdit = new QLineEdit(this);
    m_passEdit->setEchoMode(QLineEdit::Password);
    m_passEdit->setText(QStringLiteral("123456"));

    form->addRow(QStringLiteral("Tìm quân nhân:"), m_searchEdit);
    form->addRow(QStringLiteral("Quân nhân (*):"), m_quanNhanCombo);
    form->addRow(QStringLiteral("Tên đăng nhập (*):"), m_userEdit);
    form->addRow(QStringLiteral("Mật khẩu khởi tạo (*):"), m_passEdit);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &TaiKhoanDialog::onFilterPersonnel);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createFooter(this, QStringLiteral("Tạo tài khoản"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &TaiKhoanDialog::onAccept);
}

void TaiKhoanDialog::onFilterPersonnel(const QString &keyword) {
    m_quanNhanCombo->clear();
    const auto &repo = Data::MockRepository::instance();
    const QString key = keyword.trimmed();
    int added = 0;
    for (const auto &qn : repo.quanNhans()) {
        if (!qn.hoatDong) continue;
        const QString lbl = QStringLiteral("%1 - %2 (%3)")
                                .arg(qn.soHieu, qn.hoTen, repo.tenDonViDayDu(repo.donViHienTaiCuaQuanNhan(qn.maQuanNhan)));
        if (!key.isEmpty() && !lbl.contains(key, Qt::CaseInsensitive)) continue;
        m_quanNhanCombo->addItem(lbl, qn.maQuanNhan);
        if (++added >= 100 && key.isEmpty()) break;
    }
}

void TaiKhoanDialog::onAccept() {
    const auto res = Data::MockRepository::instance().themTaiKhoan(
        m_quanNhanCombo->currentData().toInt(), m_userEdit->text(), m_passEdit->text());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể tạo tài khoản"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// CapQuyenDialog
// ============================================================================

CapQuyenDialog::CapQuyenDialog(int maTaiKhoan, QWidget *parent)
    : QDialog(parent), m_maTaiKhoan(maTaiKhoan) {
    setWindowTitle(QStringLiteral("Cấp quyền theo phạm vi đơn vị"));
    setMinimumWidth(470);

    const auto &repo = Data::MockRepository::instance();
    const auto *tk = repo.findTaiKhoan(maTaiKhoan);

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    auto *tkLbl = new QLabel(tk ? tk->tenDangNhap : QString(), this);
    tkLbl->setStyleSheet(QStringLiteral("font-weight: 600; color: #0d3273;"));

    m_chucNangCombo = new QComboBox(this);
    for (const auto &cn : repo.chucNangs()) {
        m_chucNangCombo->addItem(QStringLiteral("%1 - %2").arg(cn.maChucNang, cn.tenChucNang), cn.maChucNang);
    }

    m_donViCombo = new QComboBox(this);
    populateDonViCombo(m_donViCombo, false, false, true);

    m_baoGomCapDuoiCheck = new QCheckBox(QStringLiteral("Bao gồm các đơn vị cấp dưới"), this);
    m_baoGomCapDuoiCheck->setChecked(true);

    form->addRow(QStringLiteral("Tài khoản:"), tkLbl);
    form->addRow(QStringLiteral("Chức năng (*):"), m_chucNangCombo);
    form->addRow(QStringLiteral("Đơn vị phạm vi (*):"), m_donViCombo);
    form->addRow(QString(), m_baoGomCapDuoiCheck);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createFooter(this, QStringLiteral("Cấp quyền"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &CapQuyenDialog::onAccept);
}

void CapQuyenDialog::onAccept() {
    Domain::CapQuyen cq;
    cq.maTaiKhoan = m_maTaiKhoan;
    cq.maChucNang = m_chucNangCombo->currentData().toString();
    cq.maDonViPhamVi = m_donViCombo->currentData().toInt();
    cq.baoGomCapDuoi = m_baoGomCapDuoiCheck->isChecked();

    const auto res = Data::MockRepository::instance().capQuyen(cq);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể cấp quyền"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// SaoLuuDialog
// ============================================================================

SaoLuuDialog::SaoLuuDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Ghi nhận sao lưu / phục hồi dữ liệu"));
    setMinimumWidth(480);

    const auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_loaiCombo = new QComboBox(this);
    m_loaiCombo->addItem(QStringLiteral("FULL (Sao lưu toàn phần)"), QStringLiteral("FULL"));
    m_loaiCombo->addItem(QStringLiteral("DIFF (Sao lưu khác biệt)"), QStringLiteral("DIFF"));
    m_loaiCombo->addItem(QStringLiteral("LOG (Sao lưu nhật ký giao dịch)"), QStringLiteral("LOG"));
    m_loaiCombo->addItem(QStringLiteral("RESTORE (Phục hồi dữ liệu)"), QStringLiteral("RESTORE"));

    m_batDauEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(22, 0)), this);
    m_batDauEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_batDauEdit->setCalendarPopup(true);

    m_ketThucEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(22, 5)), this);
    m_ketThucEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_ketThucEdit->setCalendarPopup(true);

    m_thanhCongCheck = new QCheckBox(QStringLiteral("Thực hiện thành công"), this);
    m_thanhCongCheck->setChecked(true);

    m_viTriEdit = new QLineEdit(QStringLiteral("D:/Backup/QLKeHoachCongTac_%1.bak")
                                    .arg(repo.currentSystemDate().toString("yyyyMMdd")), this);
    m_maKiemTraEdit = new QLineEdit(QStringLiteral("SHA256:9F21C8A04E72"), this);

    form->addRow(QStringLiteral("Loại tác vụ (*):"), m_loaiCombo);
    form->addRow(QStringLiteral("Bắt đầu (*):"), m_batDauEdit);
    form->addRow(QStringLiteral("Kết thúc (*):"), m_ketThucEdit);
    form->addRow(QStringLiteral("Trạng thái:"), m_thanhCongCheck);
    form->addRow(QStringLiteral("Vị trí tệp (*):"), m_viTriEdit);
    form->addRow(QStringLiteral("Mã kiểm tra:"), m_maKiemTraEdit);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createFooter(this, QStringLiteral("Ghi nhận"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &SaoLuuDialog::onAccept);
}

void SaoLuuDialog::onAccept() {
    const auto res = Data::MockRepository::instance().ghiNhanSaoLuu(
        m_loaiCombo->currentData().toString(), m_batDauEdit->dateTime(), m_ketThucEdit->dateTime(),
        m_thanhCongCheck->isChecked(), m_viTriEdit->text(), m_maKiemTraEdit->text());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể ghi nhận sao lưu"), res.message);
        return;
    }
    accept();
}

} // namespace Ui
