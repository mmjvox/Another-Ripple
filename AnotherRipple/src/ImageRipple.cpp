#include "ImageRipple.h"

#include <QPainter>
#include <QPainterPath>

namespace AnotherRipple {

void ImageRipple::paintRipple(QPainter *painter, const QPointF &center, qreal radius, qreal progress)
{
    const QImage &img = tintedImage();
    if (img.isNull() || radius <= 0)
        return;

    QPainterPath circle;
    circle.addEllipse(center, radius, radius);
    painter->setClipPath(circle, Qt::IntersectClip);
    painter->setRenderHint(QPainter::SmoothPixmapTransform);
    painter->setOpacity(1.0 - progress);

    // Aspect-crop the image to the item.
    const QRectF target(0, 0, width(), height());
    QRectF source(0, 0, img.width(), img.height());
    const qreal targetRatio = target.width() / target.height();
    if (source.width() / source.height() > targetRatio) {
        const qreal w = source.height() * targetRatio;
        source.setX((source.width() - w) / 2);
        source.setWidth(w);
    } else {
        const qreal h = source.width() / targetRatio;
        source.setY((source.height() - h) / 2);
        source.setHeight(h);
    }
    painter->drawImage(target, img, source);
}

}
