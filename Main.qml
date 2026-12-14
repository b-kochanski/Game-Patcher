import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

ApplicationWindow
{
    id: window
    required property var patchController

    width: 300
    height: 300
    minimumWidth: 300
    minimumHeight: 300
    visible: true
    title: qsTr("Game Patcher")

    ColumnLayout
    {
        id: mainLayout
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        readonly property real sectionHeight: height - spacing

        // Upper-Layout (Buttons + Status)
        ColumnLayout
        {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: mainLayout.sectionHeight * 0.6

            // Verify Button
            Button
            {
                text: qsTr("Verify Patch")
                onClicked: window.patchController.ClickVerify()
            }

            // Download Button
            Button
            {
                text: qsTr("Download")
                onClicked: window.patchController.ClickUpdate()
            }

            // Test Button to Remove Files
            Button
            {
                text: qsTr("Remove Files")
                onClicked: window.patchController.ClickTestRemove()
            }

            // Status Text
            Label
            {
                text: window.patchController.status
            }
        }

        // Lower Layout - Progress Bars
        ColumnLayout
        {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: mainLayout.sectionHeight * 0.4

            // Current Progress Bar
            ProgressBar
            {
                Layout.fillWidth: true
                value: window.patchController.fileProgress

                Label
                {
                    id: progress_file_label
                    text: qsTr("Current file")
                    anchors.left: parent.left
                    anchors.bottom: parent.top
                    anchors.bottomMargin: 4
                }
            }

            // Total Progress Bar
            ProgressBar
            {
                Layout.fillWidth: true
                value: window.patchController.totalProgress

                Label
                {
                    id: progress_total_label
                    text: qsTr("Total progress")
                    anchors.left: parent.left
                    anchors.bottom: parent.top
                    anchors.bottomMargin: 4
                }
            }
        }
    }
}
