#pragma once

#include <QWidget>

namespace Ui {
class TaiKhoanPage;
class NhatKyPage;
class SaoLuuPage;
}

class TaiKhoanPage : public QWidget {
    Q_OBJECT
public:
    explicit TaiKhoanPage(QWidget *parent = nullptr);
    ~TaiKhoanPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshPermissions();
    void onThemTaiKhoan();
    void onDaoKhoa();
    void onCapQuyen();
    void onThuHoiQuyen();

private:
    Ui::TaiKhoanPage *ui = nullptr;
};

class NhatKyPage : public QWidget {
    Q_OBJECT
public:
    explicit NhatKyPage(QWidget *parent = nullptr);
    ~NhatKyPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();

private:
    Ui::NhatKyPage *ui = nullptr;
};

class SaoLuuPage : public QWidget {
    Q_OBJECT
public:
    explicit SaoLuuPage(QWidget *parent = nullptr);
    ~SaoLuuPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void onGhiNhan();

private:
    Ui::SaoLuuPage *ui = nullptr;
};
