// Main.qml
import QtQuick
import QtQuick.Controls

Window {
    id: mainWindow
    width: 1280
    height: 720
    visible: true
    title: "Disabled Wheel TDS"

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: "SplashScreen.qml"

        // Отключаем анимации перехода
        pushEnter: Transition { NumberAnimation { property: "opacity"; from: 1; to: 1; duration: 0 } }
        pushExit: Transition { NumberAnimation { property: "opacity"; from: 1; to: 1; duration: 0 } }
        popEnter: Transition { NumberAnimation { property: "opacity"; from: 1; to: 1; duration: 0 } }
        popExit: Transition { NumberAnimation { property: "opacity"; from: 1; to: 1; duration: 0 } }

        onCurrentItemChanged: {
            if (currentItem) {
                currentItem.forceActiveFocus()
            }
        }
    }
}
