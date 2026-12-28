#include "ImageRippleBase.h"

#include <QDebug>
#include <QPainter>
#include <QUrl>

namespace AnotherRipple {

ImageRippleBase::ImageRippleBase(QQuickItem *parent) : AnotherRippleBase(parent)
{
    connect(this, &AnotherRippleBase::colorChanged, this, &ImageRippleBase::retint);
}

// Accepts plain paths, file:// URLs and qrc:/ URLs.
static QString resolvePath(const QString &source)
{
    if (source.startsWith(QLatin1String("qrc:")))
        return QLatin1Char(':') + source.mid(4);
    if (source.startsWith(QLatin1String("file:")))
        return QUrl(source).toLocalFile();
    return source;
}

void ImageRippleBase::setImageSource(const QString &source)
{
    if (m_source == source)
        return;
    m_source = source;

    m_original = QImage();
    if (!source.isEmpty()) {
        QImage img;
        if (img.load(resolvePath(source)))
            m_original = img.convertToFormat(QImage::Format_ARGB32_Premultiplied);
        else
            qWarning() << "AnotherRipple: cannot load image" << source;
    }
    retint();
    emit imageSourceChanged();
}

void ImageRippleBase::retint()
{
    m_tinted = m_original;
    if (m_tinted.isNull())
        return;

    QPainter p(&m_tinted);
    p.setCompositionMode(QPainter::CompositionMode_SourceAtop);
    p.fillRect(m_tinted.rect(), color());
    p.end();
    update();
}

}
