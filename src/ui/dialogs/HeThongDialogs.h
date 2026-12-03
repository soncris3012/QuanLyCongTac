#pragma once

#include "models/DomainModels.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QDialog>
#include <QLineEdit>
#include <optional>

namespace Ui {

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget *parent = nullptr);

private slots:
    void onQuickSelectChanged();
    void onAccept();

private:
    QComboBox *m_quickAccountCombo = nullptr;
    QLineEdit *m_userEdit = nullptr;
    QLineEdit *m_passEdit = nullptr;
};

class DoiMatKhauDialog : public QDialog {
    Q_OBJECT
public:
    explicit DoiMatKhauDialog(QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    QLineEdit *m_oldEdit = nullptr;
    QLineEdit *m_newEdit = nullptr;
    QLineEdit *m_confirmEdit = nullptr;
};

class GioiThieuDialog : public QDialog {
    Q_OBJECT
public:
    explicit GioiThieuDialog(QWidget *parent = nullptr);
};

class HuongDanDialog : public QDialog {
    Q_OBJECT
public:
    explicit HuongDanDialog(QWidget *parent = nullptr);
};

class DonViDialog : public QDialog {
    Q_OBJECT
public:
    explicit DonViDialog(std::optional<Domain::DonVi> editItem = std::nullopt, QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    std::optional<Domain::DonVi> m_editItem;
    QLineEdit *m_kyHieuEdit = nullptr;
    QLineEdit *m_tenEdit = nullptr;
    QComboBox *m_capCombo = nullptr;
    QComboBox *m_chaCombo = nullptr;
    QCheckBox *m_hoatDongCheck = nullptr;
};

class QuanNhanDialog : public QDialog {
    Q_OBJECT
public:
    explicit QuanNhanDialog(QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    QLineEdit *m_soHieuEdit = nullptr;
    QLineEdit *m_hoTenEdit = nullptr;
    QComboBox *m_capBacCombo = nullptr;
    QComboBox *m_chucVuCombo = nullptr;
    QComboBox *m_donViCombo = nullptr;
    QDateTimeEdit *m_tuLucEdit = nullptr;
};

class DieuChuyenDialog : public QDialog {
    Q_OBJECT
public:
    explicit DieuChuyenDialog(int maQuanNhan, QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    int m_maQuanNhan = 0;
    QComboBox *m_donViMoiCombo = nullptr;
    QDateTimeEdit *m_thoiDiemEdit = nullptr;
};

class TaiKhoanDialog : public QDialog {
    Q_OBJECT
public:
    explicit TaiKhoanDialog(QWidget *parent = nullptr);

private slots:
    void onFilterPersonnel(const QString &keyword);
    void onAccept();

private:
    QLineEdit *m_searchEdit = nullptr;
    QComboBox *m_quanNhanCombo = nullptr;
    QLineEdit *m_userEdit = nullptr;
    QLineEdit *m_passEdit = nullptr;
};

class CapQuyenDialog : public QDialog {
    Q_OBJECT
public:
    explicit CapQuyenDialog(int maTaiKhoan, QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    int m_maTaiKhoan = 0;
    QComboBox *m_chucNangCombo = nullptr;
    QComboBox *m_donViCombo = nullptr;
    QCheckBox *m_baoGomCapDuoiCheck = nullptr;
};

class SaoLuuDialog : public QDialog {
    Q_OBJECT
public:
    explicit SaoLuuDialog(QWidget *parent = nullptr);

private slots:
    void onAccept();

private:
    QComboBox *m_loaiCombo = nullptr;
    QDateTimeEdit *m_batDauEdit = nullptr;
    QDateTimeEdit *m_ketThucEdit = nullptr;
    QCheckBox *m_thanhCongCheck = nullptr;
    QLineEdit *m_viTriEdit = nullptr;
    QLineEdit *m_maKiemTraEdit = nullptr;
};

} // namespace Ui
