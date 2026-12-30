import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: menuRoot

    Image {
        id: image1
        width: 1280
        height: 221
        anchors.top: parent.top
        anchors.topMargin: 0
        source: "images/logo.png"
        anchors.horizontalCenter: parent.horizontalCenter
        autoTransform: true
        z: 1
        fillMode: Image.PreserveAspectFit
    }

    Rectangle {
        anchors.fill: parent
        z: 0
        color: "Black"
    }

    Image {
        id: image
        width: 1030
        height: 548
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: -6
        anchors.bottomMargin: 0
        source: "images/main_menu_bg.png"
        z: 0
        autoTransform: true
        transformOrigin: Item.BottomRight
        fillMode: Image.PreserveAspectFit
    }

    Row {
        id: row
        width: 402
        height: 213
        anchors.centerIn: parent
        layoutDirection: Qt.RightToLeft
        topPadding: 2

        Button {
            id: start
            width: 200
            height: 200
            opacity: 1
            text: qsTr("")
            clip: false
            antialiasing: false
            icon.height: 200
            icon.width: 200
            icon.color: "#00000000"
            flat: true
            z: 3
            icon.source: "images/start_button.png"

            // Убирает системную белую подложку
            background: Item {}

            onClicked: stackView.push("GameView.qml", StackView.Immediate)
        }

        Button {
            id: exit
            width: 200
            height: 200
            text: qsTr("")
            z: 3
            icon.width: 200
            icon.source: "images/exit_button.png"
            icon.height: 200
            icon.color: "#00000000"
            flat: true

            // Убирает системную белую подложку
            background: Item {}

            onClicked: { Qt.quit() }
        }
    }

    Label {
        id: label
        width: 642
        height: 44
        text: "Developed by Arman Makishev | Powered by Qt & Qt Designer"
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: 0
        anchors.bottomMargin: 0
        horizontalAlignment: Text.AlignRight
        z: 5
        transformOrigin: Item.BottomRight
        font.pointSize: 17
        font.family: "Arial"
        font.bold: true
    }

    ColorAnimation {
        id: color1
        target: image1
        paused: false
        alwaysRunToEnd: true
        running: true
        to: "#00000000"
    }
}
