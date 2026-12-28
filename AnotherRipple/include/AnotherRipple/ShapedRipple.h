#ifndef SHAPEDRIPPLE_H
#define SHAPEDRIPPLE_H

#include "AnotherRippleBase.h"

namespace AnotherRipple {
/// Like SimpleRipple but the ripple is an expanding square.
class ShapedRipple : public AnotherRippleBase
{
    Q_OBJECT
public:
    explicit ShapedRipple(QQuickItem *parent = nullptr) : AnotherRippleBase(parent) {}

protected:
    void paintRipple(QPainter *painter, const QPointF &center, qreal radius, qreal progress) override;
};
}
#endif // SHAPEDRIPPLE_H
