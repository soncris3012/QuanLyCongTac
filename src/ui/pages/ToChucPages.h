#pragma once

#include <QWidget>

namespace Ui {
class DonViPage;
class QuanNhanPage;
class DanhMucPage;
}

class DonViPage : public QWidget {
    Q_OBJECT
public:
    explicit DonViPage(QWidget *parent = nullptr);
    ~DonViPage() override;

public slots:
    void refresh();

private slots:
    void onThem();
    void onSua();
    void onDaoTrangThai();

private:
    Ui::DonViPage *ui = nullptr;
};

class QuanNhanPage : public QWidget {
    Q_OBJECT
public:
    explicit QuanNhanPage(QWidget *parent = nullptr);
    ~QuanNhanPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshQuaTrinh();
    void onThem();
    void onDieuChuyen();

private:
    Ui::QuanNhanPage *ui = nullptr;
};

class DanhMucPage : public QWidget {
    Q_OBJECT
public:
    explicit DanhMucPage(QWidget *parent = nullptr);
    ~DanhMucPage() override;

public slots:
    void refresh();

private slots:
    void onThemDanhMuc();

private:
    Ui::DanhMucPage *ui = nullptr;
};
