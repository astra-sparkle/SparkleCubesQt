#include <QtTest>

#include "bridge/CoreBridge.h"
#include "bridge/ListModels.h"
#include "core/CoreClient.h"

using namespace scqt;

namespace {

Package makePackage(const QString &id, const QString &source = QStringLiteral("arch")) {
    Package package;
    package.id = id;
    package.name = id;
    package.version = QStringLiteral("1.0");
    package.source = source;
    return package;
}

class FakeClient : public CoreClient {
public:
    QVector<Package> browse;
    QVector<Package> searchResults;
    QVector<Package> installed;
    QString installError;
    int searchCalls = 0;
    int refreshPackagesCalls = 0;

    QString coreVersion() const override { return QStringLiteral("test"); }

    void loadPlugins(StringListCallback callback) override {
        callback({QStringList{}, QString()});
    }

    void reloadProviders(StringListCallback callback) override {
        callback({QStringList{}, QString()});
    }

    void listSources(StringListCallback callback) override {
        callback({QStringList{QStringLiteral("arch")}, QString()});
    }

    void refreshPackages(PackageListCallback callback) override {
        ++refreshPackagesCalls;
        callback({installed, QString()});
    }

    void refreshUpdates(UpdateListCallback callback) override {
        callback({QVector<UpdateItem>{}, QString()});
    }

    void searchPackages(
        const QString &query,
        const QString &,
        PackageListCallback callback
    ) override {
        ++searchCalls;
        if (query.trimmed().isEmpty()) {
            callback({browse, QString()});
        } else {
            callback({searchResults, QString()});
        }
    }

    void resolvePackage(
        const QString &packageId,
        const QString &source,
        OptionalPackageCallback callback
    ) override {
        callback({makePackage(packageId, source), QString()});
    }

    void install(
        const QString &,
        const QString &,
        StringListCallback callback
    ) override {
        callback({QStringList{}, installError});
    }

    void uninstall(
        const QString &,
        const QString &,
        StringListCallback callback
    ) override {
        callback({QStringList{}, QString()});
    }

    void applyUpdates(
        const QStringList &,
        StringListCallback callback
    ) override {
        callback({QStringList{}, QString()});
    }

    void listPlugins(PluginListCallback callback) override {
        callback({QVector<BackendStatus>{}, QString()});
    }

    void installPlugin(
        const QString &,
        OptionalRecordCallback callback
    ) override {
        callback({std::nullopt, QString()});
    }

    void installPluginFromUrl(
        const QString &,
        const QString &,
        bool,
        const QString &,
        OptionalRecordCallback callback
    ) override {
        callback({std::nullopt, QString()});
    }

    void uninstallPlugin(
        const QString &,
        BoolCallback callback
    ) override {
        callback({false, QString()});
    }

    void reloadPlugins(
        const QString &,
        StringListCallback callback
    ) override {
        callback({QStringList{}, QString()});
    }
};

QString firstPackageName(QObject *object) {
    auto *model = qobject_cast<PackageListModel *>(object);
    if (model == nullptr || model->rowCount() == 0) {
        return {};
    }
    return model->data(model->index(0, 0), PackageListModel::NameRole).toString();
}

} // namespace

class TestBridge : public QObject {
    Q_OBJECT

private slots:
    void searchResultsSurviveTopPageSwitch();
    void installedSearchModeFiltersInstalledPackages();
    void emptySearchRestoresReadyStatus();
    void failedInstallKeepsErrorStatusAfterRefresh();
};

void TestBridge::searchResultsSurviveTopPageSwitch() {
    FakeClient client;
    client.browse = {makePackage(QStringLiteral("browse"))};
    client.searchResults = {makePackage(QStringLiteral("foo"))};
    CoreBridge bridge(&client);

    bridge.setTopPage(QStringLiteral("search"));
    bridge.runSearch(QStringLiteral("foo"));
    QCOMPARE(firstPackageName(bridge.searchModel()), QStringLiteral("foo"));

    bridge.setTopPage(QStringLiteral("install"));
    QCOMPARE(firstPackageName(bridge.packageModel()), QStringLiteral("browse"));
    QCOMPARE(firstPackageName(bridge.searchModel()), QStringLiteral("foo"));

    bridge.setTopPage(QStringLiteral("search"));
    QCOMPARE(firstPackageName(bridge.searchModel()), QStringLiteral("foo"));
}

void TestBridge::installedSearchModeFiltersInstalledPackages() {
    FakeClient client;
    client.searchResults = {makePackage(QStringLiteral("foo"))};
    client.installed = {
        makePackage(QStringLiteral("foo-installed")),
        makePackage(QStringLiteral("unrelated")),
    };
    CoreBridge bridge(&client);

    bridge.setTopPage(QStringLiteral("search"));
    bridge.runSearch(QStringLiteral("foo"));
    const int searchCallsAfterTypeSearch = client.searchCalls;
    QCOMPARE(firstPackageName(bridge.searchModel()), QStringLiteral("foo"));

    bridge.setSearchMode(QStringLiteral("installed"));
    QVERIFY(client.refreshPackagesCalls > 0);
    QCOMPARE(client.searchCalls, searchCallsAfterTypeSearch);
    auto *model = qobject_cast<PackageListModel *>(bridge.searchModel());
    QVERIFY(model != nullptr);
    QCOMPARE(model->rowCount(), 1);
    QCOMPARE(firstPackageName(bridge.searchModel()), QStringLiteral("foo-installed"));
}

void TestBridge::emptySearchRestoresReadyStatus() {
    FakeClient client;
    CoreBridge bridge(&client);

    bridge.setTopPage(QStringLiteral("search"));
    bridge.runSearch(QStringLiteral("   "));

    QVERIFY(!bridge.busy());
    QCOMPARE(bridge.statusKind(), QStringLiteral("ready"));
    QCOMPARE(bridge.statusText(), QStringLiteral("就绪"));
}

void TestBridge::failedInstallKeepsErrorStatusAfterRefresh() {
    FakeClient client;
    client.browse = {makePackage(QStringLiteral("browse"))};
    client.installError = QStringLiteral("boom");
    CoreBridge bridge(&client);

    bridge.requestInstall(QStringLiteral("foo"), QStringLiteral("arch"));

    QVERIFY(bridge.warningVisible());
    QCOMPARE(bridge.warningTitle(), QStringLiteral("安装失败"));
    QCOMPARE(bridge.statusKind(), QStringLiteral("error"));
    QCOMPARE(bridge.statusText(), QStringLiteral("失败"));
}

QTEST_GUILESS_MAIN(TestBridge)
#include "test_bridge.moc"
