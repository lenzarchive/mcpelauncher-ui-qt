import QtQuick
import QtQuick.Layouts
import "Components"

ColumnLayout {
    width: parent.width
    spacing: 10

    readonly property var flag: [{text: qsTr("Default"), value: ""}, {text: qsTr("On"), value: "1"}]
    readonly property var tristate: flag.concat([{text: qsTr("Off"), value: "0"}])

    component Header: MText {
        font.bold: true
        Layout.topMargin: 10
    }

    component Option: RowLayout {
        property string label
        property string name
        property var options
        MText {
            text: label
            Layout.fillWidth: true
        }
        MComboBox {
            Layout.preferredWidth: 160
            textRole: "text"
            valueRole: "value"
            model: options
            Component.onCompleted: currentIndex = Math.max(0, indexOfValue(launcherSettings.envValue("MCPELAUNCHER_" + name)))
            onActivated: launcherSettings.setEnvValue("MCPELAUNCHER_" + name, currentValue)
        }
    }

    Header { text: qsTr("Input") }
    Option { label: qsTr("Raw mouse input"); name: "CLIENT_RAW_INPUT"; options: flag }
    Option {
        label: qsTr("Forced input mode")
        name: "CLIENT_FORCED_INPUT_MODE"
        options: [{text: qsTr("Default"), value: ""}, {text: qsTr("Touch"), value: "0"}, {text: qsTr("Mouse"), value: "1"}, {text: qsTr("Gamepad"), value: "2"}]
    }
    Option {
        label: qsTr("Input mode switch delay")
        name: "CLIENT_INPUT_SWITCH_DELAY"
        options: [{text: qsTr("Default (100 ms)"), value: ""}, {text: "0 ms", value: "0"}, {text: "250 ms", value: "250"}, {text: "500 ms", value: "500"}, {text: "1000 ms", value: "1000"}]
    }

    Header { text: qsTr("Compatibility") }
    Option { label: qsTr("Patch FMOD"); name: "PATCH_FMOD"; options: tristate }

    Header { text: qsTr("Privacy") }
    Option { label: qsTr("Disable telemetry"); name: "DISABLE_TELEMETRY"; options: flag }

    Header { text: qsTr("Diagnostics") }
    Option { label: qsTr("Trace compatibility layer"); name: "TRACE_COMPAT"; options: flag }
    Option { label: qsTr("Trace PairIP"); name: "TRACE_PAIRIP"; options: flag }
    Option {
        label: qsTr("Linker verbosity")
        name: "LINKER_VERBOSITY"
        options: [{text: qsTr("Default"), value: ""}, {text: "1", value: "1"}, {text: "2", value: "2"}, {text: "3", value: "3"}]
    }
}
