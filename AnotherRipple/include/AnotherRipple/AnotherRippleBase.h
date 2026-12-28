#ifndef ANOTHERRIPPLEBASE_H
#define ANOTHERRIPPLEBASE_H

#include <QColor>
#include <QElapsedTimer>
#include <QEasingCurve>
#include <QList>
#include <QPointF>
#include <QTimer>
#include <QtQuick/QQuickPaintedItem>

class QPainter;
class QMouseEvent;

namespace AnotherRipple {

/*!
 * Common behaviour of every ripple item: it keeps the list of active ripples,
 * drives a GUI-thread timer while any ripple is alive, clips the painting to a
 * rounded rectangle and asks the subclass to draw each ripple.
 *
 * Everything runs on the GUI thread; there is no shared state between threads.
 */
class AnotherRippleBase : public QQuickPaintedItem
{
    Q_OBJECT
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(bool acceptEvent READ acceptEvent WRITE setAcceptEvent NOTIFY acceptEventChanged)
    Q_PROPERTY(qreal clipRadius READ clipRadius WRITE setClipRadius NOTIFY clipRadiusChanged)
    Q_PROPERTY(qreal xClipRadius READ xClipRadius WRITE setXClipRadius NOTIFY xClipRadiusChanged)
    Q_PROPERTY(qreal yClipRadius READ yClipRadius WRITE setYClipRadius NOTIFY yClipRadiusChanged)
    Q_PROPERTY(int duration READ duration WRITE setDuration NOTIFY durationChanged)
public:
    explicit AnotherRippleBase(QQuickItem *parent = nullptr);

    Q_INVOKABLE void pressed(qreal x, qreal y);

    QColor color() const { return m_color; }
    void setColor(const QColor &color);

    bool acceptEvent() const { return m_acceptEvent; }
    void setAcceptEvent(bool accept);

    qreal clipRadius() const { return m_clipRadius; }
    void setClipRadius(qreal radius);
    qreal xClipRadius() const { return m_xClipRadius; }
    void setXClipRadius(qreal radius);
    qreal yClipRadius() const { return m_yClipRadius; }
    void setYClipRadius(qreal radius);

    /// Lifetime of one ripple in milliseconds.
    int duration() const { return m_duration; }
    void setDuration(int msecs);

    void paint(QPainter *painter) final;

signals:
    /// Emitted when the last running ripple has finished.
    void stop();
    void colorChanged();
    void acceptEventChanged();
    void clipRadiusChanged();
    void xClipRadiusChanged();
    void yClipRadiusChanged();
    void durationChanged();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

    /*!
     * Draw one ripple. The painter is already clipped and has no pen.
     * \param center   press position in item coordinates
     * \param radius   current radius, grows until it covers the whole item
     * \param progress 0..1 over the ripple lifetime (linear)
     */
    virtual void paintRipple(QPainter *painter, const QPointF &center,
                             qreal radius, qreal progress) = 0;

private:
    struct Ripple {
        QPointF pos;
        qreal startMs;
    };

    void addRipple(const QPointF &pos);
    void tick();
    qreal nowMs() const;

    QList<Ripple> m_ripples;
    QTimer m_timer;
    QElapsedTimer m_clock;
    QEasingCurve m_easing{QEasingCurve::OutQuad};
    QColor m_color{0x20, 0x00, 0x00, 0x20};
    qreal m_clipRadius = 0, m_xClipRadius = 0, m_yClipRadius = 0;
    int m_duration = 600;
    bool m_acceptEvent = false;
};

} // namespace AnotherRipple
#endif // ANOTHERRIPPLEBASE_H
