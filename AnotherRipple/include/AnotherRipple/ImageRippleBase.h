#ifndef IMAGERIPPLEBASE_H
#define IMAGERIPPLEBASE_H

#include <QImage>
#include "AnotherRippleBase.h"

namespace AnotherRipple {
/// Shared image loading + tinting for IconRipple and ImageRipple.
/// The original image is kept, so changing `color` re-tints from scratch.
class ImageRippleBase : public AnotherRippleBase
{
    Q_OBJECT
    Q_PROPERTY(QString imageSource READ imageSource WRITE setImageSource NOTIFY imageSourceChanged)
public:
    explicit ImageRippleBase(QQuickItem *parent = nullptr);

    QString imageSource() const { return m_source; }
    void setImageSource(const QString &source);

signals:
    void imageSourceChanged();

protected:
    const QImage &tintedImage() const { return m_tinted; }

private:
    void retint();

    QString m_source;
    QImage m_original;
    QImage m_tinted;
};
}
#endif // IMAGERIPPLEBASE_H
