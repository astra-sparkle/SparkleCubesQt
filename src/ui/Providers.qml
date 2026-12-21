import QtQuick
import "Providers" as ProvidersDir

// Provider registry: the only entry point to the Providers directory.
QtObject {
    id: providers

    readonly property var theme: ProvidersDir.Theme {
        source: themeSource
    }
}
