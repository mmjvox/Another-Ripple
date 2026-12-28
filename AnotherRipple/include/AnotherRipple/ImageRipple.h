#ifndef IMAGERIPPLE_H
#define IMAGERIPPLE_H

#include "ImageRippleBase.h"

namespace AnotherRipple {
/// The image (tinted with `color`) is revealed through a growing circle,
/// scaled to fill the item (aspect-crop), and fades out.
class ImageRipple : public ImageRippleBase
{
    Q_OBJECT
public:
    explicit ImageRipple(QQuickItem *parent = nullptr) : ImageRippleBase(parent) {}

protected:
    void paintRipple(QPainter *painter, const QPointF &center, qreal radius, qreal progress) override;
};
}
#endif // IMAGERIPPLE_H
