import QtQuick
import QtQuick.Controls
import Disabled_wheel

Item {
    id: gameRoot
    implicitWidth: 1280
    implicitHeight: 720

    // ВАЖНО: Корневой элемент принимает фокус для клавиатуры
    focus: true
    Component.onCompleted: {
        forceActiveFocus()
    }

    // --- ТАКТИЛЬНОЕ (ДИСКРЕТНОЕ) УПРАВЛЕНИЕ КОЛЯСКОЙ ---
    Keys.onPressed: (event) => {
        if (event.isAutoRepeat) return;

        let leftVal = 0.0;
        let rightVal = 0.0;

        if (event.key === Qt.Key_W || event.text.toUpperCase() === "W") {
            leftVal += 1.0;
        } else if (event.key === Qt.Key_S || event.text.toUpperCase() === "S") {
            leftVal -= 1.0;
        }

        if (event.key === Qt.Key_Up) {
            rightVal += 1.0;
        } else if (event.key === Qt.Key_Down) {
            rightVal -= 1.0;
        }

        if (leftVal !== 0.0 || rightVal !== 0.0) {
            gameWorld.applyWheelImpulse(leftVal, rightVal);
            event.accepted = true;
        }
    }

    GameWorld {
        id: gameWorld
    }

    // Размеры видимого экрана (окна)
    readonly property real screenWidth: 1280
    readonly property real screenHeight: 720

    // Общий счётчик кадров для плавной синхронной анимации всех зомби
    property int animTick: 0

    readonly property var idleFrames: [
        "images/sprites/zombie_animated/idle 1.png",
        "images/sprites/zombie_animated/idle 2.png",
        "images/sprites/zombie_animated/idle 3.png",
        "images/sprites/zombie_animated/idle 4.png",
        "images/sprites/zombie_animated/idle 5.png",
        "images/sprites/zombie_animated/idle 6.png",
        "images/sprites/zombie_animated/idle 7.png",
        "images/sprites/zombie_animated/idle 8.png",
        "images/sprites/zombie_animated/idle 9.png",
        "images/sprites/zombie_animated/idle 10.png",
        "images/sprites/zombie_animated/idle 11.png",
        "images/sprites/zombie_animated/idle 12.png",
        "images/sprites/zombie_animated/idle 13.png",
        "images/sprites/zombie_animated/idle 14.png",
        "images/sprites/zombie_animated/idle 15.png",
        "images/sprites/zombie_animated/idle 16.png"
    ]

    readonly property var walkFrames: [
        "images/sprites/zombie_animated/walk 1.png",
        "images/sprites/zombie_animated/walk 2.png",
        "images/sprites/zombie_animated/walk 3.png",
        "images/sprites/zombie_animated/walk 4.png",
        "images/sprites/zombie_animated/walk 5.png",
        "images/sprites/zombie_animated/walk 6.png",
        "images/sprites/zombie_animated/walk 7.png",
        "images/sprites/zombie_animated/walk 8.png",
        "images/sprites/zombie_animated/walk 9.png",
        "images/sprites/zombie_animated/walk 10.png",
        "images/sprites/zombie_animated/walk 11.png",
        "images/sprites/zombie_animated/walk 12.png",
        "images/sprites/zombie_animated/walk 13.png",
        "images/sprites/zombie_animated/walk 14.png",
        "images/sprites/zombie_animated/walk 15.png",
        "images/sprites/zombie_animated/walk 16.png"
    ]

    readonly property var crawlingFrames: [
        "images/sprites/zombie_animated/crawl 1.png",
        "images/sprites/zombie_animated/crawl 2.png",
        "images/sprites/zombie_animated/crawl 3.png",
        "images/sprites/zombie_animated/crawl 4.png",
        "images/sprites/zombie_animated/crawl 5.png",
        "images/sprites/zombie_animated/crawl 6.png",
        "images/sprites/zombie_animated/crawl 7.png",
        "images/sprites/zombie_animated/crawl 8.png",
        "images/sprites/zombie_animated/crawl 9.png",
        "images/sprites/zombie_animated/crawl 10.png",
        "images/sprites/zombie_animated/crawl 11.png",
        "images/sprites/zombie_animated/crawl 12.png",
        "images/sprites/zombie_animated/crawl 13.png",
        "images/sprites/zombie_animated/crawl 14.png",
        "images/sprites/zombie_animated/crawl 15.png",
        "images/sprites/zombie_animated/crawl 16.png"
    ]

    readonly property var attackFrames: [
        "images/sprites/zombie_animated/attack 1.png",
        "images/sprites/zombie_animated/attack 2.png",
        "images/sprites/zombie_animated/attack 3.png",
        "images/sprites/zombie_animated/attack 4.png",
        "images/sprites/zombie_animated/attack 5.png",
        "images/sprites/zombie_animated/attack 6.png",
        "images/sprites/zombie_animated/attack 7.png",
        "images/sprites/zombie_animated/attack 8.png",
        "images/sprites/zombie_animated/attack 9.png",
        "images/sprites/zombie_animated/attack 10.png",
        "images/sprites/zombie_animated/attack 11.png",
        "images/sprites/zombie_animated/attack 12.png",
        "images/sprites/zombie_animated/attack 13.png",
        "images/sprites/zombie_animated/attack 14.png",
        "images/sprites/zombie_animated/attack 15.png",
        "images/sprites/zombie_animated/attack 16.png"
    ]

    readonly property var deathFrames: [
        "images/sprites/zombie_animated/death 1.png",
        "images/sprites/zombie_animated/death 2.png",
        "images/sprites/zombie_animated/death 3.png",
        "images/sprites/zombie_animated/death 4.png",
        "images/sprites/zombie_animated/death 5.png",
        "images/sprites/zombie_animated/death 6.png",
        "images/sprites/zombie_animated/death 7.png",
        "images/sprites/zombie_animated/death 8.png",
        "images/sprites/zombie_animated/death 9.png",
        "images/sprites/zombie_animated/death 10.png",
        "images/sprites/zombie_animated/death 11.png",
        "images/sprites/zombie_animated/death 12.png",
        "images/sprites/zombie_animated/death 13.png",
        "images/sprites/zombie_animated/death 14.png",
        "images/sprites/zombie_animated/death 15.png",
        "images/sprites/zombie_animated/death 16.png"
    ]

    Timer {
        id: globalAnimTimer
        interval: 120
        repeat: true
        running: gameRoot.visible
        onTriggered: {
            gameRoot.animTick = (gameRoot.animTick + 1) % 1000000;
        }
    }

    // КОНТЕЙНЕР МИРА (3000x3000 пикселей)
    Item {
        id: worldContainer
        width: 3000
        height: 3000

        Component.onCompleted: {
            const zCount = (gameWorld.zombies && gameWorld.zombies.length !== undefined)
                ? gameWorld.zombies.length
                : (gameWorld.zombies && gameWorld.zombies.count !== undefined ? gameWorld.zombies.count : -1);
            console.log("Player pos:", gameWorld.playerX, gameWorld.playerY, "Zombies count:", zCount);
        }

        // МЕХАНИКА КАМЕРЫ: Сдвигаем весь мир за игроком
        transform: Translate {
            x: (gameRoot.screenWidth / 2) - player.x
            y: (gameRoot.screenHeight / 2) - player.y

            Behavior on x { NumberAnimation { duration: 100; easing.type: Easing.OutQuad } }
            Behavior on y { NumberAnimation { duration: 100; easing.type: Easing.OutQuad } }
        }

        // --- ФОН ЗЕМЛИ ---
        Rectangle {
            anchors.fill: parent
            color: "#2b2b2b"
        }

        // --- ВИЗУАЛИЗАЦИЯ ГРАНИЦ УРОВНЯ ---
        Rectangle { x: 0; y: 0; width: 3000; height: 20; color: "darkgray" }     // Верх
        Rectangle { x: 0; y: 2980; width: 3000; height: 20; color: "darkgray" } // Низ
        Rectangle { x: 0; y: 0; width: 20; height: 3000; color: "darkgray" }     // Лево
        Rectangle { x: 2980; y: 0; width: 20; height: 3000; color: "darkgray" } // Право

        // --- ЗОМБИ ---
        Repeater {
            model: gameWorld.zombies

            delegate: Item {
                id: zombieDelegate
                width: 144 * 4
                height: 131 * 4
                x: modelData.x - width / 2
                y: modelData.y - height / 2
                rotation: modelData.angle
                transformOrigin: Item.Center

                readonly property int zState: modelData.state !== undefined ? modelData.state : 1
                property int deathTickStart: -1

                onZStateChanged: {
                    if (zState === 4) {
                        deathTickStart = gameRoot.animTick;
                    } else {
                        deathTickStart = -1;
                    }
                }

                readonly property var activeFrames: {
                    switch (zState) {
                        case 0: return gameRoot.idleFrames;
                        case 1: return gameRoot.walkFrames;
                        case 2: return gameRoot.crawlingFrames;
                        case 3: return gameRoot.attackFrames;
                        case 4: return gameRoot.deathFrames;
                        default: return gameRoot.walkFrames;
                    }
                }

                readonly property int count: activeFrames.length

                readonly property int frameIndex: {
                    if (count <= 0) return 0;
                    if (zState === 4) {
                        const startTick = deathTickStart >= 0 ? deathTickStart : 0;
                        const elapsed = Math.max(0, gameRoot.animTick - startTick);
                        return Math.min(count - 1, elapsed);
                    }
                    return gameRoot.animTick % count;
                }

                Image {
                    id: zombieImage
                    anchors.fill: parent
                    source: zombieDelegate.count > 0
                        ? zombieDelegate.activeFrames[zombieDelegate.frameIndex]
                        : ""
                    cache: true
                    asynchronous: false
                    smooth: true
                    antialiasing: true
                    fillMode: Image.PreserveAspectFit
                }
            }
        }

        // --- ИГРОК ---
        Image {
            id: player
            width: 144
            height: 131
            source: "images/sprites/wheelchair.png"
            smooth: true
            antialiasing: true
            fillMode: Image.PreserveAspectFit

            x: gameWorld.playerX - width / 2
            y: gameWorld.playerY - height / 2
            rotation: gameWorld.playerAngle
            transformOrigin: Item.Center
        }

        // --- ПРЕПЯТСТВИЯ НА КАРТЕ ---
        Rectangle {
            x: 800; y: 500; width: 150; height: 150; color: "gray"; border.color: "black"
            Component.onCompleted: gameWorld.createBoxCollider(x, y, width, height, true)
        }

        Rectangle {
            x: 1200; y: 900; width: 200; height: 100; color: "gray"; border.color: "black"
            Component.onCompleted: gameWorld.createBoxCollider(x, y, width, height, true)
        }
    }

    // Игровой UI
    ProgressBar {
        id: progressBar
        x: 640
        y: 360
        width: 264
        height: 42
        value: 0.5
        wheelEnabled: false
        indeterminate: false
        z: 20
    }

    Button {
        text: "Выйти в меню"
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 20
        onClicked: stackView.pop()
    }
}