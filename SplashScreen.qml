import QtQuick
import QtQuick.Controls
import QtMultimedia

Item {
    id: splashRoot
    // Укажите ваши стандартные размеры
    implicitWidth: 1280
    implicitHeight: 720

    // Черный фон заставки
    Rectangle {
        anchors.fill: parent
        color: "black"
    }

    // Ваш логотип (это может быть Image или Text)
    Image {
        id: image
        width: 576
        height: 289
        opacity: 0
        source: "images/logo_fa.png"
        anchors.centerIn: parent
        fillMode: Image.PreserveAspectFit

        SequentialAnimation on opacity {
            id: splashAnim
            running: true

            // ТО ЧТО НАДО: Запускаем музыку в самом начале анимации
            onStarted: {
                mediaPlayer.play()
            }

            // 1. Плавное появление (Fade In)
            PropertyAnimation {
                to: 1.0
                duration: 3000 // 3 секунды (исправлено согласно комментарию)
                easing.type: Easing.InOutQuad
            }

            // 2. Пауза (Логотип висит на экране)
            PauseAnimation {
                duration: 2000 // 2 секунды
            }

            // 3. Плавное затухание (Fade Out)
            PropertyAnimation {
                to: 0.0
                duration: 3000 // 3 секунды
                easing.type: Easing.InOutQuad
            }

            // 4. Действие после завершения всей анимации
            onFinished: {
                stackView.replace("MenuView.qml")
            }
        }

        AudioOutput {
            id: audioOutput
            volume: 1.0 // Можно задать громкость от 0.0 до 1.0
        }

        MediaPlayer {
            id: mediaPlayer
            source: "audio/effects/splash.wav"
            audioOutput: audioOutput // ТО ЧТО НАДО: привязываем аудиовыход к плееру
        }
    }

    // Если хотите позволить нетерпеливым игрокам пропустить заставку по клику:
    MouseArea {
        anchors.fill: parent
        onClicked: {
            splashAnim.stop() // Останавливаем анимацию
            stackView.replace("MenuView.qml") // Сразу кидаем в меню
        }
    }

}
