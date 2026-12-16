#pragma once

#include "models/DomainModels.h"

#include <QDialog>
#include <optional>

namespace Ui {
class LoginDialog;
class DoiMatKhauDialog;
class GioiThieuDialog;
class HuongDanDialog;
class DonViDialog;
class QuanNhanDialog;
class DieuChuyenDialog;
class TaiKhoanDialog;
class CapQuyenDialog;
class SaoLuuDialog;
}

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog() override;

private slots:
    void onQuickSelectChanged();
    void onAccept();

private:
    Ui::LoginDialog *ui = nullptr;
};

class DoiMatKhauDialog : public QDialog {
    Q_OBJECT
public:
    explicit DoiMatKhauDialog(QWidget *parent = nullptr);
    ~DoiMatKhauDialog() override;

private slots:
    void onAccept();

private:
    Ui::DoiMatKhauDialog *ui = nullptr;
};

class GioiThieuDialog : public QDialog {
    Q_OBJECT
public:
    explicit GioiThieuDialog(QWidget *parent = nullptr);
    ~GioiThieuDialog() override;

private:
    Ui::GioiThieuDialog *ui = nullptr;
};

class HuongDanDialog : public QDialog {
    Q_OBJECT
public:
    explicit HuongDanDialog(QWidget *parent = nullptr);
    ~HuongDanDialog() override;

private:
    Ui::HuongDanDialog *ui = nullptr;
};

class DonViDialog : public QDialog {
    Q_OBJECT
public:
    explicit DonViDialog(std::optional<Domain::DonVi> editItem = std::nullopt, QWidget *parent = nullptr);
    ~DonViDialog() override;

private slots:
    void onAccept();

private:
    Ui::DonViDialog *ui = nullptr;
    std::optional<Domain::DonVi> m_editItem;
};

class QuanNhanDialog : public QDialog {
    Q_OBJECT
public:
    explicit QuanNhanDialog(QWidget *parent = nullptr);
    ~QuanNhanDialog() override;

private slots:
    void onAccept();

private:
    Ui::QuanNhanDialog *ui = nullptr;
};

class DieuChuyenDialog : public QDialog {
    Q_OBJECT
public:
    explicit DieuChuyenDialog(int maQuanNhan, QWidget *parent = nullptr);
    ~DieuChuyenDialog() override;

private slots:
    void onAccept();

private:
    Ui::DieuChuyenDialog *ui = nullptr;
    int m_maQuanNhan = 0;
};

class TaiKhoanDialog : public QDialog {
    Q_OBJECT
public:
    explicit TaiKhoanDialog(QWidget *parent = nullptr);
    ~TaiKhoanDialog() override;

private slots:
    void onFilterPersonnel(const QString &keyword);
    void onAccept();

private:
    Ui::TaiKhoanDialog *ui = nullptr;
};

class CapQuyenDialog : public QDialog {
    Q_OBJECT
public:
    explicit CapQuyenDialog(int maTaiKhoan, QWidget *parent = nullptr);
    ~CapQuyenDialog() override;

private slots:
    void onAccept();

private:
    Ui::CapQuyenDialog *ui = nullptr;
    int m_maTaiKhoan = 0;
};

class SaoLuuDialog : public QDialog {
    Q_OBJECT
public:
    explicit SaoLuuDialog(QWidget *parent = nullptr);
    ~SaoLuuDialog() override;

private slots:
    void onAccept();

private:
    Ui::SaoLuuDialog *ui = nullptr;
};
