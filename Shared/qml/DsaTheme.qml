import QtQuick
import Calcite as C

Item {
    Binding {
        target: C.Calcite
        property: "useSystemTheme"
        value: false
    }

    Binding {
        target: C.Calcite
        property: "theme"
        value: C.Calcite.Dark
    }
}
