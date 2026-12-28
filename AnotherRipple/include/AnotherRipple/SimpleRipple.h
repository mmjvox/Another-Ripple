#ifndef SIMPLERIPPLE_H
#define SIMPLERIPPLE_H

#include "AnotherRippleBase.h"

namespace AnotherRipple {
/// Classic expanding, fading circle.
class SimpleRipple : public AnotherRippleBase
{
    Q_OBJECT
public:
    explicit SimpleRipple(QQuickItem *parent = nullptr) : AnotherRippleBase(parent) {}

protected:
    void paintRipple(QPainter *painter, const QPointF &center, qreal radius, qreal progress) override;
};
}
#endif // SIMPLERIPPLE_H
