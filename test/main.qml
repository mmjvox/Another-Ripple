import QtQuick
import QtQuick.Controls
import AnotherRipple 1.0

Window {
    width: 840
    height: 480
    visible: true
    title: "My Ripple"

    component Card: Rectangle {
        width: 200
        height: 80
        border.color: "#30000000"
        clip: true
    }

    Button {
        x: 270; y: 60
        width: 96; height: 60
        text: "Button"
        background: Rectangle { color: "#ebebeb" }
        SimpleRipple {
            anchors.fill: parent
            color: "#7988eb"
        }
    }

    Rectangle {
        x: 374; y: 60
        width: 96; height: 60
        color: "#ebebeb"
        SimpleRipple {
            anchors.fill: parent
            color: "#7988eb"
        }
    }

    Card {
        x: 51; y: 59; radius: 5
        SimpleRipple {
            anchors.fill: parent
            color: "#50ffa070"
            acceptEvent: true
            clipRadius: parent.radius
        }
    }

    Card {
        x: 51; y: 159; radius: 40
        SimpleRipple {
            anchors.fill: parent
            color: "#50ffa070"
            acceptEvent: true
            xClipRadius: parent.radius - 10
            yClipRadius: parent.radius
        }
    }

    Card {
        x: 51; y: 265; radius: 5
        ShapedRipple {
            anchors.fill: parent
            color: "#50ffa070"
            acceptEvent: true
            clipRadius: parent.radius
        }
    }

    Card {
        x: 51; y: 365; radius: 5
        Text { text: "icon"; anchors.centerIn: parent }
        IconRipple {
            anchors.fill: parent
            color: "#d4ff47"
            clipRadius: parent.radius
            imageSource: "qrc:/star.png"
            bounce: IconRipple.ClockWise
        }
    }

    Card {
        x: 270; y: 159; radius: 5
        Text { text: "image"; anchors.centerIn: parent }
        ImageRipple {
            anchors.fill: parent
            color: "#50d4ff47"
            clipRadius: parent.radius
            imageSource: "qrc:/photo.png"
        }
    }

    Card {
        x: 270; y: 259; radius: 5
        Text { text: "clockwise"; anchors.centerIn: parent }
        IconRipple {
            anchors.fill: parent
            color: "#50ffa070"
            clipRadius: parent.radius
            acceptEvent: true
            imageSource: "qrc:/star.png"
            bounce: IconRipple.ClockWise
        }
    }

    Card {
        x: 270; y: 359; radius: 5
        Text { text: "counter clockwise"; anchors.centerIn: parent }
        IconRipple {
            anchors.fill: parent
            color: "#50ffa070"
            clipRadius: parent.radius
            acceptEvent: true
            imageSource: "qrc:/star.png"
            bounce: IconRipple.Counter_ClockWise
        }
    }
}
