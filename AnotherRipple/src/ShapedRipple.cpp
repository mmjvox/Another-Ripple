#include "ShapedRipple.h"

#include <QPainter>

namespace AnotherRipple {

void ShapedRipple::paintRipple(QPainter *painter, const QPointF &center, qreal radius, qreal progress)
{
    QColor c = color();
    c.setAlphaF(c.alphaF() * (1.0 - progress));
    painter->setBrush(c);
    painter->drawRect(QRectF(center.x() - radius, center.y() - radius, radius * 2, radius * 2));
}

}
