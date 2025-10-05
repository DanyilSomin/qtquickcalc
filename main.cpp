#include "calcpanelmodel.h"

#include "calccore.h"
#include "calcmodel.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include <memory>

int main(int argc, char *argv[])
{
    QGuiApplication app{ argc, argv };

    QQmlApplicationEngine engine;

    const QUrl url{ QStringLiteral("qrc:/qtquickcalc/Main.qml") };
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);

    QAbstractListModel *calcButtonPanelModel{ new CalcButtonModel(&engine) };
    engine.rootContext()->setContextProperty("extCalcButtonPanelModel", calcButtonPanelModel);

    auto *calcModel{ new CalcModel{ std::make_unique<CalcCore>(), &engine } };
    engine.rootContext()->setContextProperty("extCalcModel", calcModel);

    engine.load(url);

    return app.exec();
}
