import QtQuick

Item {
    id: root

    required property var gameWorld

    // 1. ФОН / СЕТКА ПОЛА
    Repeater {
        model: 20 // 20x20 плиток
        delegate: Repeater {
            required property int index
            property int row: index
            model: 20
            delegate: Rectangle {
                required property int index
                x: index * 64
                y: row * 64
                width: 64
                height: 64
                color: (index + row) % 2 === 0 ? "#2d2d2d" : "#252525"
                border.color: "#1f1f1f"
            }
        }
    }

    // 2. СТАТИЧЕСКИЕ ОБЪЕКТЫ (Стены, Препятствия)
    Repeater {
        model: root.gameWorld.staticObjects

        delegate: Item {
            required property var modelData

            x: modelData.x - modelData.width / 2
            y: modelData.y - modelData.height / 2
            width: modelData.width
            height: modelData.height

            // Отрисовка в зависимости от типа
            Rectangle {
                anchors.fill: parent
                color: modelData.type === "wall" ? "#555555" : "#2e7d32"
                border.color: "black"
                border.width: 2
                radius: modelData.type === "tree" ? width / 2 : 0
            }
        }
    }

    // 3. ИГРОК
    Rectangle {
        id: playerItem
        width: 64
        height: 48
        color: "transparent"
        transformOrigin: Item.Center

        x: (root.gameWorld.player?.x ?? 0) - width / 2
        y: (root.gameWorld.player?.y ?? 0) - height / 2
        rotation: root.gameWorld.player?.angle ?? 0

        Image {
            anchors.fill: parent
            source: "images/aboba.png"
            fillMode: Image.PreserveAspectFit
        }
    }
}