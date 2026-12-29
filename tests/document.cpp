#include "Document.h"

#include <QCoreApplication>
#include <QImageReader>
#include <QTemporaryDir>

int main(int argc, char **argv)
{
    qunsetenv("QT_IMAGEIO_MAXALLOC");
    QCoreApplication app(argc, argv);
    QTemporaryDir dir;
    if (!dir.isValid())
        return 1;

    const QSize size(4961, 7016);
    const QString path = dir.filePath("scan.png");
    {
        QImage scan(size, QImage::Format_RGB32);
        scan.fill(Qt::white);
        scan.setPixelColor(size.width() - 1, size.height() - 1, Qt::blue);
        if (!scan.save(path))
            return 2;
    }

    QImageReader::setAllocationLimit(128);
    Document doc;
    if (!doc.load(path) || doc.size() != size)
        return 3;
    if (doc.image().pixelColor(size.width() - 1, size.height() - 1) != Qt::blue)
        return 4;
    return QImageReader::allocationLimit() == 128 ? 0 : 5;
}
