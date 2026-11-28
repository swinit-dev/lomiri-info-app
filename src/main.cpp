#include "systeminfo.h"

#include <QGuiApplication>
#include <QIcon>
#include <QPixmap>
#include <QQmlEngine>
#include <QQuickImageProvider>
#include <QQuickItem>
#include <QQuickView>
#include <QUrl>
#include <qqml.h>

namespace {

class DistroIconProvider : public QQuickImageProvider
{
public:
    DistroIconProvider()
        : QQuickImageProvider(QQuickImageProvider::Pixmap)
    {
    }

    QPixmap requestPixmap(const QString &id, QSize *size, const QSize &requestedSize) override
    {
        const QSize target = requestedSize.isValid() ? requestedSize : QSize(256, 256);
        const QPixmap pixmap = QIcon::fromTheme(id).pixmap(target);
        if (size)
            *size = pixmap.size();
        return pixmap;
    }
};

}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
#ifdef CLICK_MODE
    app.setApplicationName(QStringLiteral("info.swinit-dev"));
#else
    app.setApplicationName(QStringLiteral("lomiri-info-app"));
    app.setDesktopFileName(QStringLiteral("lomiri-info-app"));
#endif

    qmlRegisterType<SystemInfo>("LomiriInfo", 1, 0, "SystemInfo");

    QQuickView view;
    view.engine()->addImageProvider(QStringLiteral("distro"), new DistroIconProvider);
    view.setTitle(QStringLiteral("Info"));
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    view.setSource(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    if (view.status() == QQuickView::Error)
        return 1;

#ifndef CLICK_MODE
    if (QQuickItem *root = view.rootObject())
        root->setProperty("applicationName", QStringLiteral("lomiri-info-app"));
#endif

    view.show();
    return app.exec();
}
