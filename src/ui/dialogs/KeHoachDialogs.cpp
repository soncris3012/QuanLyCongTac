#include "ui/dialogs/KeHoachDialogs.h"

#include "data/MockRepository.h"
#include "ui/widgets/TableHelpers.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

namespace Ui {

namespace {

QHBoxLayout *createDialogFooter(QDialog *dlg, const QString &okText, QPushButton **outOkBtn = nullptr) {
    auto *lay = new QHBoxLayout();
    lay->addStretch(1);
    auto *okBtn = makeActionButton(okText, dlg, QStringLiteral("primary"));
    auto *cancelBtn = makeActionButton(QStringLiteral("Hủy bỏ"), dlg);
    QObject::connect(cancelBtn, &QPushButton::clicked, dlg, &QDialog::reject);
    lay->addWidget(okBtn);
    lay->addWidget(cancelBtn);
    if (outOkBtn) *outOkBtn = okBtn;
    return lay;
}

} // namespace

// ============================================================================
// KeHoachDialog
// ============================================================================

KeHoachDialog::KeHoachDialog(std::optional<Domain::KeHoach> editItem, QWidget *parent)
    : QDialog(parent), m_editItem(std::move(editItem)) {
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật kế hoạch công tác")
                                          : QStringLiteral("Lập kế hoạch công tác mới"));
    setMinimumWidth(520);

    auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_soEdit = new QLineEdit(this);
    m_tenEdit = new QLineEdit(this);
    m_donViCombo = new QComboBox(this);
    populateDonViCombo(m_donViCombo, false, false, true);

    m_trienKhaiCombo = new QComboBox(this);

    m_batDauEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(7, 30)), this);
    m_batDauEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_batDauEdit->setCalendarPopup(true);

    m_ketThucEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate().addDays(6), QTime(17, 0)), this);
    m_ketThucEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_ketThucEdit->setCalendarPopup(true);

    m_noiDungEdit = new QPlainTextEdit(this);
    m_noiDungEdit->setMinimumHeight(90);

    form->addRow(QStringLiteral("Số kế hoạch (*):"), m_soEdit);
    form->addRow(QStringLiteral("Tên kế hoạch (*):"), m_tenEdit);
    form->addRow(QStringLiteral("Đơn vị lập (*):"), m_donViCombo);
    form->addRow(QStringLiteral("Triển khai từ công việc:"), m_trienKhaiCombo);
    form->addRow(QStringLiteral("Thời gian bắt đầu (*):"), m_batDauEdit);
    form->addRow(QStringLiteral("Thời gian kết thúc (*):"), m_ketThucEdit);
    form->addRow(QStringLiteral("Nội dung kế hoạch:"), m_noiDungEdit);

    if (m_editItem.has_value()) {
        m_soEdit->setText(m_editItem->soKeHoach);
        m_tenEdit->setText(m_editItem->tenKeHoach);
        const int idx = m_donViCombo->findData(m_editItem->maDonViLap);
        if (idx >= 0) m_donViCombo->setCurrentIndex(idx);
        m_batDauEdit->setDateTime(m_editItem->batDau);
        m_ketThucEdit->setDateTime(m_editItem->ketThuc);
        m_noiDungEdit->setPlainText(m_editItem->noiDung);
        m_trienKhaiCombo->setEnabled(false);
    } else {
        m_soEdit->setText(repo.nextSoKeHoach());
        const int curDv = repo.currentDonViId();
        const int idx = m_donViCombo->findData(curDv);
        if (idx >= 0) m_donViCombo->setCurrentIndex(idx);
    }

    connect(m_donViCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &KeHoachDialog::refreshTrienKhaiCombo);
    refreshTrienKhaiCombo();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createDialogFooter(this, m_editItem.has_value() ? QStringLiteral("Lưu thay đổi") : QStringLiteral("Lưu kế hoạch"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &KeHoachDialog::onAccept);
}

void KeHoachDialog::refreshTrienKhaiCombo() {
    m_trienKhaiCombo->clear();
    m_trienKhaiCombo->addItem(QStringLiteral("-- Lập mới độc lập --"), 0);
    const int dvLap = m_donViCombo->currentData().toInt();
    const auto &repo = Data::MockRepository::instance();
    for (const auto &pc : repo.phanCongDonVis()) {
        if (pc.maDonVi == dvLap) {
            const auto *cv = repo.findCongViec(pc.maCongViec);
            if (cv) {
                m_trienKhaiCombo->addItem(QStringLiteral("%1 - %2 (%3)")
                                              .arg(cv->soCongViec, cv->tenCongViec, Domain::formatVaiTro(pc.vaiTro)),
                                          cv->maCongViec);
            }
        }
    }
}

void KeHoachDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    Domain::KeHoach kh = m_editItem.value_or(Domain::KeHoach{});
    kh.soKeHoach = m_soEdit->text();
    kh.tenKeHoach = m_tenEdit->text();
    kh.maDonViLap = m_donViCombo->currentData().toInt();
    kh.batDau = m_batDauEdit->dateTime();
    kh.ketThuc = m_ketThucEdit->dateTime();
    kh.noiDung = m_noiDungEdit->toPlainText();

    Domain::OpResult res;
    if (m_editItem.has_value()) {
        res = repo.suaKeHoach(kh);
    } else {
        const int cvGocId = m_trienKhaiCombo->currentData().toInt();
        std::optional<QPair<int, int>> tk;
        if (cvGocId > 0) tk = qMakePair(cvGocId, kh.maDonViLap);
        res = repo.themKeHoach(kh, tk);
    }

    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể lưu kế hoạch"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// CongViecDialog
// ============================================================================

CongViecDialog::CongViecDialog(std::optional<Domain::CongViec> editItem,
                               std::optional<int> defaultKeHoachId,
                               QWidget *parent)
    : QDialog(parent), m_editItem(std::move(editItem)) {
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật công việc")
                                          : QStringLiteral("Thêm công việc mới"));
    setMinimumWidth(540);

    auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_soEdit = new QLineEdit(this);
    m_tenEdit = new QLineEdit(this);

    m_loaiCombo = new QComboBox(this);
    m_loaiCombo->addItem(QStringLiteral("Theo kế hoạch"), QStringLiteral("KEHOACH"));
    m_loaiCombo->addItem(QStringLiteral("Đột xuất"), QStringLiteral("DOTXUAT"));

    m_keHoachCombo = new QComboBox(this);
    for (const auto &kh : repo.keHoachs()) {
        const QString frozenMark = repo.isKeHoachFrozen(kh.maKeHoach) ? QStringLiteral(" [Đã trình]") : QString();
        m_keHoachCombo->addItem(QStringLiteral("%1 - %2%3").arg(kh.soKeHoach, kh.tenKeHoach, frozenMark), kh.maKeHoach);
    }

    m_donViCombo = new QComboBox(this);
    populateDonViCombo(m_donViCombo, false, false, true);

    auto *modeHost = new QWidget(this);
    auto *modeLay = new QHBoxLayout(modeHost);
    modeLay->setContentsMargins(0, 0, 0, 0);
    modeLay->setSpacing(16);
    m_xacNhanRadio = new QRadioButton(QStringLiteral("Xác nhận"), modeHost);
    m_chatLuongRadio = new QRadioButton(QStringLiteral("Chất lượng"), modeHost);
    m_chatLuongRadio->setChecked(true);
    modeLay->addWidget(m_xacNhanRadio);
    modeLay->addWidget(m_chatLuongRadio);
    modeLay->addStretch(1);

    m_batDauEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(8, 0)), this);
    m_batDauEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_batDauEdit->setCalendarPopup(true);

    m_ketThucEdit = new QDateTimeEdit(QDateTime(repo.currentSystemDate(), QTime(17, 0)), this);
    m_ketThucEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy HH:mm"));
    m_ketThucEdit->setCalendarPopup(true);

    m_noiDungEdit = new QPlainTextEdit(this);
    m_noiDungEdit->setMinimumHeight(85);

    form->addRow(QStringLiteral("Số công việc (*):"), m_soEdit);
    form->addRow(QStringLiteral("Tên công việc (*):"), m_tenEdit);
    form->addRow(QStringLiteral("Loại công việc (*):"), m_loaiCombo);
    form->addRow(QStringLiteral("Thuộc kế hoạch:"), m_keHoachCombo);
    form->addRow(QStringLiteral("Đơn vị quản lý (*):"), m_donViCombo);
    form->addRow(QStringLiteral("Chế độ đánh giá (*):"), modeHost);
    form->addRow(QStringLiteral("Bắt đầu (*):"), m_batDauEdit);
    form->addRow(QStringLiteral("Kết thúc (*):"), m_ketThucEdit);
    form->addRow(QStringLiteral("Nội dung công việc:"), m_noiDungEdit);

    if (m_editItem.has_value()) {
        m_soEdit->setText(m_editItem->soCongViec);
        m_tenEdit->setText(m_editItem->tenCongViec);
        if (m_editItem->loai == QStringLiteral("THUONGXUYEN")) {
            m_loaiCombo->addItem(QStringLiteral("Thường xuyên"), QStringLiteral("THUONGXUYEN"));
        }
        const int lIdx = m_loaiCombo->findData(m_editItem->loai);
        if (lIdx >= 0) m_loaiCombo->setCurrentIndex(lIdx);
        m_loaiCombo->setEnabled(false);

        if (m_editItem->maKeHoach.has_value()) {
            const int khIdx = m_keHoachCombo->findData(*m_editItem->maKeHoach);
            if (khIdx >= 0) m_keHoachCombo->setCurrentIndex(khIdx);
        }
        const int dvIdx = m_donViCombo->findData(m_editItem->maDonViQuanLy);
        if (dvIdx >= 0) m_donViCombo->setCurrentIndex(dvIdx);
        if (m_editItem->cheDoDanhGia == QStringLiteral("XACNHAN")) m_xacNhanRadio->setChecked(true);
        else m_chatLuongRadio->setChecked(true);
        m_batDauEdit->setDateTime(m_editItem->batDau);
        m_ketThucEdit->setDateTime(m_editItem->ketThuc);
        m_noiDungEdit->setPlainText(m_editItem->noiDung);
    } else {
        m_soEdit->setText(repo.nextSoCongViec());
        if (defaultKeHoachId.has_value()) {
            const int khIdx = m_keHoachCombo->findData(*defaultKeHoachId);
            if (khIdx >= 0) m_keHoachCombo->setCurrentIndex(khIdx);
        }
    }

    connect(m_loaiCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CongViecDialog::onLoaiChanged);
    onLoaiChanged();

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createDialogFooter(this, m_editItem.has_value() ? QStringLiteral("Lưu thay đổi") : QStringLiteral("Thêm công việc"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &CongViecDialog::onAccept);
}

void CongViecDialog::onLoaiChanged() {
    const QString loai = m_loaiCombo->currentData().toString();
    m_keHoachCombo->setEnabled(loai == QStringLiteral("KEHOACH"));
}

void CongViecDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    Domain::CongViec cv = m_editItem.value_or(Domain::CongViec{});
    cv.soCongViec = m_soEdit->text();
    cv.tenCongViec = m_tenEdit->text();
    cv.loai = m_loaiCombo->currentData().toString();
    if (cv.loai == QStringLiteral("KEHOACH")) {
        cv.maKeHoach = m_keHoachCombo->currentData().toInt();
    } else {
        cv.maKeHoach = std::nullopt;
    }
    cv.maDonViQuanLy = m_donViCombo->currentData().toInt();
    cv.cheDoDanhGia = m_xacNhanRadio->isChecked() ? QStringLiteral("XACNHAN") : QStringLiteral("CHATLUONG");
    cv.batDau = m_batDauEdit->dateTime();
    cv.ketThuc = m_ketThucEdit->dateTime();
    cv.noiDung = m_noiDungEdit->toPlainText();

    const auto res = m_editItem.has_value() ? repo.suaCongViec(cv) : repo.themCongViec(cv);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể lưu công việc"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// MauCongViecDialog
// ============================================================================

MauCongViecDialog::MauCongViecDialog(std::optional<Domain::MauCongViec> editItem, QWidget *parent)
    : QDialog(parent), m_editItem(std::move(editItem)) {
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật mẫu công việc")
                                          : QStringLiteral("Thêm mẫu công việc"));
    setMinimumWidth(480);

    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_tenEdit = new QLineEdit(this);
    m_noiDungEdit = new QPlainTextEdit(this);
    m_noiDungEdit->setMinimumHeight(90);

    auto *modeHost = new QWidget(this);
    auto *modeLay = new QHBoxLayout(modeHost);
    modeLay->setContentsMargins(0, 0, 0, 0);
    modeLay->setSpacing(16);
    m_xacNhanRadio = new QRadioButton(QStringLiteral("Xác nhận"), modeHost);
    m_chatLuongRadio = new QRadioButton(QStringLiteral("Chất lượng"), modeHost);
    m_xacNhanRadio->setChecked(true);
    modeLay->addWidget(m_xacNhanRadio);
    modeLay->addWidget(m_chatLuongRadio);
    modeLay->addStretch(1);

    form->addRow(QStringLiteral("Tên mẫu (*):"), m_tenEdit);
    form->addRow(QStringLiteral("Nội dung mẫu (*):"), m_noiDungEdit);
    form->addRow(QStringLiteral("Chế độ đánh giá (*):"), modeHost);

    if (m_editItem.has_value()) {
        m_tenEdit->setText(m_editItem->tenMau);
        m_noiDungEdit->setPlainText(m_editItem->noiDungMau);
        if (m_editItem->cheDoDanhGia == QStringLiteral("CHATLUONG")) m_chatLuongRadio->setChecked(true);
        else m_xacNhanRadio->setChecked(true);
    }

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createDialogFooter(this, m_editItem.has_value() ? QStringLiteral("Lưu thay đổi") : QStringLiteral("Thêm mẫu"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &MauCongViecDialog::onAccept);
}

void MauCongViecDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    Domain::MauCongViec m = m_editItem.value_or(Domain::MauCongViec{});
    m.tenMau = m_tenEdit->text();
    m.noiDungMau = m_noiDungEdit->toPlainText();
    m.cheDoDanhGia = m_xacNhanRadio->isChecked() ? QStringLiteral("XACNHAN") : QStringLiteral("CHATLUONG");

    const auto res = m_editItem.has_value() ? repo.suaMauCongViec(m) : repo.themMauCongViec(m);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể lưu mẫu công việc"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// LichDinhKyDialog
// ============================================================================

LichDinhKyDialog::LichDinhKyDialog(std::optional<Domain::LichDinhKy> editItem, QWidget *parent)
    : QDialog(parent), m_editItem(std::move(editItem)) {
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật lịch định kỳ")
                                          : QStringLiteral("Thêm lịch định kỳ mới"));
    setMinimumWidth(480);

    auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_mauCombo = new QComboBox(this);
    for (const auto &m : repo.mauCongViecs()) {
        m_mauCombo->addItem(QStringLiteral("%1 (%2)").arg(m.tenMau, Domain::formatCheDoDanhGia(m.cheDoDanhGia)), m.maMau);
    }

    m_donViCombo = new QComboBox(this);
    populateDonViCombo(m_donViCombo, false, false, true);

    m_thuCombo = new QComboBox(this);
    for (int t = 1; t <= 7; ++t) {
        m_thuCombo->addItem(Domain::formatThuTrongTuan(t), t);
    }

    m_gioBdEdit = new QTimeEdit(QTime(16, 30), this);
    m_gioBdEdit->setDisplayFormat(QStringLiteral("HH:mm"));
    m_gioKtEdit = new QTimeEdit(QTime(17, 30), this);
    m_gioKtEdit->setDisplayFormat(QStringLiteral("HH:mm"));

    m_tuNgayEdit = new QDateEdit(repo.currentSystemDate(), this);
    m_tuNgayEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
    m_tuNgayEdit->setCalendarPopup(true);

    auto *denHost = new QWidget(this);
    auto *denLay = new QHBoxLayout(denHost);
    denLay->setContentsMargins(0, 0, 0, 0);
    denLay->setSpacing(8);
    m_coDenNgayCheck = new QCheckBox(QStringLiteral("Giới hạn đến ngày:"), denHost);
    m_coDenNgayCheck->setChecked(true);
    m_denNgayEdit = new QDateEdit(QDate(2026, 12, 31), denHost);
    m_denNgayEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
    m_denNgayEdit->setCalendarPopup(true);
    denLay->addWidget(m_coDenNgayCheck);
    denLay->addWidget(m_denNgayEdit, 1);

    connect(m_coDenNgayCheck, &QCheckBox::toggled, m_denNgayEdit, &QDateEdit::setEnabled);

    m_hoatDongCheck = new QCheckBox(QStringLiteral("Đang hoạt động"), this);
    m_hoatDongCheck->setChecked(true);

    form->addRow(QStringLiteral("Mẫu công việc (*):"), m_mauCombo);
    form->addRow(QStringLiteral("Đơn vị áp dụng (*):"), m_donViCombo);
    form->addRow(QStringLiteral("Thứ trong tuần (*):"), m_thuCombo);
    form->addRow(QStringLiteral("Giờ bắt đầu (*):"), m_gioBdEdit);
    form->addRow(QStringLiteral("Giờ kết thúc (*):"), m_gioKtEdit);
    form->addRow(QStringLiteral("Áp dụng từ ngày (*):"), m_tuNgayEdit);
    form->addRow(QStringLiteral("Ngày kết thúc:"), denHost);
    form->addRow(QStringLiteral("Trạng thái:"), m_hoatDongCheck);

    if (m_editItem.has_value()) {
        m_mauCombo->setCurrentIndex(std::max(0, m_mauCombo->findData(m_editItem->maMau)));
        m_donViCombo->setCurrentIndex(std::max(0, m_donViCombo->findData(m_editItem->maDonVi)));
        m_thuCombo->setCurrentIndex(std::max(0, m_thuCombo->findData(m_editItem->thuTrongTuan)));
        m_gioBdEdit->setTime(m_editItem->gioBatDau);
        m_gioKtEdit->setTime(m_editItem->gioKetThuc);
        m_tuNgayEdit->setDate(m_editItem->tuNgay);
        m_coDenNgayCheck->setChecked(m_editItem->denNgay.has_value());
        if (m_editItem->denNgay.has_value()) m_denNgayEdit->setDate(*m_editItem->denNgay);
        m_hoatDongCheck->setChecked(m_editItem->hoatDong);
    }

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createDialogFooter(this, m_editItem.has_value() ? QStringLiteral("Lưu thay đổi") : QStringLiteral("Thêm lịch"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &LichDinhKyDialog::onAccept);
}

void LichDinhKyDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    Domain::LichDinhKy l = m_editItem.value_or(Domain::LichDinhKy{});
    l.maMau = m_mauCombo->currentData().toInt();
    l.maDonVi = m_donViCombo->currentData().toInt();
    l.thuTrongTuan = m_thuCombo->currentData().toInt();
    l.gioBatDau = m_gioBdEdit->time();
    l.gioKetThuc = m_gioKtEdit->time();
    l.tuNgay = m_tuNgayEdit->date();
    l.denNgay = m_coDenNgayCheck->isChecked() ? std::optional<QDate>(m_denNgayEdit->date()) : std::nullopt;
    l.hoatDong = m_hoatDongCheck->isChecked();

    const auto res = m_editItem.has_value() ? repo.suaLichDinhKy(l) : repo.themLichDinhKy(l);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể lưu lịch định kỳ"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// SinhLichDialog
// ============================================================================

SinhLichDialog::SinhLichDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Sinh công việc từ lịch định kỳ"));
    setMinimumWidth(450);

    auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    m_tuNgayEdit = new QDateEdit(repo.currentSystemDate(), this);
    m_tuNgayEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
    m_tuNgayEdit->setCalendarPopup(true);

    m_denNgayEdit = new QDateEdit(QDate(2026, 12, 31), this);
    m_denNgayEdit->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
    m_denNgayEdit->setCalendarPopup(true);

    m_donViCombo = new QComboBox(this);
    populateDonViCombo(m_donViCombo, true, false, true);

    m_tuDongGiaoCheck = new QCheckBox(QStringLiteral("Tự động giao đơn vị chủ trì thực hiện"), this);
    m_tuDongGiaoCheck->setChecked(true);

    form->addRow(QStringLiteral("Từ ngày (*):"), m_tuNgayEdit);
    form->addRow(QStringLiteral("Đến ngày (*):"), m_denNgayEdit);
    form->addRow(QStringLiteral("Đơn vị áp dụng:"), m_donViCombo);
    form->addRow(QString(), m_tuDongGiaoCheck);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createDialogFooter(this, QStringLiteral("Sinh công việc"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &SinhLichDialog::onAccept);
}

void SinhLichDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int dvVal = m_donViCombo->currentData().toInt();
    std::optional<int> maDV = (dvVal > 0) ? std::optional<int>(dvVal) : std::nullopt;

    int created = 0;
    const auto res = repo.sinhCongViecDinhKy(m_tuNgayEdit->date(), m_denNgayEdit->date(), maDV,
                                             m_tuDongGiaoCheck->isChecked(), created);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể sinh công việc"), res.message);
        return;
    }
    QMessageBox::information(this, QStringLiteral("Kết quả sinh công việc định kỳ"),
                             QStringLiteral("Đã sinh mới %1 công việc thường xuyên vào danh sách Công việc.")
                                 .arg(created));
    accept();
}

// ============================================================================
// TrinhHoSoDialog
// ============================================================================

TrinhHoSoDialog::TrinhHoSoDialog(std::optional<int> maKeHoach, std::optional<int> maCongViec, QWidget *parent)
    : QDialog(parent), m_maKeHoach(maKeHoach), m_maCongViec(maCongViec) {
    setWindowTitle(QStringLiteral("Trình hồ sơ đề xuất phê duyệt"));
    setMinimumWidth(470);

    auto &repo = Data::MockRepository::instance();
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setSpacing(8);

    QString targetDesc;
    int sourceDv = 0;
    if (m_maKeHoach.has_value()) {
        if (const auto *kh = repo.findKeHoach(*m_maKeHoach)) {
            targetDesc = QStringLiteral("Kế hoạch: %1 - %2").arg(kh->soKeHoach, kh->tenKeHoach);
            sourceDv = kh->maDonViLap;
        }
    } else if (m_maCongViec.has_value()) {
        if (const auto *cv = repo.findCongViec(*m_maCongViec)) {
            targetDesc = QStringLiteral("Công việc đột xuất: %1 - %2").arg(cv->soCongViec, cv->tenCongViec);
            sourceDv = cv->maDonViQuanLy;
        }
    }

    auto *targetLbl = new QLabel(targetDesc, this);
    targetLbl->setWordWrap(true);
    targetLbl->setStyleSheet(QStringLiteral("font-weight: 600; color: #0d3273;"));

    m_donViNhanCombo = new QComboBox(this);
    const QList<int> toTien = repo.layToTienDonVi(sourceDv);
    for (int dvId : toTien) {
        if (const auto *dv = repo.findDonVi(dvId)) {
            if (dv->hoatDong) {
                m_donViNhanCombo->addItem(repo.tenDonViDayDu(dvId), dvId);
            }
        }
    }
    if (m_donViNhanCombo->count() > 1) {
        // Default to immediate parent unit if available
        m_donViNhanCombo->setCurrentIndex(1);
    }

    form->addRow(QStringLiteral("Đối tượng trình:"), targetLbl);
    form->addRow(QStringLiteral("Đơn vị nhận đầu (*):"), m_donViNhanCombo);

    root->addLayout(form);
    QPushButton *okBtn = nullptr;
    root->addLayout(createDialogFooter(this, QStringLiteral("Gửi trình hồ sơ"), &okBtn));
    connect(okBtn, &QPushButton::clicked, this, &TrinhHoSoDialog::onAccept);
}

void TrinhHoSoDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int dvNhan = m_donViNhanCombo->currentData().toInt();
    const auto res = repo.trinhHoSo(m_maKeHoach, m_maCongViec, dvNhan);
    if (!res.ok) {
        showOpError(this, QStringLiteral("Không thể trình hồ sơ"), res.message);
        return;
    }
    QMessageBox::information(this, QStringLiteral("Trình hồ sơ thành công"), res.message);
    accept();
}

} // namespace Ui
