#include "ui/dialogs/NghiepVuDialogs.h"
#include "ui_BaoCaoCaNhanDialog.h"
#include "ui_BaoCaoTapTheDialog.h"
#include "ui_DanhGiaDialog.h"
#include "ui_LichBanDialog.h"
#include "ui_NhanXetCaNhanDialog.h"
#include "ui_PhanCongCaNhanDialog.h"
#include "ui_PhanCongDonViDialog.h"
#include "ui_ThamGiaThucTeDialog.h"
#include "ui_ViecNhoDialog.h"
#include "ui_XuLyHoSoDialog.h"

#include "data/MockRepository.h"
#include "ui/widgets/TableHelpers.h"

#include <QMessageBox>
#include <algorithm>

namespace {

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
    : QDialog(parent), ui(new Ui::PhanCongDonViDialog), m_editItem(std::move(editItem)) {
    ui->setupUi(this);
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật phân công đơn vị")
                                          : QStringLiteral("Phân công đơn vị thực hiện"));

    const auto &repo = Data::MockRepository::instance();
    for (const auto &cv : repo.congViecs()) {
        if (!m_editItem.has_value() && !repo.isCongViecDuocPhanCong(cv.maCongViec)) continue;
        ui->congViecCombo->addItem(QStringLiteral("%1 - %2").arg(cv.soCongViec, cv.tenCongViec), cv.maCongViec);
    }
    AppUi::populateDonViCombo(ui->donViNhanCombo, false, false, true);

    ui->vaiTroCombo->addItem(QStringLiteral("Chủ trì"), QStringLiteral("CHUTRI"));
    ui->vaiTroCombo->addItem(QStringLiteral("Phối hợp"), QStringLiteral("PHOIHOP"));

    ui->nguoiPhuTrachCombo->addItem(QStringLiteral("-- Chưa chỉ định --"), 0);
    for (const auto &qn : repo.quanNhans()) {
        if (!qn.hoatDong) continue;
        if (qn.soHieu.startsWith(QStringLiteral("CB-")) || qn.maChucVu >= 4) {
            ui->nguoiPhuTrachCombo->addItem(QStringLiteral("%1 - %2").arg(qn.soHieu, qn.hoTen), qn.maQuanNhan);
        }
    }

    if (m_editItem.has_value()) {
        ui->congViecCombo->setCurrentIndex(std::max(0, ui->congViecCombo->findData(m_editItem->maCongViec)));
        ui->donViNhanCombo->setCurrentIndex(std::max(0, ui->donViNhanCombo->findData(m_editItem->maDonVi)));
        ui->vaiTroCombo->setCurrentIndex(std::max(0, ui->vaiTroCombo->findData(m_editItem->vaiTro)));
        if (m_editItem->maNguoiPhuTrach.has_value()) {
            ui->nguoiPhuTrachCombo->setCurrentIndex(std::max(0, ui->nguoiPhuTrachCombo->findData(*m_editItem->maNguoiPhuTrach)));
        }
        ui->noiDungEdit->setPlainText(m_editItem->noiDungPhanViec);
        ui->congViecCombo->setEnabled(false);
        ui->donViNhanCombo->setEnabled(false);
        ui->vaiTroCombo->setEnabled(false);
        ui->okBtn->setText(QStringLiteral("Lưu thay đổi"));
    } else if (defaultCongViecId > 0) {
        const int idx = ui->congViecCombo->findData(defaultCongViecId);
        if (idx >= 0) ui->congViecCombo->setCurrentIndex(idx);
        bool hasChuTri = false;
        for (const auto &pc : repo.phanCongCuaCongViec(defaultCongViecId)) {
            if (pc.vaiTro == QStringLiteral("CHUTRI")) hasChuTri = true;
        }
        if (hasChuTri) ui->vaiTroCombo->setCurrentIndex(1);
    }

    connect(ui->okBtn, &QPushButton::clicked, this, &PhanCongDonViDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

PhanCongDonViDialog::~PhanCongDonViDialog() { delete ui; }

void PhanCongDonViDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int maCV = ui->congViecCombo->currentData().toInt();
    const int maDV = ui->donViNhanCombo->currentData().toInt();
    const int qnId = ui->nguoiPhuTrachCombo->currentData().toInt();
    std::optional<int> phuTrach = (qnId > 0) ? std::optional<int>(qnId) : std::nullopt;

    const auto res = m_editItem.has_value()
        ? repo.suaPhanCongDonVi(maCV, maDV, ui->noiDungEdit->toPlainText(), phuTrach)
        : repo.phanCongDonVi(maCV, maDV, ui->vaiTroCombo->currentData().toString(), ui->noiDungEdit->toPlainText(), phuTrach);

    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể phân công đơn vị"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// ViecNhoDialog
// ============================================================================

ViecNhoDialog::ViecNhoDialog(int defaultCongViecId, int defaultDonViId, QWidget *parent)
    : QDialog(parent), ui(new Ui::ViecNhoDialog) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    for (const auto &pc : repo.phanCongDonVis()) {
        if (!repo.isCongViecDuocPhanCong(pc.maCongViec)) continue;
        const auto *cv = repo.findCongViec(pc.maCongViec);
        if (!cv) continue;
        const QString key = QStringLiteral("%1:%2").arg(pc.maCongViec).arg(pc.maDonVi);
        ui->assignCombo->addItem(QStringLiteral("%1 - %2 | %3 (%4)")
                                     .arg(cv->soCongViec, cv->tenCongViec, repo.tenDonViDayDu(pc.maDonVi),
                                          Domain::formatVaiTro(pc.vaiTro)),
                                 key);
    }

    if (defaultCongViecId > 0 && defaultDonViId > 0) {
        const int idx = ui->assignCombo->findData(QStringLiteral("%1:%2").arg(defaultCongViecId).arg(defaultDonViId));
        if (idx >= 0) ui->assignCombo->setCurrentIndex(idx);
    }

    ui->batDauEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(8, 0)));
    ui->ketThucEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(10, 0)));

    connect(ui->assignCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViecNhoDialog::onAssignmentChanged);
    connect(ui->okBtn, &QPushButton::clicked, this, &ViecNhoDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    onAssignmentChanged();
}

ViecNhoDialog::~ViecNhoDialog() { delete ui; }

void ViecNhoDialog::onAssignmentChanged() {
    ui->chaCombo->clear();
    ui->chaCombo->addItem(QStringLiteral("-- Việc nhỏ cấp gốc --"), 0);
    const QStringList parts = ui->assignCombo->currentData().toString().split(QLatin1Char(':'));
    if (parts.size() != 2) return;
    const int cvId = parts[0].toInt();
    const int dvId = parts[1].toInt();
    const auto &repo = Data::MockRepository::instance();
    for (const auto &v : repo.viecNhos()) {
        if (v.maCongViec == cvId && v.maDonVi == dvId) {
            ui->chaCombo->addItem(v.tenViecNho, v.maViecNho);
        }
    }
    if (const auto *cv = repo.findCongViec(cvId)) {
        ui->batDauEdit->setDateTime(cv->batDau);
        ui->ketThucEdit->setDateTime(cv->ketThuc);
    }
}

void ViecNhoDialog::onAccept() {
    const QStringList parts = ui->assignCombo->currentData().toString().split(QLatin1Char(':'));
    if (parts.size() != 2) {
        AppUi::showOpError(this, QStringLiteral("Thiếu thông tin"), QStringLiteral("Chưa có phân công đơn vị hợp lệ để chia việc nhỏ."));
        return;
    }
    Domain::ViecNho vn;
    vn.maCongViec = parts[0].toInt();
    vn.maDonVi = parts[1].toInt();
    const int chaId = ui->chaCombo->currentData().toInt();
    if (chaId > 0) vn.maViecNhoCha = chaId;
    vn.tenViecNho = ui->tenEdit->text();
    vn.noiDung = ui->noiDungEdit->toPlainText();
    vn.batDau = ui->batDauEdit->dateTime();
    vn.ketThuc = ui->ketThucEdit->dateTime();

    const auto res = Data::MockRepository::instance().chiaViecNho(vn);
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể chia việc nhỏ"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// PhanCongCaNhanDialog
// ============================================================================

PhanCongCaNhanDialog::PhanCongCaNhanDialog(int maViecNho, QWidget *parent)
    : QDialog(parent), ui(new Ui::PhanCongCaNhanDialog), m_maViecNho(maViecNho) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    const auto *vn = repo.findViecNho(maViecNho);
    ui->vnLabel->setText(vn ? QStringLiteral("%1 (%2 - %3)")
                                  .arg(vn->tenViecNho, vn->batDau.toString("dd/MM/yyyy HH:mm"), vn->ketThuc.toString("dd/MM/yyyy HH:mm"))
                            : QString());
    fillPersonnelCombo(ui->quanNhanCombo, QString(), 0);

    connect(ui->searchEdit, &QLineEdit::textChanged, this, &PhanCongCaNhanDialog::onFilterPersonnel);
    connect(ui->quanNhanCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PhanCongCaNhanDialog::updateConflictBanner);
    connect(ui->okBtn, &QPushButton::clicked, this, &PhanCongCaNhanDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    updateConflictBanner();
}

PhanCongCaNhanDialog::~PhanCongCaNhanDialog() { delete ui; }

void PhanCongCaNhanDialog::onFilterPersonnel(const QString &keyword) {
    fillPersonnelCombo(ui->quanNhanCombo, keyword, 0);
    updateConflictBanner();
}

void PhanCongCaNhanDialog::updateConflictBanner() {
    const auto &repo = Data::MockRepository::instance();
    const auto *vn = repo.findViecNho(m_maViecNho);
    const int qnId = ui->quanNhanCombo->currentData().toInt();
    if (!vn || qnId <= 0) {
        ui->conflictLabel->clear();
        return;
    }
    const auto xd = repo.kiemTraXungDot(qnId, vn->batDau, vn->ketThuc, m_maViecNho);
    if (xd.mucDo == QStringLiteral("CUNG")) {
        ui->conflictLabel->setText(QStringLiteral("CHẶN (Xung đột CỨNG): %1").arg(xd.chiTiet));
        ui->conflictLabel->setStyleSheet(QStringLiteral("color: #b91c1c; font-weight: 700;"));
    } else if (xd.mucDo == QStringLiteral("MEM")) {
        ui->conflictLabel->setText(QStringLiteral("CẢNH BÁO (Xung đột MỀM): %1").arg(xd.chiTiet));
        ui->conflictLabel->setStyleSheet(QStringLiteral("color: #b45309; font-weight: 600;"));
    } else {
        ui->conflictLabel->setText(QStringLiteral("Không ghi nhận xung đột lịch bận."));
        ui->conflictLabel->setStyleSheet(QStringLiteral("color: #15803d; font-weight: 600;"));
    }
}

void PhanCongCaNhanDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int qnId = ui->quanNhanCombo->currentData().toInt();
    if (qnId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Thiếu thông tin"), QStringLiteral("Vui lòng chọn quân nhân."));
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
        AppUi::showOpError(this, QStringLiteral("Không thể phân công cá nhân"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// LichBanDialog
// ============================================================================

LichBanDialog::LichBanDialog(int defaultQuanNhanId, QWidget *parent)
    : QDialog(parent), ui(new Ui::LichBanDialog) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    fillPersonnelCombo(ui->quanNhanCombo, QString(), 0);
    if (defaultQuanNhanId > 0) {
        const int idx = ui->quanNhanCombo->findData(defaultQuanNhanId);
        if (idx >= 0) ui->quanNhanCombo->setCurrentIndex(idx);
    }

    ui->loaiCombo->addItem(QStringLiteral("CỨNG (Chặn tuyệt đối không giao việc)"), QStringLiteral("CUNG"));
    ui->loaiCombo->addItem(QStringLiteral("MỀM (Cảnh báo, cho phép xác nhận)"), QStringLiteral("MEM"));
    ui->batDauEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(8, 0)));
    ui->ketThucEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(11, 0)));

    connect(ui->searchEdit, &QLineEdit::textChanged, this, &LichBanDialog::onFilterPersonnel);
    connect(ui->okBtn, &QPushButton::clicked, this, &LichBanDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

LichBanDialog::~LichBanDialog() { delete ui; }

void LichBanDialog::onFilterPersonnel(const QString &keyword) {
    fillPersonnelCombo(ui->quanNhanCombo, keyword, 0);
}

void LichBanDialog::onAccept() {
    Domain::LichBan lb;
    lb.maQuanNhan = ui->quanNhanCombo->currentData().toInt();
    lb.loaiBan = ui->loaiCombo->currentData().toString();
    lb.batDau = ui->batDauEdit->dateTime();
    lb.ketThuc = ui->ketThucEdit->dateTime();
    lb.lyDo = ui->lyDoEdit->toPlainText();

    const auto res = Data::MockRepository::instance().themLichBan(lb);
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể thêm lịch bận"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// XuLyHoSoDialog
// ============================================================================

XuLyHoSoDialog::XuLyHoSoDialog(qint64 maHoSo, const QString &defaultAction, QWidget *parent)
    : QDialog(parent), ui(new Ui::XuLyHoSoDialog), m_maHoSo(maHoSo) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    const auto st = repo.trangThaiHoSoCuaHoSo(maHoSo);
    m_maDonViXuLy = st.maDonViDangCho;
    if (const auto *dv = repo.findDonVi(m_maDonViXuLy)) {
        m_maDonViCha = dv->maDonViCha;
    }

    ui->dvXlLabel->setText(repo.tenDonViDayDu(m_maDonViXuLy));
    ui->hanhDongCombo->addItem(QStringLiteral("Tiếp nhận hồ sơ"), QStringLiteral("TIEPNHAN"));
    if (m_maDonViCha.has_value()) {
        ui->hanhDongCombo->addItem(QStringLiteral("Chuyển lên đơn vị cha trực tiếp"), QStringLiteral("CHUYEN"));
    }
    ui->hanhDongCombo->addItem(QStringLiteral("Phê duyệt"), QStringLiteral("DUYET"));
    ui->hanhDongCombo->addItem(QStringLiteral("Từ chối"), QStringLiteral("TUCHOI"));

    if (!defaultAction.isEmpty()) {
        const int idx = ui->hanhDongCombo->findData(defaultAction);
        if (idx >= 0) ui->hanhDongCombo->setCurrentIndex(idx);
    }

    ui->dvNhanLabel->setText(m_maDonViCha.has_value() ? repo.tenDonViDayDu(*m_maDonViCha)
                                                      : QStringLiteral("-- Không có đơn vị cha --"));

    connect(ui->hanhDongCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &XuLyHoSoDialog::onActionChanged);
    connect(ui->okBtn, &QPushButton::clicked, this, &XuLyHoSoDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    onActionChanged();
}

XuLyHoSoDialog::~XuLyHoSoDialog() { delete ui; }

void XuLyHoSoDialog::onActionChanged() {
    ui->dvNhanLabel->setEnabled(ui->hanhDongCombo->currentData().toString() == QStringLiteral("CHUYEN"));
}

void XuLyHoSoDialog::onAccept() {
    const QString hd = ui->hanhDongCombo->currentData().toString();
    const std::optional<int> dvNhan = (hd == QStringLiteral("CHUYEN")) ? m_maDonViCha : std::nullopt;
    const auto res = Data::MockRepository::instance().xuLyHoSo(m_maHoSo, m_maDonViXuLy, hd, dvNhan, ui->yKienEdit->toPlainText());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể xử lý hồ sơ"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// BaoCaoTapTheDialog
// ============================================================================

BaoCaoTapTheDialog::BaoCaoTapTheDialog(int maCongViec, int maDonVi, QWidget *parent)
    : QDialog(parent), ui(new Ui::BaoCaoTapTheDialog), m_maCongViec(maCongViec), m_maDonVi(maDonVi) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    const auto *cv = repo.findCongViec(maCongViec);
    const auto *latest = repo.baoCaoTapTheMoiNhat(maCongViec, maDonVi);
    const int nextLan = latest ? (latest->lanBaoCao + 1) : 1;

    ui->infoLabel->setText(QStringLiteral("%1 | %2 | Lần báo cáo: %3")
                               .arg(cv ? cv->tenCongViec : QString(), repo.tenDonViDayDu(maDonVi))
                               .arg(nextLan));
    ui->thucTeEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime::currentTime()));
    ui->ketQuaCombo->addItem(QStringLiteral("Hoàn thành"), QStringLiteral("HOAN_THANH"));
    ui->ketQuaCombo->addItem(QStringLiteral("Đang thực hiện"), QStringLiteral("DANG_LAM"));
    ui->ketQuaCombo->addItem(QStringLiteral("Không hoàn thành"), QStringLiteral("KHONG_HOAN_THANH"));

    connect(ui->ketQuaCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoTapTheDialog::onKetQuaChanged);
    connect(ui->okBtn, &QPushButton::clicked, this, &BaoCaoTapTheDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    onKetQuaChanged();
}

BaoCaoTapTheDialog::~BaoCaoTapTheDialog() { delete ui; }

void BaoCaoTapTheDialog::onKetQuaChanged() {
    const bool kht = (ui->ketQuaCombo->currentData().toString() == QStringLiteral("KHONG_HOAN_THANH"));
    ui->lyDoEdit->setEnabled(kht);
    if (!kht) ui->lyDoEdit->clear();
}

void BaoCaoTapTheDialog::onAccept() {
    const auto res = Data::MockRepository::instance().nopBaoCaoTapThe(
        m_maCongViec, m_maDonVi, ui->thucTeEdit->dateTime(),
        ui->ketQuaCombo->currentData().toString(), ui->lyDoEdit->text(), ui->noiDungEdit->toPlainText());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể nộp báo cáo"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// ThamGiaThucTeDialog
// ============================================================================

ThamGiaThucTeDialog::ThamGiaThucTeDialog(qint64 maBaoCao, QWidget *parent)
    : QDialog(parent), ui(new Ui::ThamGiaThucTeDialog), m_maBaoCao(maBaoCao) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    const auto *bc = repo.findBaoCaoTapThe(maBaoCao);
    fillPersonnelCombo(ui->quanNhanCombo, QString(), bc ? bc->maDonVi : 0);
    if (ui->quanNhanCombo->count() == 0) fillPersonnelCombo(ui->quanNhanCombo, QString(), 0);

    ui->trangThaiCombo->addItem(QStringLiteral("Có mặt"), QStringLiteral("COMAT"));
    ui->trangThaiCombo->addItem(QStringLiteral("Vắng"), QStringLiteral("VANG"));
    ui->trangThaiCombo->addItem(QStringLiteral("Miễn"), QStringLiteral("MIEN"));

    connect(ui->searchEdit, &QLineEdit::textChanged, this, &ThamGiaThucTeDialog::onFilterPersonnel);
    connect(ui->trangThaiCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ThamGiaThucTeDialog::onTrangThaiChanged);
    connect(ui->okBtn, &QPushButton::clicked, this, &ThamGiaThucTeDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    onTrangThaiChanged();
}

ThamGiaThucTeDialog::~ThamGiaThucTeDialog() { delete ui; }

void ThamGiaThucTeDialog::onFilterPersonnel(const QString &keyword) {
    const auto *bc = Data::MockRepository::instance().findBaoCaoTapThe(m_maBaoCao);
    fillPersonnelCombo(ui->quanNhanCombo, keyword, bc ? bc->maDonVi : 0);
}

void ThamGiaThucTeDialog::onTrangThaiChanged() {
    const bool needReason = (ui->trangThaiCombo->currentData().toString() != QStringLiteral("COMAT"));
    ui->lyDoEdit->setEnabled(needReason);
    if (!needReason) ui->lyDoEdit->clear();
}

void ThamGiaThucTeDialog::onAccept() {
    const int qnId = ui->quanNhanCombo->currentData().toInt();
    if (qnId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Thiếu thông tin"), QStringLiteral("Vui lòng chọn quân nhân."));
        return;
    }
    const auto res = Data::MockRepository::instance().ghiNhanThamGiaThucTe(
        m_maBaoCao, qnId, ui->trangThaiCombo->currentData().toString(), ui->lyDoEdit->text());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể ghi nhận"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// NhanXetCaNhanDialog
// ============================================================================

NhanXetCaNhanDialog::NhanXetCaNhanDialog(qint64 maBaoCao, QWidget *parent)
    : QDialog(parent), ui(new Ui::NhanXetCaNhanDialog), m_maBaoCao(maBaoCao) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    for (const auto &tg : repo.thamGiaThucTes()) {
        if (tg.maBaoCao == maBaoCao) {
            if (const auto *qn = repo.findQuanNhan(tg.maQuanNhan)) {
                ui->quanNhanCombo->addItem(QStringLiteral("%1 - %2 (%3)")
                                               .arg(qn->soHieu, qn->hoTen, Domain::formatTrangThaiThamGia(tg.trangThai)),
                                           qn->maQuanNhan);
            }
        }
    }
    ui->loaiCombo->addItem(QStringLiteral("Tích cực"), QStringLiteral("TICHCUC"));
    ui->loaiCombo->addItem(QStringLiteral("Cần rút kinh nghiệm"), QStringLiteral("CANRUTKINHNGHIEM"));

    connect(ui->okBtn, &QPushButton::clicked, this, &NhanXetCaNhanDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

NhanXetCaNhanDialog::~NhanXetCaNhanDialog() { delete ui; }

void NhanXetCaNhanDialog::onAccept() {
    const int qnId = ui->quanNhanCombo->currentData().toInt();
    if (qnId <= 0) {
        AppUi::showOpError(this, QStringLiteral("Thiếu quân nhân"), QStringLiteral("Cần ghi nhận quân nhân vào danh sách tham gia thực tế trước."));
        return;
    }
    const auto res = Data::MockRepository::instance().themNhanXetCaNhan(
        m_maBaoCao, qnId, ui->loaiCombo->currentData().toString(), ui->noiDungEdit->toPlainText());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể lưu nhận xét"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// BaoCaoCaNhanDialog
// ============================================================================

BaoCaoCaNhanDialog::BaoCaoCaNhanDialog(int maViecNho, int maQuanNhan, QWidget *parent)
    : QDialog(parent), ui(new Ui::BaoCaoCaNhanDialog), m_maViecNho(maViecNho), m_maQuanNhan(maQuanNhan) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
    const auto *vn = repo.findViecNho(maViecNho);
    const auto *qn = repo.findQuanNhan(maQuanNhan);
    const auto *latest = repo.baoCaoCaNhanMoiNhat(maViecNho, maQuanNhan);
    const int nextLan = latest ? (latest->lanBaoCao + 1) : 1;

    ui->infoLabel->setText(QStringLiteral("%1 | %2 | Lần báo cáo: %3")
                               .arg(vn ? vn->tenViecNho : QString(), qn ? qn->hoTen : QString())
                               .arg(nextLan));
    ui->thucTeEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime::currentTime()));
    ui->ketQuaCombo->addItem(QStringLiteral("Hoàn thành"), QStringLiteral("HOAN_THANH"));
    ui->ketQuaCombo->addItem(QStringLiteral("Đang thực hiện"), QStringLiteral("DANG_LAM"));
    ui->ketQuaCombo->addItem(QStringLiteral("Không hoàn thành"), QStringLiteral("KHONG_HOAN_THANH"));

    connect(ui->ketQuaCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BaoCaoCaNhanDialog::onKetQuaChanged);
    connect(ui->okBtn, &QPushButton::clicked, this, &BaoCaoCaNhanDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    onKetQuaChanged();
}

BaoCaoCaNhanDialog::~BaoCaoCaNhanDialog() { delete ui; }

void BaoCaoCaNhanDialog::onKetQuaChanged() {
    const bool kht = (ui->ketQuaCombo->currentData().toString() == QStringLiteral("KHONG_HOAN_THANH"));
    ui->lyDoEdit->setEnabled(kht);
    if (!kht) ui->lyDoEdit->clear();
}

void BaoCaoCaNhanDialog::onAccept() {
    const auto res = Data::MockRepository::instance().nopBaoCaoCaNhan(
        m_maViecNho, m_maQuanNhan, ui->thucTeEdit->dateTime(),
        ui->ketQuaCombo->currentData().toString(), ui->lyDoEdit->text(), ui->noiDungEdit->toPlainText());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể nộp báo cáo cá nhân"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// DanhGiaDialog
// ============================================================================

DanhGiaDialog::DanhGiaDialog(TargetKind kind, qint64 maBaoCao, QWidget *parent)
    : QDialog(parent), ui(new Ui::DanhGiaDialog), m_kind(kind), m_maBaoCao(maBaoCao) {
    ui->setupUi(this);
    setWindowTitle(kind == TapThe ? QStringLiteral("Đánh giá kết quả báo cáo tập thể")
                                  : QStringLiteral("Đánh giá kết quả báo cáo cá nhân"));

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

    ui->infoLabel->setText(titleText);

    QList<int> added;
    for (int dvId : eligibleUnits) {
        if (!added.contains(dvId)) {
            added.push_back(dvId);
            ui->dvDanhGiaCombo->addItem(repo.tenDonViDayDu(dvId), dvId);
        }
    }
    const int curIdx = ui->dvDanhGiaCombo->findData(repo.currentDonViId());
    if (curIdx >= 0) ui->dvDanhGiaCombo->setCurrentIndex(curIdx);

    ui->mucCombo->addItem(QStringLiteral("-- Chọn mức đánh giá --"), 0);
    for (const auto &m : repo.mucDanhGias()) {
        ui->mucCombo->addItem(m.tenMuc, m.maMuc);
    }

    connect(ui->htRadio, &QRadioButton::toggled, this, &DanhGiaDialog::updateModeStates);
    connect(ui->okBtn, &QPushButton::clicked, this, &DanhGiaDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    updateModeStates();
}

DanhGiaDialog::~DanhGiaDialog() { delete ui; }

void DanhGiaDialog::updateModeStates() {
    const bool ht = ui->htRadio->isChecked();
    ui->mucCombo->setEnabled(ht && m_cheDo == QStringLiteral("CHATLUONG"));
    if (!ht || m_cheDo != QStringLiteral("CHATLUONG")) {
        ui->mucCombo->setCurrentIndex(0);
    }
    ui->lyDoEdit->setEnabled(!ht);
    if (ht) ui->lyDoEdit->clear();
}

void DanhGiaDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int dvId = ui->dvDanhGiaCombo->currentData().toInt();
    const bool ht = ui->htRadio->isChecked();
    const int mucVal = ui->mucCombo->currentData().toInt();
    const std::optional<int> maMuc = (mucVal > 0) ? std::optional<int>(mucVal) : std::nullopt;

    const auto res = (m_kind == TapThe)
        ? repo.danhGiaTapThe(m_maBaoCao, dvId, ht, maMuc, ui->lyDoEdit->text(), ui->nhanXetEdit->toPlainText())
        : repo.danhGiaCaNhan(m_maBaoCao, dvId, ht, maMuc, ui->lyDoEdit->text(), ui->nhanXetEdit->toPlainText());

    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể lưu đánh giá"), res.message);
        return;
    }
    accept();
}
