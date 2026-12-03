#include "ui/dialogs/NghiepVuDialogs.h"

#include "data/MockRepository.h"
#include "ui/widgets/TableHelpers.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

namespace Ui {

namespace {

QHBoxLayout *makeFooter(QDialog *dlg, const QString &okText, QPushButton **outOk = nullptr) {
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

void fillPersonnelCombo(QComboBox *combo, const QString &filter, int unitFilter = 0) {
    const int prev = combo->currentData().toInt();
    combo->blockSignals(true);
    combo->clear();
    const auto &repo = Data::MockRepository::instance();
    const QList<int> unitScope = unitFilter > 0 ? repo.layConChauDonVi(unitFilter, true) : QList<int>{};
    const QString key = filter.trimmed();
    int added = 0;
    for (const auto &qn : repo.quanNhans()) {
        if (!qn.hoatDong) continue;
        const int dvId = repo.donViHienTaiCuaQuanNhan(qn.maQuanNhan);
        if (!unitScope.isEmpty() && !unitScope.contains(dvId)) continue;
        const QString dvName = repo.tenDonViDayDu(dvId);
        const QString label = QStringLiteral("%1 - %2 (%3)").arg(qn.soHieu, qn.hoTen, dvName);
        if (!key.isEmpty() && !label.contains(key, Qt::CaseInsensitive)) continue;
        combo->addItem(label, qn.maQuanNhan);
        if (++added >= 150 && key.isEmpty() && unitFilter == 0) break;
    }
    if (prev > 0) {
        const int idx = combo->findData(prev);
        if (idx >= 0) combo->setCurrentIndex(idx);
    }
    combo->blockSignals(false);
}

} // namespace

// ============================================================================
// PhanCongDonViDialog
// ============================================================================

PhanCongDonViDialog::PhanCongDonViDialog(int defaultCongViecId,
                                         std::optional<Domain::PhanCongDonVi> editItem,
                                         QWidget *parent)
    : QDialog(parent), m_editItem(std::move(editItem)) {
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật phân công đơn vị")
                                          : QStringLiteral("Phân công đơn vị thực hiện"));
    setMinimumWidth(520);

    const auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_congViecCombo = new QComboBox(this);
    for (const auto &cv : repo.congViecs()) {
        if (!m_editItem.has_value() && !repo.isCongViecDuocPhanCong(cv.maCongViec)) continue;
        m_congViecCombo->addItem(QStringLiteral("%1 - %2").arg(cv.soCongViec, cv.tenCongViec), cv.maCongViec);
    }

    m_donViNhanCombo = new QComboBox(this);
    populateDonViCombo(m_donViNhanCombo, false, false, true);

    m_vaiTroCombo = new QComboBox(this);
    m_vaiTroCombo->addItem(QStringLiteral("Chủ trì"), QStringLiteral("CHUTRI"));
    m_vaiTroCombo->addItem(QStringLiteral("Phối hợp"), QStringLiteral("PHOIHOP"));

    m_nguoiPhuTrachCombo = new QComboBox(this);
    m_nguoiPhuTrachCombo->addItem(QStringLiteral("-- Chưa chỉ định --"), 0);
    for (const auto &qn : repo.quanNhans()) {
        if (!qn.hoatDong) continue;
        if (qn.soHieu.startsWith(QStringLiteral("CB-")) || qn.maChucVu >= 4) {
            m_nguoiPhuTrachCombo->addItem(QStringLiteral("%1 - %2").arg(qn.soHieu, qn.hoTen), qn.maQuanNhan);
        }
    }

    m_noiDungEdit = new QPlainTextEdit(this);
    m_noiDungEdit->setMinimumHeight(90);

    form->addRow(QStringLiteral("Công việc (*):"), m_congViecCombo);
    form->addRow(QStringLiteral("Đơn vị nhận (*):"), m_donViNhanCombo);
    form->addRow(QStringLiteral("Vai trò (*):"), m_vaiTroCombo);
    form->addRow(QStringLiteral("Người phụ trách:"), m_nguoiPhuTrachCombo);
    form->addRow(QStringLiteral("Nội dung phân việc (*):"), m_noiDungEdit);

    if (m_editItem.has_value()) {
        m_congViecCombo->setCurrentIndex(std::max(0, m_congViecCombo->findData(m_editItem->maCongViec)));
        m_donViNhanCombo->setCurrentIndex(std::max(0, m_donViNhanCombo->findData(m_editItem->maDonVi)));
        m_vaiTroCombo->setCurrentIndex(std::max(0, m_vaiTroCombo->findData(m_editItem->vaiTro)));
        if (m_editItem->maNguoiPhuTrach.has_value()) {
            m_nguoiPhuTrachCombo->setCurrentIndex(std::max(0, m_nguoiPhuTrachCombo->findData(*m_editItem->maNguoiPhuTrach)));
        }
        m_noiDungEdit->setPlainText(m_editItem->noiDungPhanViec);
        m_congViecCombo->setEnabled(false);
        m_donViNhanCombo->setEnabled(false);
        m_vaiTroCombo->setEnabled(false);
    } else if (defaultCongViecId > 0) {
        const int idx = m_congViecCombo->findData(defaultCongViecId);
        if (idx >= 0) m_congViecCombo->setCurrentIndex(idx);
        bool hasChuTri = false;
        for (const auto &pc : repo.phanCongCuaCongViec(defaultCongViecId)) {
            if (pc.vaiTro == QStringLiteral("CHUTRI")) hasChuTri = true;
        }
        if (hasChuTri) m_vaiTroCombo->setCurrentIndex(1);
    }

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, m_editItem.has_value() ? QStringLiteral("Lưu thay đổi") : QStringLiteral("Phân công"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &PhanCongDonViDialog::onAccept);
}

void PhanCongDonViDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int maCV = m_congViecCombo->currentData().toInt();
    const int maDV = m_donViNhanCombo->currentData().toInt();
    const int qnId = m_nguoiPhuTrachCombo->currentData().toInt();
    std::optional<int> phuTrach = (qnId > 0) ? std::optional<int>(qnId) : std::nullopt;

    const auto res = m_editItem.has_value()
        ? repo.suaPhanCongDonVi(maCV, maDV, m_noiDungEdit->toPlainText(), phuTrach)
        : repo.phanCongDonVi(maCV, maDV, m_vaiTroCombo->currentData().toString(), m_noiDungEdit->toPlainText(), phuTrach);

    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể phân công đơn vị"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// ViecNhoDialog
// ============================================================================

ViecNhoDialog::ViecNhoDialog(int defaultCongViecId, int defaultDonViId, QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Chia việc nhỏ trong phân công đơn vị"));
    setMinimumWidth(520);

    const auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_assignCombo = new QComboBox(this);
    for (const auto &pc : repo.phanCongDonVis()) {
        if (!repo.isCongViecDuocPhanCong(pc.maCongViec)) continue;
        const auto *cv = repo.findCongViec(pc.maCongViec);
        if (!cv) continue;
        const QString key = QStringLiteral("%1:%2").arg(pc.maCongViec).arg(pc.maDonVi);
        m_assignCombo->addItem(QStringLiteral("%1 - %2 | %3 (%4)")
                                   .arg(cv->soCongViec, cv->tenCongViec, repo.tenDonViDayDu(pc.maDonVi),
                                        Domain::formatVaiTro(pc.vaiTro)),
                               key);
    }

    if (defaultCongViecId > 0 && defaultDonViId > 0) {
        const int idx = m_assignCombo->findData(QStringLiteral("%1:%2").arg(defaultCongViecId).arg(defaultDonViId));
        if (idx >= 0) m_assignCombo->setCurrentIndex(idx);
    }

    m_chaCombo = new QComboBox(this);
    m_tenEdit = new QLineEdit(this);
    m_batDauEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(8, 0)), this);
    m_batDauEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_batDauEdit->setCalendarPopup(true);

    m_ketThucEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(10, 0)), this);
    m_ketThucEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_ketThucEdit->setCalendarPopup(true);

    m_noiDungEdit = new QPlainTextEdit(this);
    m_noiDungEdit->setMinimumHeight(80);

    form->addRow(QStringLiteral("Phân công đơn vị (*):"), m_assignCombo);
    form->addRow(QStringLiteral("Việc nhỏ cha:"), m_chaCombo);
    form->addRow(QStringLiteral("Tên việc nhỏ (*):"), m_tenEdit);
    form->addRow(QStringLiteral("Bắt đầu (*):"), m_batDauEdit);
    form->addRow(QStringLiteral("Kết thúc (*):"), m_ketThucEdit);
    form->addRow(QStringLiteral("Nội dung (*):"), m_noiDungEdit);

    connect(m_assignCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViecNhoDialog::onAssignmentChanged);
    onAssignmentChanged();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Tạo việc nhỏ"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &ViecNhoDialog::onAccept);
}

void ViecNhoDialog::onAssignmentChanged() {
    m_chaCombo->clear();
    m_chaCombo->addItem(QStringLiteral("-- Việc nhỏ cấp gốc --"), 0);
    const QStringList parts = m_assignCombo->currentData().toString().split(QLatin1Char(':'));
    if (parts.size() != 2) return;
    const int cvId = parts[0].toInt();
    const int dvId = parts[1].toInt();
    const auto &repo = Data::MockRepository::instance();
    for (const auto &v : repo.viecNhos()) {
        if (v.maCongViec == cvId && v.maDonVi == dvId) {
            m_chaCombo->addItem(v.tenViecNho, v.maViecNho);
        }
    }
    if (const auto *cv = repo.findCongViec(cvId)) {
        m_batDauEdit->setDateTime(cv->batDau);
        m_ketThucEdit->setDateTime(cv->ketThuc);
    }
}

void ViecNhoDialog::onAccept() {
    const QStringList parts = m_assignCombo->currentData().toString().split(QLatin1Char(':'));
    if (parts.size() != 2) {
        showOpError(this, QStringLiteral("Thiếu thông tin"), QStringLiteral("Chưa có phân công đơn vị hợp lệ để chia việc nhỏ."));
        return;
    }
    Domain::ViecNho vn;
    vn.maCongViec = parts[0].toInt();
    vn.maDonVi = parts[1].toInt();
    const int chaId = m_chaCombo->currentData().toInt();
    if (chaId > 0) vn.maViecNhoCha = chaId;
    vn.tenViecNho = m_tenEdit->text();
    vn.noiDung = m_noiDungEdit->toPlainText();
    vn.batDau = m_batDauEdit->dateTime();
    vn.ketThuc = m_ketThucEdit->dateTime();

    const auto res = Data::MockRepository::instance().chiaViecNho(vn);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể chia việc nhỏ"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// PhanCongCaNhanDialog
// ============================================================================

PhanCongCaNhanDialog::PhanCongCaNhanDialog(int maViecNho, QWidget *parent)
    : QDialog(parent), m_maViecNho(maViecNho) {
    setWindowTitle(QStringLiteral("Phân công cá nhân thực hiện việc nhỏ"));
    setMinimumWidth(520);

    const auto &repo = Data::MockRepository::instance();
    const auto *vn = repo.findViecNho(maViecNho);

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    QString vnInfo = vn ? QStringLiteral("%1 (%2 - %3)")
                              .arg(vn->tenViecNho, vn->batDau.toString("dd/MM/yyyy HH:mm"), vn->ketThuc.toString("dd/MM/yyyy HH:mm"))
                        : QString();
    auto *vnLabel = new QLabel(vnInfo, this);
    vnLabel->setStyleSheet(QStringLiteral("font-weight: 600; color: #0d3273;"));
    vnLabel->setWordWrap(true);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("Nhập số hiệu hoặc họ tên để lọc quân nhân..."));
    m_quanNhanCombo = new QComboBox(this);
    fillPersonnelCombo(m_quanNhanCombo, QString(), 0);

    m_conflictLabel = new QLabel(this);
    m_conflictLabel->setWordWrap(true);

    form->addRow(QStringLiteral("Việc nhỏ:"), vnLabel);
    form->addRow(QStringLiteral("Tìm quân nhân:"), m_searchEdit);
    form->addRow(QStringLiteral("Chọn quân nhân (*):"), m_quanNhanCombo);
    form->addRow(QStringLiteral("Kiểm tra lịch bận:"), m_conflictLabel);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &PhanCongCaNhanDialog::onFilterPersonnel);
    connect(m_quanNhanCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PhanCongCaNhanDialog::updateConflictBanner);
    updateConflictBanner();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Giao việc"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &PhanCongCaNhanDialog::onAccept);
}

void PhanCongCaNhanDialog::onFilterPersonnel(const QString &keyword) {
    fillPersonnelCombo(m_quanNhanCombo, keyword, 0);
    updateConflictBanner();
}

void PhanCongCaNhanDialog::updateConflictBanner() {
    const auto &repo = Data::MockRepository::instance();
    const auto *vn = repo.findViecNho(m_maViecNho);
    const int qnId = m_quanNhanCombo->currentData().toInt();
    if (!vn || qnId <= 0) {
        m_conflictLabel->clear();
        return;
    }
    const auto xd = repo.kiemTraXungDot(qnId, vn->batDau, vn->ketThuc, m_maViecNho);
    if (xd.mucDo == QStringLiteral("CUNG")) {
        m_conflictLabel->setText(QStringLiteral("CHẶN (Xung đột CỨNG): %1").arg(xd.chiTiet));
        m_conflictLabel->setStyleSheet(QStringLiteral("color: #b91c1c; font-weight: 700;"));
    } else if (xd.mucDo == QStringLiteral("MEM")) {
        m_conflictLabel->setText(QStringLiteral("CẢNH BÁO (Xung đột MỀM): %1").arg(xd.chiTiet));
        m_conflictLabel->setStyleSheet(QStringLiteral("color: #b45309; font-weight: 600;"));
    } else {
        m_conflictLabel->setText(QStringLiteral("Không ghi nhận xung đột lịch bận."));
        m_conflictLabel->setStyleSheet(QStringLiteral("color: #15803d; font-weight: 600;"));
    }
}

void PhanCongCaNhanDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int qnId = m_quanNhanCombo->currentData().toInt();
    if (qnId <= 0) {
        showOpError(this, QStringLiteral("Thiếu thông tin"), QStringLiteral("Vui lòng chọn quân nhân."));
        return;
    }
    auto res = repo.phanCongCaNhan(m_maViecNho, qnId, false);
    if (!res.ok && res.requiresSoftConflictConfirm) {
        const auto reply = QMessageBox::question(
            this,
            QStringLiteral("Xác nhận cho phép xung đột mềm"),
            res.message,
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No);
        if (reply == QMessageBox::Yes) {
            res = repo.phanCongCaNhan(m_maViecNho, qnId, true);
        } else {
            return;
        }
    }
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể phân công cá nhân"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// LichBanDialog
// ============================================================================

LichBanDialog::LichBanDialog(int defaultQuanNhanId, QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Ghi nhận lịch bận quân nhân"));
    setMinimumWidth(500);

    const auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("Lọc quân nhân theo số hiệu hoặc họ tên..."));
    m_quanNhanCombo = new QComboBox(this);
    fillPersonnelCombo(m_quanNhanCombo, QString(), 0);
    if (defaultQuanNhanId > 0) {
        const int idx = m_quanNhanCombo->findData(defaultQuanNhanId);
        if (idx >= 0) m_quanNhanCombo->setCurrentIndex(idx);
    }

    m_loaiCombo = new QComboBox(this);
    m_loaiCombo->addItem(QStringLiteral("CỨNG (Chặn tuyệt đối không giao việc)"), QStringLiteral("CUNG"));
    m_loaiCombo->addItem(QStringLiteral("MỀM (Cảnh báo, cho phép xác nhận)"), QStringLiteral("MEM"));

    m_batDauEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(8, 0)), this);
    m_batDauEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_batDauEdit->setCalendarPopup(true);

    m_ketThucEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(11, 0)), this);
    m_ketThucEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_ketThucEdit->setCalendarPopup(true);

    m_lyDoEdit = new QPlainTextEdit(this);
    m_lyDoEdit->setMinimumHeight(80);

    form->addRow(QStringLiteral("Tìm quân nhân:"), m_searchEdit);
    form->addRow(QStringLiteral("Quân nhân (*):"), m_quanNhanCombo);
    form->addRow(QStringLiteral("Loại lịch bận (*):"), m_loaiCombo);
    form->addRow(QStringLiteral("Từ lúc (*):"), m_batDauEdit);
    form->addRow(QStringLiteral("Đến lúc (*):"), m_ketThucEdit);
    form->addRow(QStringLiteral("Lý do bận (*):"), m_lyDoEdit);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &LichBanDialog::onFilterPersonnel);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Lưu lịch bận"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &LichBanDialog::onAccept);
}

void LichBanDialog::onFilterPersonnel(const QString &keyword) {
    fillPersonnelCombo(m_quanNhanCombo, keyword, 0);
}

void LichBanDialog::onAccept() {
    Domain::LichBan lb;
    lb.maQuanNhan = m_quanNhanCombo->currentData().toInt();
    lb.loaiBan = m_loaiCombo->currentData().toString();
    lb.batDau = m_batDauEdit->dateTime();
    lb.ketThuc = m_ketThucEdit->dateTime();
    lb.lyDo = m_lyDoEdit->toPlainText();

    const auto res = Data::MockRepository::instance().themLichBan(lb);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể thêm lịch bận"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// XuLyHoSoDialog
// ============================================================================

XuLyHoSoDialog::XuLyHoSoDialog(qint64 maHoSo, const QString &defaultAction, QWidget *parent)
    : QDialog(parent), m_maHoSo(maHoSo) {
    setWindowTitle(QStringLiteral("Xử lý hồ sơ đề xuất phê duyệt"));
    setMinimumWidth(480);

    const auto &repo = Data::MockRepository::instance();
    const auto st = repo.trangThaiHoSoCuaHoSo(maHoSo);
    m_maDonViXuLy = st.maDonViDangCho;
    if (const auto *dv = repo.findDonVi(m_maDonViXuLy)) {
        m_maDonViCha = dv->maDonViCha;
    }

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    auto *dvXlLabel = new QLabel(repo.tenDonViDayDu(m_maDonViXuLy), this);
    dvXlLabel->setStyleSheet(QStringLiteral("font-weight: 600; color: #0d3273;"));

    m_hanhDongCombo = new QComboBox(this);
    m_hanhDongCombo->addItem(QStringLiteral("Tiếp nhận hồ sơ"), QStringLiteral("TIEPNHAN"));
    if (m_maDonViCha.has_value()) {
        m_hanhDongCombo->addItem(QStringLiteral("Chuyển lên đơn vị cha trực tiếp"), QStringLiteral("CHUYEN"));
    }
    m_hanhDongCombo->addItem(QStringLiteral("Phê duyệt"), QStringLiteral("DUYET"));
    m_hanhDongCombo->addItem(QStringLiteral("Từ chối"), QStringLiteral("TUCHOI"));

    if (!defaultAction.isEmpty()) {
        const int idx = m_hanhDongCombo->findData(defaultAction);
        if (idx >= 0) m_hanhDongCombo->setCurrentIndex(idx);
    }

    m_dvNhanLabel = new QLabel(m_maDonViCha.has_value() ? repo.tenDonViDayDu(*m_maDonViCha) : QStringLiteral("-- Không có đơn vị cha --"), this);
    m_yKienEdit = new QPlainTextEdit(this);
    m_yKienEdit->setMinimumHeight(85);

    form->addRow(QStringLiteral("Đơn vị đang xử lý:"), dvXlLabel);
    form->addRow(QStringLiteral("Hành động (*):"), m_hanhDongCombo);
    form->addRow(QStringLiteral("Đơn vị nhận (khi chuyển):"), m_dvNhanLabel);
    form->addRow(QStringLiteral("Ý kiến xử lý:"), m_yKienEdit);

    connect(m_hanhDongCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &XuLyHoSoDialog::onActionChanged);
    onActionChanged();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Xác nhận xử lý"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &XuLyHoSoDialog::onAccept);
}

void XuLyHoSoDialog::onActionChanged() {
    const bool isChuyen = (m_hanhDongCombo->currentData().toString() == QStringLiteral("CHUYEN"));
    m_dvNhanLabel->setEnabled(isChuyen);
}

void XuLyHoSoDialog::onAccept() {
    const QString hd = m_hanhDongCombo->currentData().toString();
    const std::optional<int> dvNhan = (hd == QStringLiteral("CHUYEN")) ? m_maDonViCha : std::nullopt;
    const auto res = Data::MockRepository::instance().xuLyHoSo(m_maHoSo, m_maDonViXuLy, hd, dvNhan, m_yKienEdit->toPlainText());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể xử lý hồ sơ"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// BaoCaoTapTheDialog
// ============================================================================

BaoCaoTapTheDialog::BaoCaoTapTheDialog(int maCongViec, int maDonVi, QWidget *parent)
    : QDialog(parent), m_maCongViec(maCongViec), m_maDonVi(maDonVi) {
    setWindowTitle(QStringLiteral("Nộp báo cáo tập thể (Lần mới)"));
    setMinimumWidth(490);

    const auto &repo = Data::MockRepository::instance();
    const auto *cv = repo.findCongViec(maCongViec);
    const auto *latest = repo.baoCaoTapTheMoiNhat(maCongViec, maDonVi);
    const int nextLan = latest ? (latest->lanBaoCao + 1) : 1;

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    auto *infoLbl = new QLabel(QStringLiteral("%1 | %2 | Lần báo cáo: %3")
                                   .arg(cv ? cv->tenCongViec : QString(), repo.tenDonViDayDu(maDonVi))
                                   .arg(nextLan),
                               this);
    infoLbl->setStyleSheet(QStringLiteral("font-weight: 600; color: #0d3273;"));
    infoLbl->setWordWrap(true);

    m_thucTeEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime::currentTime()), this);
    m_thucTeEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_thucTeEdit->setCalendarPopup(true);

    m_ketQuaCombo = new QComboBox(this);
    m_ketQuaCombo->addItem(QStringLiteral("Hoàn thành"), QStringLiteral("HOAN_THANH"));
    m_ketQuaCombo->addItem(QStringLiteral("Đang thực hiện"), QStringLiteral("DANG_LAM"));
    m_ketQuaCombo->addItem(QStringLiteral("Không hoàn thành"), QStringLiteral("KHONG_HOAN_THANH"));

    m_lyDoEdit = new QLineEdit(this);
    m_lyDoEdit->setPlaceholderText(QStringLiteral("Bắt buộc khi chọn Không hoàn thành..."));
    m_noiDungEdit = new QPlainTextEdit(this);
    m_noiDungEdit->setMinimumHeight(85);

    form->addRow(QStringLiteral("Thông tin:"), infoLbl);
    form->addRow(QStringLiteral("Thời điểm thực tế (*):"), m_thucTeEdit);
    form->addRow(QStringLiteral("Kết quả (*):"), m_ketQuaCombo);
    form->addRow(QStringLiteral("Lý do:"), m_lyDoEdit);
    form->addRow(QStringLiteral("Nội dung báo cáo:"), m_noiDungEdit);

    connect(m_ketQuaCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoTapTheDialog::onKetQuaChanged);
    onKetQuaChanged();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Nộp báo cáo"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &BaoCaoTapTheDialog::onAccept);
}

void BaoCaoTapTheDialog::onKetQuaChanged() {
    const bool kht = (m_ketQuaCombo->currentData().toString() == QStringLiteral("KHONG_HOAN_THANH"));
    m_lyDoEdit->setEnabled(kht);
    if (!kht) m_lyDoEdit->clear();
}

void BaoCaoTapTheDialog::onAccept() {
    const auto res = Data::MockRepository::instance().nopBaoCaoTapThe(
        m_maCongViec, m_maDonVi, m_thucTeEdit->dateTime(),
        m_ketQuaCombo->currentData().toString(), m_lyDoEdit->text(), m_noiDungEdit->toPlainText());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể nộp báo cáo"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// ThamGiaThucTeDialog
// ============================================================================

ThamGiaThucTeDialog::ThamGiaThucTeDialog(qint64 maBaoCao, QWidget *parent)
    : QDialog(parent), m_maBaoCao(maBaoCao) {
    setWindowTitle(QStringLiteral("Ghi nhận quân số tham gia thực tế"));
    setMinimumWidth(480);

    const auto &repo = Data::MockRepository::instance();
    const auto *bc = repo.findBaoCaoTapThe(maBaoCao);
    const int unitFilter = bc ? bc->maDonVi : 0;

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("Lọc quân nhân theo số hiệu hoặc họ tên..."));
    m_quanNhanCombo = new QComboBox(this);
    fillPersonnelCombo(m_quanNhanCombo, QString(), unitFilter);
    if (m_quanNhanCombo->count() == 0) fillPersonnelCombo(m_quanNhanCombo, QString(), 0);

    m_trangThaiCombo = new QComboBox(this);
    m_trangThaiCombo->addItem(QStringLiteral("Có mặt"), QStringLiteral("COMAT"));
    m_trangThaiCombo->addItem(QStringLiteral("Vắng"), QStringLiteral("VANG"));
    m_trangThaiCombo->addItem(QStringLiteral("Miễn"), QStringLiteral("MIEN"));

    m_lyDoEdit = new QLineEdit(this);
    m_lyDoEdit->setPlaceholderText(QStringLiteral("Bắt buộc nhập lý do khi Vắng hoặc Miễn..."));

    form->addRow(QStringLiteral("Tìm quân nhân:"), m_searchEdit);
    form->addRow(QStringLiteral("Quân nhân (*):"), m_quanNhanCombo);
    form->addRow(QStringLiteral("Trạng thái (*):"), m_trangThaiCombo);
    form->addRow(QStringLiteral("Lý do:"), m_lyDoEdit);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &ThamGiaThucTeDialog::onFilterPersonnel);
    connect(m_trangThaiCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ThamGiaThucTeDialog::onTrangThaiChanged);
    onTrangThaiChanged();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Ghi nhận"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &ThamGiaThucTeDialog::onAccept);
}

void ThamGiaThucTeDialog::onFilterPersonnel(const QString &keyword) {
    const auto *bc = Data::MockRepository::instance().findBaoCaoTapThe(m_maBaoCao);
    fillPersonnelCombo(m_quanNhanCombo, keyword, bc ? bc->maDonVi : 0);
}

void ThamGiaThucTeDialog::onTrangThaiChanged() {
    const bool needReason = (m_trangThaiCombo->currentData().toString() != QStringLiteral("COMAT"));
    m_lyDoEdit->setEnabled(needReason);
    if (!needReason) m_lyDoEdit->clear();
}

void ThamGiaThucTeDialog::onAccept() {
    const int qnId = m_quanNhanCombo->currentData().toInt();
    if (qnId <= 0) {
        showOpError(this, QStringLiteral("Thiếu thông tin"), QStringLiteral("Vui lòng chọn quân nhân."));
        return;
    }
    const auto res = Data::MockRepository::instance().ghiNhanThamGiaThucTe(
        m_maBaoCao, qnId, m_trangThaiCombo->currentData().toString(), m_lyDoEdit->text());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể ghi nhận"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// NhanXetCaNhanDialog
// ============================================================================

NhanXetCaNhanDialog::NhanXetCaNhanDialog(qint64 maBaoCao, QWidget *parent)
    : QDialog(parent), m_maBaoCao(maBaoCao) {
    setWindowTitle(QStringLiteral("Nhận xét cá nhân tham gia thực tế"));
    setMinimumWidth(460);

    const auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_quanNhanCombo = new QComboBox(this);
    for (const auto &tg : repo.thamGiaThucTes()) {
        if (tg.maBaoCao == maBaoCao) {
            if (const auto *qn = repo.findQuanNhan(tg.maQuanNhan)) {
                m_quanNhanCombo->addItem(QStringLiteral("%1 - %2 (%3)")
                                             .arg(qn->soHieu, qn->hoTen, Domain::formatTrangThaiThamGia(tg.trangThai)),
                                         qn->maQuanNhan);
            }
        }
    }

    m_loaiCombo = new QComboBox(this);
    m_loaiCombo->addItem(QStringLiteral("Tích cực"), QStringLiteral("TICHCUC"));
    m_loaiCombo->addItem(QStringLiteral("Cần rút kinh nghiệm"), QStringLiteral("CANRUTKINHNGHIEM"));

    m_noiDungEdit = new QPlainTextEdit(this);
    m_noiDungEdit->setMinimumHeight(80);

    form->addRow(QStringLiteral("Quân nhân (*):"), m_quanNhanCombo);
    form->addRow(QStringLiteral("Phân loại (*):"), m_loaiCombo);
    form->addRow(QStringLiteral("Nội dung nhận xét (*):"), m_noiDungEdit);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Lưu nhận xét"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &NhanXetCaNhanDialog::onAccept);
}

void NhanXetCaNhanDialog::onAccept() {
    const int qnId = m_quanNhanCombo->currentData().toInt();
    if (qnId <= 0) {
        showOpError(this, QStringLiteral("Thiếu quân nhân"), QStringLiteral("Cần ghi nhận quân nhân vào danh sách tham gia thực tế trước."));
        return;
    }
    const auto res = Data::MockRepository::instance().themNhanXetCaNhan(
        m_maBaoCao, qnId, m_loaiCombo->currentData().toString(), m_noiDungEdit->toPlainText());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể lưu nhận xét"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// BaoCaoCaNhanDialog
// ============================================================================

BaoCaoCaNhanDialog::BaoCaoCaNhanDialog(int maViecNho, int maQuanNhan, QWidget *parent)
    : QDialog(parent), m_maViecNho(maViecNho), m_maQuanNhan(maQuanNhan) {
    setWindowTitle(QStringLiteral("Nộp báo cáo công việc cá nhân"));
    setMinimumWidth(480);

    const auto &repo = Data::MockRepository::instance();
    const auto *vn = repo.findViecNho(maViecNho);
    const auto *qn = repo.findQuanNhan(maQuanNhan);
    const auto *latest = repo.baoCaoCaNhanMoiNhat(maViecNho, maQuanNhan);
    const int nextLan = latest ? (latest->lanBaoCao + 1) : 1;

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    auto *infoLbl = new QLabel(QStringLiteral("%1 | %2 | Lần báo cáo: %3")
                                   .arg(vn ? vn->tenViecNho : QString(), qn ? qn->hoTen : QString())
                                   .arg(nextLan),
                               this);
    infoLbl->setStyleSheet(QStringLiteral("font-weight: 600; color: #0d3273;"));
    infoLbl->setWordWrap(true);

    m_thucTeEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime::currentTime()), this);
    m_thucTeEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_thucTeEdit->setCalendarPopup(true);

    m_ketQuaCombo = new QComboBox(this);
    m_ketQuaCombo->addItem(QStringLiteral("Hoàn thành"), QStringLiteral("HOAN_THANH"));
    m_ketQuaCombo->addItem(QStringLiteral("Đang thực hiện"), QStringLiteral("DANG_LAM"));
    m_ketQuaCombo->addItem(QStringLiteral("Không hoàn thành"), QStringLiteral("KHONG_HOAN_THANH"));

    m_lyDoEdit = new QLineEdit(this);
    m_noiDungEdit = new QPlainTextEdit(this);
    m_noiDungEdit->setMinimumHeight(85);

    form->addRow(QStringLiteral("Thông tin:"), infoLbl);
    form->addRow(QStringLiteral("Thời điểm thực tế (*):"), m_thucTeEdit);
    form->addRow(QStringLiteral("Kết quả (*):"), m_ketQuaCombo);
    form->addRow(QStringLiteral("Lý do:"), m_lyDoEdit);
    form->addRow(QStringLiteral("Nội dung báo cáo:"), m_noiDungEdit);

    connect(m_ketQuaCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoCaNhanDialog::onKetQuaChanged);
    onKetQuaChanged();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Nộp báo cáo"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &BaoCaoCaNhanDialog::onAccept);
}

void BaoCaoCaNhanDialog::onKetQuaChanged() {
    const bool kht = (m_ketQuaCombo->currentData().toString() == QStringLiteral("KHONG_HOAN_THANH"));
    m_lyDoEdit->setEnabled(kht);
    if (!kht) m_lyDoEdit->clear();
}

void BaoCaoCaNhanDialog::onAccept() {
    const auto res = Data::MockRepository::instance().nopBaoCaoCaNhan(
        m_maViecNho, m_maQuanNhan, m_thucTeEdit->dateTime(),
        m_ketQuaCombo->currentData().toString(), m_lyDoEdit->text(), m_noiDungEdit->toPlainText());
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể nộp báo cáo cá nhân"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// DanhGiaDialog
// ============================================================================

DanhGiaDialog::DanhGiaDialog(TargetKind kind, qint64 maBaoCao, QWidget *parent)
    : QDialog(parent), m_kind(kind), m_maBaoCao(maBaoCao) {
    setWindowTitle(kind == TapThe ? QStringLiteral("Đánh giá kết quả báo cáo tập thể")
                                  : QStringLiteral("Đánh giá kết quả báo cáo cá nhân"));
    setMinimumWidth(500);

    const auto &repo = Data::MockRepository::instance();
    QList<int> eligibleUnits;
    QString titleText;

    if (kind == TapThe) {
        const auto *bc = repo.findBaoCaoTapThe(maBaoCao);
        const auto *cv = bc ? repo.findCongViec(bc->maCongViec) : nullptr;
        if (bc && cv) {
            m_cheDo = cv->cheDoDanhGia;
            titleText = QStringLiteral("%1 (%2) | Chế độ: %3")
                            .arg(cv->tenCongViec, repo.tenDonViDayDu(bc->maDonVi), Domain::formatCheDoDanhGia(m_cheDo));
            eligibleUnits = repo.layToTienDonVi(bc->maDonVi) + repo.layToTienDonVi(cv->maDonViQuanLy);
        }
    } else {
        const auto *bc = repo.findBaoCaoCaNhan(maBaoCao);
        const auto *vn = bc ? repo.findViecNho(bc->maViecNho) : nullptr;
        const auto *cv = vn ? repo.findCongViec(vn->maCongViec) : nullptr;
        const auto *qn = bc ? repo.findQuanNhan(bc->maQuanNhan) : nullptr;
        if (bc && vn && cv) {
            m_cheDo = cv->cheDoDanhGia;
            titleText = QStringLiteral("%1 - %2 | Chế độ: %3")
                            .arg(vn->tenViecNho, qn ? qn->hoTen : QString(), Domain::formatCheDoDanhGia(m_cheDo));
            eligibleUnits = repo.layToTienDonVi(vn->maDonVi) + repo.layToTienDonVi(cv->maDonViQuanLy);
        }
    }

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    auto *infoLbl = new QLabel(titleText, this);
    infoLbl->setStyleSheet(QStringLiteral("font-weight: 600; color: #0d3273;"));
    infoLbl->setWordWrap(true);

    m_dvDanhGiaCombo = new QComboBox(this);
    QList<int> added;
    for (int dvId : eligibleUnits) {
        if (!added.contains(dvId)) {
            added.push_back(dvId);
            m_dvDanhGiaCombo->addItem(repo.tenDonViDayDu(dvId), dvId);
        }
    }
    const int curDv = repo.currentDonViId();
    const int curIdx = m_dvDanhGiaCombo->findData(curDv);
    if (curIdx >= 0) m_dvDanhGiaCombo->setCurrentIndex(curIdx);

    auto *resHost = new QWidget(this);
    auto *resLay = new QHBoxLayout(resHost);
    resLay->setContentsMargins(0, 0, 0, 0);
    resLay->setSpacing(16);
    m_htRadio = new QRadioButton(QStringLiteral("Hoàn thành"), resHost);
    m_khtRadio = new QRadioButton(QStringLiteral("Không hoàn thành"), resHost);
    m_htRadio->setChecked(true);
    resLay->addWidget(m_htRadio);
    resLay->addWidget(m_khtRadio);
    resLay->addStretch(1);

    m_mucCombo = new QComboBox(this);
    m_mucCombo->addItem(QStringLiteral("-- Chọn mức đánh giá --"), 0);
    for (const auto &m : repo.mucDanhGias()) {
        m_mucCombo->addItem(m.tenMuc, m.maMuc);
    }

    m_lyDoEdit = new QLineEdit(this);
    m_lyDoEdit->setPlaceholderText(QStringLiteral("Bắt buộc khi đánh giá Không hoàn thành..."));
    m_nhanXetEdit = new QPlainTextEdit(this);
    m_nhanXetEdit->setMinimumHeight(80);

    form->addRow(QStringLiteral("Đối tượng:"), infoLbl);
    form->addRow(QStringLiteral("Đơn vị đánh giá (*):"), m_dvDanhGiaCombo);
    form->addRow(QStringLiteral("Kết quả (*):"), resHost);
    form->addRow(QStringLiteral("Mức chất lượng:"), m_mucCombo);
    form->addRow(QStringLiteral("Lý do không hoàn thành:"), m_lyDoEdit);
    form->addRow(QStringLiteral("Nhận xét:"), m_nhanXetEdit);

    connect(m_htRadio, &QRadioButton::toggled, this, &DanhGiaDialog::updateModeStates);
    updateModeStates();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(makeFooter(this, QStringLiteral("Lưu đánh giá"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &DanhGiaDialog::onAccept);
}

void DanhGiaDialog::updateModeStates() {
    const bool ht = m_htRadio->isChecked();
    m_mucCombo->setEnabled(ht && m_cheDo == QStringLiteral("CHATLUONG"));
    if (!ht || m_cheDo != QStringLiteral("CHATLUONG")) {
        m_mucCombo->setCurrentIndex(0);
    }
    m_lyDoEdit->setEnabled(!ht);
    if (ht) m_lyDoEdit->clear();
}

void DanhGiaDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int dvId = m_dvDanhGiaCombo->currentData().toInt();
    const bool ht = m_htRadio->isChecked();
    const int mucVal = m_mucCombo->currentData().toInt();
    const std::optional<int> maMuc = (mucVal > 0) ? std::optional<int>(mucVal) : std::nullopt;

    const auto res = (m_kind == TapThe)
        ? repo.danhGiaTapThe(m_maBaoCao, dvId, ht, maMuc, m_lyDoEdit->text(), m_nhanXetEdit->toPlainText())
        : repo.danhGiaCaNhan(m_maBaoCao, dvId, ht, maMuc, m_lyDoEdit->text(), m_nhanXetEdit->toPlainText());

    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể lưu đánh giá"), res.message);
        return;
    }
    accept();
}

} // namespace Ui
