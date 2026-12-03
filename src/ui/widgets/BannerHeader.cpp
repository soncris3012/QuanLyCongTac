#include "ui/widgets/BannerHeader.h"
#include "ui_BannerHeader.h"

#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>
#include <QtMath>

BannerHeader::BannerHeader(QWidget *parent)
    : QWidget(parent), ui(new Ui::BannerHeader) {
    ui->setupUi(this);
    ui->logoLabel->setPixmap(buildEmblemPixmap(38));
    setUserInfo(QStringLiteral("Tiểu đoàn 1"), QDate(2026, 12, 10));
}

BannerHeader::~BannerHeader() {
    delete ui;
}

void BannerHeader::setUserInfo(const QString &displayName, const QDate &date) {
    ui->greetingLabel->setText(QStringLiteral("Xin chào: %1  |  %2")
                                   .arg(displayName, date.toString(QStringLiteral("dd/MM/yyyy"))));
}

void BannerHeader::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter p(this);
    QLinearGradient grad(0, 0, 0, height());
    grad.setColorAt(0.0, QColor(QStringLiteral("#8ec41a")));
    grad.setColorAt(1.0, QColor(QStringLiteral("#689a04")));
    p.fillRect(rect(), grad);

    p.setPen(QColor(QStringLiteral("#568203")));
    p.drawLine(0, height() - 1, width(), height() - 1);
}

QPixmap BannerHeader::buildEmblemPixmap(int sizePx) const {
    const qreal dpr = devicePixelRatioF() > 0 ? devicePixelRatioF() : 1.0;
    const int px = qRound(sizePx * dpr);
    QPixmap out(px, px);
    out.fill(Qt::transparent);

    QPainter painter(&out);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    QPixmap src(QStringLiteral(":/logo.png"));
    if (!src.isNull()) {
        QPainterPath clipPath;
        clipPath.addEllipse(1, 1, px - 2, px - 2);
        painter.setClipPath(clipPath);
        painter.drawPixmap(QRect(1, 1, px - 2, px - 2),
                           src.scaled(px - 2, px - 2, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        painter.setClipping(false);
        painter.setPen(QPen(QColor(QStringLiteral("#ffffff")), dpr * 1.2));
        painter.drawEllipse(QRectF(1, 1, px - 2, px - 2));
    } else {
        painter.setBrush(QColor(QStringLiteral("#0d5c2e")));
        painter.setPen(QPen(QColor(QStringLiteral("#facc15")), dpr * 2.0));
        painter.drawEllipse(QRectF(2, 2, px - 4, px - 4));

        painter.setBrush(QColor(QStringLiteral("#dc2626")));
        painter.setPen(Qt::NoPen);
        QPolygonF star;
        const qreal cx = px * 0.5;
        const qreal cy = px * 0.48;
        const qreal rOuter = px * 0.28;
        const qreal rInner = px * 0.11;
        for (int i = 0; i < 10; ++i) {
            const qreal angle = -M_PI_2 + i * M_PI / 5.0;
            const qreal r = (i % 2 == 0) ? rOuter : rInner;
            star << QPointF(cx + r * qCos(angle), cy + r * qSin(angle));
        }
        painter.drawPolygon(star);
    }

    out.setDevicePixelRatio(dpr);
    return out;
}
