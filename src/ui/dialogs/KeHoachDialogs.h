#pragma once

#include "models/DomainModels.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDateEdit>
#include <QDateTimeEdit>
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QRadioButton>
#include <QTimeEdit>
#include <optional>

namespace Ui {

class KeHoachDialog : public QDialog {
    Q_OBJECT
public:
    explicit KeHoachDialog(std::optional<Domain::KeHoach> editItem = std::nullopt, QWidget *parent = nullptr);

private slots:
    void onAccept();
    void refreshTrienKhaiCombo();

private:
    std::optional<Domain::KeHoach> m_editItem;
    QLineEdit *m_soEdit = nullptr;
    QLineEdit *m_tenEdit = nullptr;
    QComboBox *m_donViCombo = nullptr;
    QComboBox *m_trienKhaiCombo = nullptr;
    QDateTimeEdit *m_batDauEdit = nullptr;
    QDateTimeEdit *m_ketThucEdit = nullptr;
    QPlainTextEdit *m_noiDungEdit = nullptr;
};

class CongViecDialog : public QDialog {
    Q_OBJECT
public:
    explicit CongViecDialog(std::optional<Domain::CongViec> editItem = std::nullopt,
                            std::optional<int> defaultKeHoachId = std::nullopt,
                            QWidget *parent = nullptr);

private slots:
    void onLoaiChanged();
    void onAccept();

private:
    std::optional<Domain::CongViec> m_editItem;
    QLineEdit *m_soEdit = nullptr;
    QLineEdit *m_tenEdit = nullptr;
    QComboBox *m_loaiCombo = nullptr;
    QComboBox *m_keHoachCombo = nullptr;
    QComboBox *m_donViCombo = nullptr;
    QRadioButton *m_xacNhanRadio = nullptr;
    QRadioButton *m_chatLuongRadio = nullptr;
    QDateTimeEdit *m_batDauEdit = nullptr;
    QDateTimeEdit *m_ketThucEdit = nullptr;
    QPlainTextEdit *m_noiDungEdit = nullptr;
};

class MauCongViecDialog : public QDialog {
    Q_OBJECT
public:
    explicit MauCongViecDialog(std::optional<Domain::MauCongViec> editItem = std::nullopt, QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    std::optional<Domain::MauCongViec> m_editItem;
    QLineEdit *m_tenEdit = nullptr;
    QPlainTextEdit *m_noiDungEdit = nullptr;
    QRadioButton *m_xacNhanRadio = nullptr;
    QRadioButton *m_chatLuongRadio = nullptr;
};

class LichDinhKyDialog : public QDialog {
    Q_OBJECT
public:
    explicit LichDinhKyDialog(std::optional<Domain::LichDinhKy> editItem = std::nullopt, QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    std::optional<Domain::LichDinhKy> m_editItem;
    QComboBox *m_mauCombo = nullptr;
    QComboBox *m_donViCombo = nullptr;
    QComboBox *m_thuCombo = nullptr;
    QTimeEdit *m_gioBdEdit = nullptr;
    QTimeEdit *m_gioKtEdit = nullptr;
    QDateEdit *m_tuNgayEdit = nullptr;
    QCheckBox *m_coDenNgayCheck = nullptr;
    QDateEdit *m_denNgayEdit = nullptr;
    QCheckBox *m_hoatDongCheck = nullptr;
};

class SinhLichDialog : public QDialog {
    Q_OBJECT
public:
    explicit SinhLichDialog(QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    QDateEdit *m_tuNgayEdit = nullptr;
    QDateEdit *m_denNgayEdit = nullptr;
    QComboBox *m_donViCombo = nullptr;
    QCheckBox *m_tuDongGiaoCheck = nullptr;
};

class TrinhHoSoDialog : public QDialog {
    Q_OBJECT
public:
    TrinhHoSoDialog(std::optional<int> maKeHoach, std::optional<int> maCongViec, QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    std::optional<int> m_maKeHoach;
    std::optional<int> m_maCongViec;
    QComboBox *m_donViNhanCombo = nullptr;
};

} // namespace Ui
