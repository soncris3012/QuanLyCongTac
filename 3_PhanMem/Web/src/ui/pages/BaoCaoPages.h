#pragma once

#include <QWidget>

namespace Ui {
class BaoCaoTapThePage;
class BaoCaoCaNhanPage;
}

class BaoCaoTapThePage : public QWidget {
    Q_OBJECT
public:
    explicit BaoCaoTapThePage(QWidget *parent = nullptr);
    ~BaoCaoTapThePage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshBottomTabs();
    void onNopBaoCao();
    void onGhiNhanThamGia();
    void onThemNhanXet();

private:
    Ui::BaoCaoTapThePage *ui = nullptr;
};

class BaoCaoCaNhanPage : public QWidget {
    Q_OBJECT
public:
    explicit BaoCaoCaNhanPage(QWidget *parent = nullptr);
    ~BaoCaoCaNhanPage() override;

public slots:
    void refresh();

private slots:
    void onSearch();
    void refreshHistory();
    void onNopBaoCao();

private:
    Ui::BaoCaoCaNhanPage *ui = nullptr;
};
