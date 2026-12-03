#include "ui/dialogs/KeHoachDialogs.h"
#include "ui_CongViecDialog.h"
#include "ui_KeHoachDialog.h"
#include "ui_LichDinhKyDialog.h"
#include "ui_MauCongViecDialog.h"
#include "ui_SinhLichDialog.h"
#include "ui_TrinhHoSoDialog.h"

#include "data/MockRepository.h"
#include "ui/widgets/TableHelpers.h"

#include <QMessageBox>
#include <algorithm>

// ============================================================================
// KeHoachDialog
// ============================================================================

KeHoachDialog::KeHoachDialog(std::optional<Domain::KeHoach> editItem, QWidget *parent)
    : QDialog(parent), ui(new Ui::KeHoachDialog), m_editItem(std::move(editItem)) {
    ui->setupUi(this);
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật kế hoạch công tác")
                                          : QStringLiteral("Lập kế hoạch công tác mới"));

    auto &repo = Data::MockRepository::instance();
    AppUi::populateDonViCombo(ui->donViCombo, false, false, true);

    ui->batDauEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(7, 30)));
    ui->ketThucEdit->setDateTime(QDateTime(repo.currentSystemDate().addDays(6), QTime(17, 0)));

    if (m_editItem.has_value()) {
        ui->soEdit->setText(m_editItem->soKeHoach);
        ui->tenEdit->setText(m_editItem->tenKeHoach);
        const int idx = ui->donViCombo->findData(m_editItem->maDonViLap);
        if (idx >= 0) ui->donViCombo->setCurrentIndex(idx);
        ui->batDauEdit->setDateTime(m_editItem->batDau);
        ui->ketThucEdit->setDateTime(m_editItem->ketThuc);
        ui->noiDungEdit->setPlainText(m_editItem->noiDung);
        ui->trienKhaiCombo->setEnabled(false);
        ui->okBtn->setText(QStringLiteral("Lưu thay đổi"));
    } else {
        ui->soEdit->setText(repo.nextSoKeHoach());
        const int idx = ui->donViCombo->findData(repo.currentDonViId());
        if (idx >= 0) ui->donViCombo->setCurrentIndex(idx);
    }

    connect(ui->donViCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &KeHoachDialog::refreshTrienKhaiCombo);
    connect(ui->okBtn, &QPushButton::clicked, this, &KeHoachDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    refreshTrienKhaiCombo();
}

KeHoachDialog::~KeHoachDialog() {
    delete ui;
}

void KeHoachDialog::refreshTrienKhaiCombo() {
    ui->trienKhaiCombo->clear();
    ui->trienKhaiCombo->addItem(QStringLiteral("-- Lập mới độc lập --"), 0);
    const int dvLap = ui->donViCombo->currentData().toInt();
    const auto &repo = Data::MockRepository::instance();
    for (const auto &pc : repo.phanCongDonVis()) {
        if (pc.maDonVi == dvLap) {
            if (const auto *cv = repo.findCongViec(pc.maCongViec)) {
                ui->trienKhaiCombo->addItem(QStringLiteral("%1 - %2 (%3)")
                                                .arg(cv->soCongViec, cv->tenCongViec, Domain::formatVaiTro(pc.vaiTro)),
                                            cv->maCongViec);
            }
        }
    }
}

void KeHoachDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    Domain::KeHoach kh = m_editItem.value_or(Domain::KeHoach{});
    kh.soKeHoach = ui->soEdit->text();
    kh.tenKeHoach = ui->tenEdit->text();
    kh.maDonViLap = ui->donViCombo->currentData().toInt();
    kh.batDau = ui->batDauEdit->dateTime();
    kh.ketThuc = ui->ketThucEdit->dateTime();
    kh.noiDung = ui->noiDungEdit->toPlainText();

    Domain::OpResult res;
    if (m_editItem.has_value()) {
        res = repo.suaKeHoach(kh);
    } else {
        const int cvGocId = ui->trienKhaiCombo->currentData().toInt();
        std::optional<QPair<int, int>> tk;
        if (cvGocId > 0) tk = qMakePair(cvGocId, kh.maDonViLap);
        res = repo.themKeHoach(kh, tk);
    }

    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể lưu kế hoạch"), res.message);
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
    : QDialog(parent), ui(new Ui::CongViecDialog), m_editItem(std::move(editItem)) {
    ui->setupUi(this);
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật công việc")
                                          : QStringLiteral("Thêm công việc mới"));

    auto &repo = Data::MockRepository::instance();
    ui->loaiCombo->addItem(QStringLiteral("Theo kế hoạch"), QStringLiteral("KEHOACH"));
    ui->loaiCombo->addItem(QStringLiteral("Đột xuất"), QStringLiteral("DOTXUAT"));

    for (const auto &kh : repo.keHoachs()) {
        const QString frozenMark = repo.isKeHoachFrozen(kh.maKeHoach) ? QStringLiteral(" [Đã trình]") : QString();
        ui->keHoachCombo->addItem(QStringLiteral("%1 - %2%3").arg(kh.soKeHoach, kh.tenKeHoach, frozenMark), kh.maKeHoach);
    }
    AppUi::populateDonViCombo(ui->donViCombo, false, false, true);

    ui->batDauEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(8, 0)));
    ui->ketThucEdit->setDateTime(QDateTime(repo.currentSystemDate(), QTime(17, 0)));

    if (m_editItem.has_value()) {
        ui->soEdit->setText(m_editItem->soCongViec);
        ui->tenEdit->setText(m_editItem->tenCongViec);
        if (m_editItem->loai == QStringLiteral("THUONGXUYEN")) {
            ui->loaiCombo->addItem(QStringLiteral("Thường xuyên"), QStringLiteral("THUONGXUYEN"));
        }
        ui->loaiCombo->setCurrentIndex(std::max(0, ui->loaiCombo->findData(m_editItem->loai)));
        ui->loaiCombo->setEnabled(false);

        if (m_editItem->maKeHoach.has_value()) {
            ui->keHoachCombo->setCurrentIndex(std::max(0, ui->keHoachCombo->findData(*m_editItem->maKeHoach)));
        }
        ui->donViCombo->setCurrentIndex(std::max(0, ui->donViCombo->findData(m_editItem->maDonViQuanLy)));
        if (m_editItem->cheDoDanhGia == QStringLiteral("XACNHAN")) ui->xacNhanRadio->setChecked(true);
        else ui->chatLuongRadio->setChecked(true);
        ui->batDauEdit->setDateTime(m_editItem->batDau);
        ui->ketThucEdit->setDateTime(m_editItem->ketThuc);
        ui->noiDungEdit->setPlainText(m_editItem->noiDung);
        ui->okBtn->setText(QStringLiteral("Lưu thay đổi"));
    } else {
        ui->soEdit->setText(repo.nextSoCongViec());
        if (defaultKeHoachId.has_value()) {
            const int khIdx = ui->keHoachCombo->findData(*defaultKeHoachId);
            if (khIdx >= 0) ui->keHoachCombo->setCurrentIndex(khIdx);
        }
    }

    connect(ui->loaiCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CongViecDialog::onLoaiChanged);
    connect(ui->okBtn, &QPushButton::clicked, this, &CongViecDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    onLoaiChanged();
}

CongViecDialog::~CongViecDialog() {
    delete ui;
}

void CongViecDialog::onLoaiChanged() {
    ui->keHoachCombo->setEnabled(ui->loaiCombo->currentData().toString() == QStringLiteral("KEHOACH"));
}

void CongViecDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    Domain::CongViec cv = m_editItem.value_or(Domain::CongViec{});
    cv.soCongViec = ui->soEdit->text();
    cv.tenCongViec = ui->tenEdit->text();
    cv.loai = ui->loaiCombo->currentData().toString();
    cv.maKeHoach = (cv.loai == QStringLiteral("KEHOACH")) ? std::optional<int>(ui->keHoachCombo->currentData().toInt()) : std::nullopt;
    cv.maDonViQuanLy = ui->donViCombo->currentData().toInt();
    cv.cheDoDanhGia = ui->xacNhanRadio->isChecked() ? QStringLiteral("XACNHAN") : QStringLiteral("CHATLUONG");
    cv.batDau = ui->batDauEdit->dateTime();
    cv.ketThuc = ui->ketThucEdit->dateTime();
    cv.noiDung = ui->noiDungEdit->toPlainText();

    const auto res = m_editItem.has_value() ? repo.suaCongViec(cv) : repo.themCongViec(cv);
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể lưu công việc"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// MauCongViecDialog
// ============================================================================

MauCongViecDialog::MauCongViecDialog(std::optional<Domain::MauCongViec> editItem, QWidget *parent)
    : QDialog(parent), ui(new Ui::MauCongViecDialog), m_editItem(std::move(editItem)) {
    ui->setupUi(this);
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật mẫu công việc")
                                          : QStringLiteral("Thêm mẫu công việc"));
    if (m_editItem.has_value()) {
        ui->tenEdit->setText(m_editItem->tenMau);
        ui->noiDungEdit->setPlainText(m_editItem->noiDungMau);
        if (m_editItem->cheDoDanhGia == QStringLiteral("CHATLUONG")) ui->chatLuongRadio->setChecked(true);
        else ui->xacNhanRadio->setChecked(true);
        ui->okBtn->setText(QStringLiteral("Lưu thay đổi"));
    }
    connect(ui->okBtn, &QPushButton::clicked, this, &MauCongViecDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

MauCongViecDialog::~MauCongViecDialog() {
    delete ui;
}

void MauCongViecDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    Domain::MauCongViec m = m_editItem.value_or(Domain::MauCongViec{});
    m.tenMau = ui->tenEdit->text();
    m.noiDungMau = ui->noiDungEdit->toPlainText();
    m.cheDoDanhGia = ui->xacNhanRadio->isChecked() ? QStringLiteral("XACNHAN") : QStringLiteral("CHATLUONG");

    const auto res = m_editItem.has_value() ? repo.suaMauCongViec(m) : repo.themMauCongViec(m);
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể lưu mẫu công việc"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// LichDinhKyDialog
// ============================================================================

LichDinhKyDialog::LichDinhKyDialog(std::optional<Domain::LichDinhKy> editItem, QWidget *parent)
    : QDialog(parent), ui(new Ui::LichDinhKyDialog), m_editItem(std::move(editItem)) {
    ui->setupUi(this);
    setWindowTitle(m_editItem.has_value() ? QStringLiteral("Cập nhật lịch định kỳ")
                                          : QStringLiteral("Thêm lịch định kỳ mới"));

    const auto &repo = Data::MockRepository::instance();
    for (const auto &m : repo.mauCongViecs()) {
        ui->mauCombo->addItem(QStringLiteral("%1 (%2)").arg(m.tenMau, Domain::formatCheDoDanhGia(m.cheDoDanhGia)), m.maMau);
    }
    AppUi::populateDonViCombo(ui->donViCombo, false, false, true);
    for (int t = 1; t <= 7; ++t) {
        ui->thuCombo->addItem(Domain::formatThuTrongTuan(t), t);
    }

    ui->gioBdEdit->setTime(QTime(16, 30));
    ui->gioKtEdit->setTime(QTime(17, 30));
    ui->tuNgayEdit->setDate(repo.currentSystemDate());
    ui->denNgayEdit->setDate(QDate(2026, 12, 31));

    connect(ui->coDenNgayCheck, &QCheckBox::toggled, ui->denNgayEdit, &QDateEdit::setEnabled);

    if (m_editItem.has_value()) {
        ui->mauCombo->setCurrentIndex(std::max(0, ui->mauCombo->findData(m_editItem->maMau)));
        ui->donViCombo->setCurrentIndex(std::max(0, ui->donViCombo->findData(m_editItem->maDonVi)));
        ui->thuCombo->setCurrentIndex(std::max(0, ui->thuCombo->findData(m_editItem->thuTrongTuan)));
        ui->gioBdEdit->setTime(m_editItem->gioBatDau);
        ui->gioKtEdit->setTime(m_editItem->gioKetThuc);
        ui->tuNgayEdit->setDate(m_editItem->tuNgay);
        ui->coDenNgayCheck->setChecked(m_editItem->denNgay.has_value());
        if (m_editItem->denNgay.has_value()) ui->denNgayEdit->setDate(*m_editItem->denNgay);
        ui->hoatDongCheck->setChecked(m_editItem->hoatDong);
        ui->okBtn->setText(QStringLiteral("Lưu thay đổi"));
    }

    connect(ui->okBtn, &QPushButton::clicked, this, &LichDinhKyDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

LichDinhKyDialog::~LichDinhKyDialog() {
    delete ui;
}

void LichDinhKyDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    Domain::LichDinhKy l = m_editItem.value_or(Domain::LichDinhKy{});
    l.maMau = ui->mauCombo->currentData().toInt();
    l.maDonVi = ui->donViCombo->currentData().toInt();
    l.thuTrongTuan = ui->thuCombo->currentData().toInt();
    l.gioBatDau = ui->gioBdEdit->time();
    l.gioKetThuc = ui->gioKtEdit->time();
    l.tuNgay = ui->tuNgayEdit->date();
    l.denNgay = ui->coDenNgayCheck->isChecked() ? std::optional<QDate>(ui->denNgayEdit->date()) : std::nullopt;
    l.hoatDong = ui->hoatDongCheck->isChecked();

    const auto res = m_editItem.has_value() ? repo.suaLichDinhKy(l) : repo.themLichDinhKy(l);
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể lưu lịch định kỳ"), res.message);
        return;
    }
    accept();
}

// ============================================================================
// SinhLichDialog
// ============================================================================

SinhLichDialog::SinhLichDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::SinhLichDialog) {
    ui->setupUi(this);
    const auto &repo = Data::MockRepository::instance();
    ui->tuNgayEdit->setDate(repo.currentSystemDate());
    ui->denNgayEdit->setDate(QDate(2026, 12, 31));
    AppUi::populateDonViCombo(ui->donViCombo, true, false, true);

    connect(ui->okBtn, &QPushButton::clicked, this, &SinhLichDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

SinhLichDialog::~SinhLichDialog() {
    delete ui;
}

void SinhLichDialog::onAccept() {
    auto &repo = Data::MockRepository::instance();
    const int dvVal = ui->donViCombo->currentData().toInt();
    const std::optional<int> maDV = (dvVal > 0) ? std::optional<int>(dvVal) : std::nullopt;

    int created = 0;
    const auto res = repo.sinhCongViecDinhKy(ui->tuNgayEdit->date(), ui->denNgayEdit->date(), maDV,
                                             ui->tuDongGiaoCheck->isChecked(), created);
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể sinh công việc"), res.message);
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
    : QDialog(parent), ui(new Ui::TrinhHoSoDialog), m_maKeHoach(maKeHoach), m_maCongViec(maCongViec) {
    ui->setupUi(this);

    const auto &repo = Data::MockRepository::instance();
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
    ui->targetLabel->setText(targetDesc);

    for (int dvId : repo.layToTienDonVi(sourceDv)) {
        if (const auto *dv = repo.findDonVi(dvId)) {
            if (dv->hoatDong) ui->donViNhanCombo->addItem(repo.tenDonViDayDu(dvId), dvId);
        }
    }
    if (ui->donViNhanCombo->count() > 1) {
        ui->donViNhanCombo->setCurrentIndex(1);
    }

    connect(ui->okBtn, &QPushButton::clicked, this, &TrinhHoSoDialog::onAccept);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

TrinhHoSoDialog::~TrinhHoSoDialog() {
    delete ui;
}

void TrinhHoSoDialog::onAccept() {
    const auto res = Data::MockRepository::instance().trinhHoSo(
        m_maKeHoach, m_maCongViec, ui->donViNhanCombo->currentData().toInt());
    if (!res.ok) {
        AppUi::showOpError(this, QStringLiteral("Không thể trình hồ sơ"), res.message);
        return;
    }
    QMessageBox::information(this, QStringLiteral("Trình hồ sơ thành công"), res.message);
    accept();
}
