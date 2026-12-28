#include "AnotherRippleBase.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QRectF>
#include <QtMath>
#include <algorithm>

namespace AnotherRipple {

namespace {
constexpr int kFrameIntervalMs = 16;

template <typename T>
void updateIfChanged(T &member, const T &value, AnotherRippleBase *self, void (AnotherRippleBase::*signal)())
{
    if (member == value)
        return;
    member = value;
    (self->*signal)();
}
} // namespace

AnotherRippleBase::AnotherRippleBase(QQuickItem *parent) : QQuickPaintedItem(parent)
{
    setAntialiasing(true);
    setAcceptedMouseButtons(Qt::LeftButton);

    m_clock.start();
    m_timer.setTimerType(Qt::PreciseTimer);
    m_timer.setInterval(kFrameIntervalMs);
    connect(&m_timer, &QTimer::timeout, this, &AnotherRippleBase::tick);

    // Repaint when a visual property changes while ripples are running.
    connect(this, &AnotherRippleBase::colorChanged, this, [this] { update(); });
}

qreal AnotherRippleBase::nowMs() const
{
    return m_clock.nsecsElapsed() / 1.0e6;
}

void AnotherRippleBase::pressed(qreal x, qreal y)
{
    addRipple(QPointF(x, y));
}

void AnotherRippleBase::mousePressEvent(QMouseEvent *event)
{
    addRipple(event->position());
    event->setAccepted(m_acceptEvent);
}

void AnotherRippleBase::mouseReleaseEvent(QMouseEvent *event)
{
    // Only reached when the press was accepted (we hold the grab).
    event->setAccepted(m_acceptEvent);
}

void AnotherRippleBase::addRipple(const QPointF &pos)
{
    m_ripples.append({pos, nowMs()});
    if (!m_timer.isActive())
        m_timer.start();
    update();
}

void AnotherRippleBase::tick()
{
    const qreal now = nowMs();
    m_ripples.removeIf([&](const Ripple &r) { return now - r.startMs >= m_duration; });

    update();
    if (m_ripples.isEmpty()) {
        m_timer.stop();
        emit stop();
    }
}

void AnotherRippleBase::paint(QPainter *painter)
{
    if (m_ripples.isEmpty())
        return;

    const QRectF bounds(0, 0, width(), height());
    if (bounds.isEmpty())
        return;

    painter->setPen(Qt::NoPen);

    if (m_clipRadius > 0 || m_xClipRadius > 0 || m_yClipRadius > 0) {
        QPainterPath path;
        path.addRoundedRect(bounds,
                            m_xClipRadius > 0 ? m_xClipRadius : m_clipRadius,
                            m_yClipRadius > 0 ? m_yClipRadius : m_clipRadius);
        painter->setClipPath(path);
    }

    const qreal now = nowMs();
    for (const Ripple &r : std::as_const(m_ripples)) {
        const qreal t = (now - r.startMs) / m_duration;
        if (t < 0 || t >= 1)
            continue;

        // Radius that reaches the farthest corner, so the ripple always fills the item.
        const qreal maxRadius = std::max({
            std::hypot(r.pos.x(), r.pos.y()),
            std::hypot(bounds.width() - r.pos.x(), r.pos.y()),
            std::hypot(r.pos.x(), bounds.height() - r.pos.y()),
            std::hypot(bounds.width() - r.pos.x(), bounds.height() - r.pos.y())});
        const qreal radius = maxRadius * m_easing.valueForProgress(t);

        painter->save();
        paintRipple(painter, r.pos, radius, t);
        painter->restore();
    }
}

void AnotherRippleBase::setColor(const QColor &color)
{
    updateIfChanged(m_color, color, this, &AnotherRippleBase::colorChanged);
}

void AnotherRippleBase::setAcceptEvent(bool accept)
{
    updateIfChanged(m_acceptEvent, accept, this, &AnotherRippleBase::acceptEventChanged);
}

void AnotherRippleBase::setClipRadius(qreal radius)
{
    updateIfChanged(m_clipRadius, std::max<qreal>(0, radius), this, &AnotherRippleBase::clipRadiusChanged);
    update();
}

void AnotherRippleBase::setXClipRadius(qreal radius)
{
    updateIfChanged(m_xClipRadius, std::max<qreal>(0, radius), this, &AnotherRippleBase::xClipRadiusChanged);
    update();
}

void AnotherRippleBase::setYClipRadius(qreal radius)
{
    updateIfChanged(m_yClipRadius, std::max<qreal>(0, radius), this, &AnotherRippleBase::yClipRadiusChanged);
    update();
}

void AnotherRippleBase::setDuration(int msecs)
{
    updateIfChanged(m_duration, std::max(1, msecs), this, &AnotherRippleBase::durationChanged);
}

} // namespace AnotherRipple
