#include "Canvas.h"
#include "Document.h"
#include "MainWindow.h"

#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QSlider>
#include <QTemporaryDir>

int main(int argc, char **argv)
{
    QTemporaryDir config;
    if (!config.isValid())
        return 1;
    qputenv("XDG_CONFIG_HOME", config.path().toUtf8());
    QApplication app(argc, argv);
    MainWindow window;
    auto *canvas = window.findChild<Canvas *>();
    auto *doc = canvas->document();
    doc->newImage({100, 100}, Qt::red);
    doc->addLayer();
    doc->image().setPixelColor(2, 2, Qt::blue);
    QAction *copyVisible = nullptr;
    for (auto *action : window.findChildren<QAction *>())
        if (action->shortcut() == QKeySequence("Ctrl+Shift+C"))
            copyVisible = action;
    if (!copyVisible || copyVisible->isEnabled())
        return 2;
    canvas->beginRectSelection({1, 1, 8, 8});
    if (!copyVisible->isEnabled())
        return 3;
    auto *clipboard = QApplication::clipboard();
    canvas->copySelection();
    if (clipboard->image().pixelColor(0, 0).alpha() != 0)
        return 4;
    copyVisible->trigger();
    const QImage result = clipboard->image();
    if (result.size() != QSize(8, 8) || result.pixelColor(0, 0) != Qt::red
        || result.pixelColor(1, 1) != Qt::blue || !canvas->hasSelection())
        return 5;
    doc->setLayerVisible(0, false);
    copyVisible->trigger();
    if (clipboard->image().pixelColor(0, 0).alpha() != 0)
        return 6;
    doc->setLayerVisible(0, true);
    QPainterPath triangle;
    triangle.lineTo(10, 0);
    triangle.lineTo(0, 10);
    triangle.closeSubpath();
    canvas->beginFreeSelection(triangle);
    copyVisible->trigger();
    if (clipboard->image().pixelColor(1, 1) != Qt::red
        || clipboard->image().pixelColor(8, 8).alpha() != 0)
        return 7;
    return 0;
}
