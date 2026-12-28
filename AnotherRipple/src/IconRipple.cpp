#include "IconRipple.h"

#include <QPainter>
#include <algorithm>

namespace AnotherRipple {

void IconRipple::setBounce(Bounce bounce)
{
    if (m_bounce == bounce)
        return;
    m_bounce = bounce;
    emit bounceChanged();
    update();
}

void IconRipple::paintRipple(QPainter *painter, const QPointF &center, qreal radius, qreal progress)
{
    const QImage &img = tintedImage();
    if (img.isNull() || radius <= 0)
        return;

    painter->setRenderHint(QPainter::SmoothPixmapTransform);
    painter->setOpacity(1.0 - progress);
    painter->translate(center);
    switch (m_bounce) {
    case ClockWise:         painter->rotate(90.0 * progress);  break;
    case Counter_ClockWise: painter->rotate(-90.0 * progress); break;
    case None:              break;
    }

    // Fit the icon into the (2*radius) square, keeping its aspect ratio.
    const qreal scale = 2 * radius / std::max(img.width(), img.height());
    const QSizeF size(img.width() * scale, img.height() * scale);
    painter->drawImage(QRectF(QPointF(-size.width() / 2, -size.height() / 2), size), img);
}

}
