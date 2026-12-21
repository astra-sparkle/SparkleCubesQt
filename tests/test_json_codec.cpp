#include <QJsonDocument>
#include <QJsonObject>
#include <QtTest>

#include "core/JsonCodec.h"

using namespace scqt;

class TestJsonCodec : public QObject {
    Q_OBJECT

private slots:
    void parsePackagesKeepsDataAndError();
    void parseOptionalPackageAcceptsNull();
    void parsePluginsMapsStatusFields();
    void parseUpdatesMapsItems();
};

void TestJsonCodec::parsePackagesKeepsDataAndError() {
    const QByteArray payload = R"({
        "data": [{
            "id": "firefox",
            "name": "Firefox",
            "version": "120",
            "source": "arch",
            "description": "Browser",
            "install_size": 100,
            "download_size": null,
            "author": "Mozilla",
            "last_update": "2026-01-01",
            "source_warning": null
        }],
        "error": "partial"
    })";
    QJsonObject object;
    QString error;
    QVERIFY(json::parseObject(QString::fromUtf8(payload), &object, &error));

    const auto result = json::parsePackages(json::envelope(object));
    QCOMPARE(result.error, QStringLiteral("partial"));
    QCOMPARE(result.data.size(), 1);
    QCOMPARE(result.data.at(0).id, QStringLiteral("firefox"));
    QCOMPARE(result.data.at(0).name, QStringLiteral("Firefox"));
    QVERIFY(result.data.at(0).installSize.has_value());
    QCOMPARE(*result.data.at(0).installSize, qint64(100));
    QVERIFY(!result.data.at(0).downloadSize.has_value());
    QVERIFY(result.data.at(0).sourceWarning.isEmpty());
}

void TestJsonCodec::parseOptionalPackageAcceptsNull() {
    QJsonObject object;
    object.insert(QStringLiteral("data"), QJsonValue::Null);
    object.insert(QStringLiteral("error"), QJsonValue::Null);

    const auto result = json::parseOptionalPackage(json::envelope(object));
    QVERIFY(result.error.isEmpty());
    QVERIFY(!result.data.has_value());
}

void TestJsonCodec::parsePluginsMapsStatusFields() {
    const QByteArray payload = R"({
        "data": [{
            "id": "flatpak",
            "name": "Flatpak",
            "description": "Flatpak backend",
            "repository": "official",
            "version": "1.0",
            "kind": "official",
            "installed_version": null,
            "compatible": true,
            "installable": false,
            "reason": "not released",
            "role": "backend",
            "features": ["search", "install"]
        }],
        "error": null
    })";
    QJsonObject object;
    QString error;
    QVERIFY(json::parseObject(QString::fromUtf8(payload), &object, &error));

    const auto result = json::parsePlugins(json::envelope(object));
    QVERIFY(result.error.isEmpty());
    QCOMPARE(result.data.size(), 1);
    const BackendStatus &status = result.data.at(0);
    QCOMPARE(status.id, QStringLiteral("flatpak"));
    QVERIFY(!status.installed());
    QVERIFY(status.compatible);
    QVERIFY(!status.installable);
    QCOMPARE(status.reason, QStringLiteral("not released"));
    QCOMPARE(status.features, QStringList({"search", "install"}));
}

void TestJsonCodec::parseUpdatesMapsItems() {
    const QByteArray payload = R"({
        "data": [{
            "package_id": "firefox",
            "name": "Firefox",
            "old_version": "1.0",
            "new_version": "1.1",
            "source": "arch",
            "download_size": 2048
        }],
        "error": null
    })";
    QJsonObject object;
    QString error;
    QVERIFY(json::parseObject(QString::fromUtf8(payload), &object, &error));

    const auto result = json::parseUpdates(json::envelope(object));
    QVERIFY(result.error.isEmpty());
    QCOMPARE(result.data.size(), 1);
    QCOMPARE(result.data.at(0).packageId, QStringLiteral("firefox"));
    QCOMPARE(result.data.at(0).newVersion, QStringLiteral("1.1"));
    QCOMPARE(*result.data.at(0).downloadSize, qint64(2048));
}

QTEST_GUILESS_MAIN(TestJsonCodec)
#include "test_json_codec.moc"
