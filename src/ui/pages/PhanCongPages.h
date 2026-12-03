#pragma once

#include <QWidget>

namespace Ui {
class PhanCongDonViPage;
class ViecNhoCaNhanPage;
class LichBanPage;
}

class PhanCongDonViPage : public QWidget {
    Q_OBJECT
public:
    explicit PhanCongDonViPage(QWidget *parent = nullptr);
    ~PhanCongDonViPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void onThem();
    void onSua();
    void onXoa();

private:
    Ui::PhanCongDonViPage *ui = nullptr;
};

class ViecNhoCaNhanPage : public QWidget {
    Q_OBJECT
public:
    explicit ViecNhoCaNhanPage(QWidget *parent = nullptr);
    ~ViecNhoCaNhanPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshAssignees();
    void onChiaViecNho();
    void onGiaoCaNhan();
    void onGoCaNhan();

private:
    Ui::ViecNhoCaNhanPage *ui = nullptr;
};

class LichBanPage : public QWidget {
    Q_OBJECT
public:
    explicit LichBanPage(QWidget *parent = nullptr);
    ~LichBanPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void onThem();
    void onXoa();

private:
    Ui::LichBanPage *ui = nullptr;
};
