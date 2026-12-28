#include "SimpleRipple.h"

#include <QPainter>

namespace AnotherRipple {

void SimpleRipple::paintRipple(QPainter *painter, const QPointF &center, qreal radius, qreal progress)
{
    QColor c = color();
    c.setAlphaF(c.alphaF() * (1.0 - progress));
    painter->setBrush(c);
    painter->drawEllipse(center, radius, radius);
}

}
