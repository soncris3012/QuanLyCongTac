#pragma once

#include <QWidget>

namespace Ui {
class DanhGiaTapThePage;
class DanhGiaCaNhanPage;
}

class DanhGiaTapThePage : public QWidget {
    Q_OBJECT
public:
    explicit DanhGiaTapThePage(QWidget *parent = nullptr);
    ~DanhGiaTapThePage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshHistory();
    void onDanhGia();

private:
    Ui::DanhGiaTapThePage *ui = nullptr;
};

class DanhGiaCaNhanPage : public QWidget {
    Q_OBJECT
public:
    explicit DanhGiaCaNhanPage(QWidget *parent = nullptr);
    ~DanhGiaCaNhanPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshHistory();
    void onDanhGia();

private:
    Ui::DanhGiaCaNhanPage *ui = nullptr;
};
