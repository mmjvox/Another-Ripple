#ifndef ICONRIPPLE_H
#define ICONRIPPLE_H

#include "ImageRippleBase.h"

namespace AnotherRipple {
/// A tinted icon grows from the press point while fading, optionally spinning.
class IconRipple : public ImageRippleBase
{
    Q_OBJECT
    Q_PROPERTY(Bounce bounce READ bounce WRITE setBounce NOTIFY bounceChanged)
public:
    enum Bounce
    {
        None = -1,
        ClockWise = 1,
        Counter_ClockWise
    };
    Q_ENUM(Bounce)

    explicit IconRipple(QQuickItem *parent = nullptr) : ImageRippleBase(parent) {}

    Bounce bounce() const { return m_bounce; }
    void setBounce(Bounce bounce);

signals:
    void bounceChanged();

protected:
    void paintRipple(QPainter *painter, const QPointF &center, qreal radius, qreal progress) override;

private:
    Bounce m_bounce = None;
};
}
#endif // ICONRIPPLE_H
