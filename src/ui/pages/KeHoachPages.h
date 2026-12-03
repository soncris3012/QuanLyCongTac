#pragma once

#include <QWidget>

namespace Ui {
class KeHoachPage;
class CongViecPage;
class MauCongViecPage;
class LichDinhKyPage;
}

class KeHoachPage : public QWidget {
    Q_OBJECT
public:
    explicit KeHoachPage(QWidget *parent = nullptr);
    ~KeHoachPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void updateActionButtons();
    void onLapKeHoach();
    void onSuaKeHoach();
    void onXoaKeHoach();
    void onTrinhHoSo();

private:
    Ui::KeHoachPage *ui = nullptr;
};

class CongViecPage : public QWidget {
    Q_OBJECT
public:
    explicit CongViecPage(QWidget *parent = nullptr);
    ~CongViecPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshDetailTabs();
    void updateActionButtons();
    void onThemCongViec();
    void onSuaCongViec();
    void onXoaCongViec();
    void onPhanCong();
    void onTrinhHoSo();
    void onXuatCsv();

private:
    void reloadKeHoachFilter();

    Ui::CongViecPage *ui = nullptr;
};

class MauCongViecPage : public QWidget {
    Q_OBJECT
public:
    explicit MauCongViecPage(QWidget *parent = nullptr);
    ~MauCongViecPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void onThemMau();
    void onSuaMau();
    void onXoaMau();

private:
    Ui::MauCongViecPage *ui = nullptr;
};

class LichDinhKyPage : public QWidget {
    Q_OBJECT
public:
    explicit LichDinhKyPage(QWidget *parent = nullptr);
    ~LichDinhKyPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void onThemLich();
    void onSuaLich();
    void onDaoTrangThai();
    void onSinhCongViec();

private:
    Ui::LichDinhKyPage *ui = nullptr;
};
