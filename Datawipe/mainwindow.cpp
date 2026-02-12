// // #include "MainWindow.h"
// // #include "ui_MainWindow.h"
// // #include <QMessageBox>
// // #include "drive_info.h"
// // #include "ds.h"
// // MainWindow::MainWindow(QWidget *parent)
// //     : QMainWindow(parent)
// //     , ui(new Ui::MainWindow)
// // {
// //     ui->setupUi(this);
// //     refreshDrives();
// // }

// // MainWindow::~MainWindow()
// // {
// //     delete ui;
// // }

// // void MainWindow::refreshDrives()
// // {
// //     ui->drivesComboBox->clear();
// //     m_drives.clear();

// //     for (int i = 0; i < 10; i++) {
// //         DriveInfo d = GetPhysicalDriveInfo(i);
// //         if (!d.model.empty()) {
// //             m_drives.append(d);
// //             QString displayText = QString::fromStdString(d.model + " (" + d.name + ")");
// //             ui->drivesComboBox->addItem(displayText);
// //         }
// //     }

// //     if (m_drives.isEmpty()) {
// //         ui->drivesComboBox->addItem("No drives found");
// //         ui->wipeButton->setEnabled(false);
// //     } else {
// //         ui->wipeButton->setEnabled(true);
// //         updateDriveInfo(0);
// //     }
// // }

// // void MainWindow::updateDriveInfo(int index)
// // {
// //     if (index >= 0 && index < m_drives.size()) {
// //         const DriveInfo &drive = m_drives[index];
// //         QString infoText = QString::fromStdString(
// //             "Drive: " + drive.name + "\n" +
// //             "Model: " + drive.model + "\n" +
// //             "Serial: " + drive.serialNumber + "\n" +
// //             "Firmware: " + drive.firmware + "\n" +
// //             "Bus Type: " + drive.busType + "\n" +
// //             "Physical: " + drive.physicalType + "\n" +
// //             "Capacity: " + std::to_string(drive.size / (1024ULL*1024*1024)) + " GB\n" +
// //             "Wipe Support: yes"
// //             );
// //         ui->driveInfoLabel->setText(infoText);
// //     }
// // }

// // void MainWindow::on_refreshButton_clicked()
// // {
// //     refreshDrives();
// // }

// // void MainWindow::on_wipeButton_clicked()
// // {
// //     int index = ui->drivesComboBox->currentIndex();
// //     if (index < 0 || index >= m_drives.size()) {
// //         return;
// //     }

// //     const DriveInfo &selectedDrive = m_drives[index];
// //     QString driveName = QString::fromStdString(selectedDrive.model + " (" + selectedDrive.name + ")");

// //     QMessageBox::StandardButton reply;
// //     reply = QMessageBox::warning(this, "Warning",
// //                                  QString("WARNING: This will PERMANENTLY erase all data on %1!\n\n"
// //                                          "This action cannot be undone. Are you absolutely sure you want to proceed?")
// //                                      .arg(driveName),
// //                                  QMessageBox::Yes | QMessageBox::No);

// //     if (reply == QMessageBox::Yes) {
// //         bool result = cleanDrive(selectedDrive);
// //         if (result) {
// //             QMessageBox::information(this, "Success", "Drive wiped successfully!");
// //         } else {
// //             QMessageBox::critical(this, "Error", "Wipe process failed!");
// //         }
// //         refreshDrives();
// //     }
// // }
// #include "mainwindow.h"
// #include "ui_mainwindow.h"
// #include <QMessageBox>
// #include <QString>

// MainWindow::MainWindow(QWidget *parent)
//     : QMainWindow(parent)
//     , ui(new Ui::MainWindow)
// {
//     ui->setupUi(this);
//     refreshDrives();
// }

// MainWindow::~MainWindow()
// {
//     delete ui;
// }

// void MainWindow::refreshDrives()
// {
//     ui->drivesComboBox->clear();
//     m_drives.clear();

//     for (int i = 0; i < 10; i++) {
//         DriveInfo d = GetPhysicalDriveInfo(i);
//         if (!d.model.empty()) {
//             m_drives.append(d);
//             QString displayText = QString::fromStdString(d.model + " (" + d.name + ")");
//             ui->drivesComboBox->addItem(displayText);
//         }
//     }

//     if (m_drives.isEmpty()) {
//         ui->drivesComboBox->addItem("No drives found");
//         ui->wipeButton->setEnabled(false);
//     } else {
//         ui->wipeButton->setEnabled(true);
//         updateDriveInfo(0);
//     }
// }

// void MainWindow::updateDriveInfo(int index)
// {
//     if (index >= 0 && index < m_drives.size()) {
//         const DriveInfo &drive = m_drives[index];
//         QString infoText = QString::fromStdString(
//             "Drive: " + drive.name + "\n" +
//             "Model: " + drive.model + "\n" +
//             "Serial: " + drive.serialNumber + "\n" +
//             "Capacity: " + std::to_string(drive.size / (1024ULL*1024*1024)) + " GB"
//             );
//         ui->driveInfoLabel->setText(infoText);
//     }
// }

// void MainWindow::on_refreshButton_clicked()
// {
//     refreshDrives();
// }

// void MainWindow::on_wipeButton_clicked()
// {
//     int index = ui->drivesComboBox->currentIndex();
//     if (index < 0 || index >= m_drives.size()) {
//         return;
//     }

//     const DriveInfo &selectedDrive = m_drives[index];
//     QString driveName = QString::fromStdString(selectedDrive.model + " (" + selectedDrive.name + ")");

//     QMessageBox::StandardButton reply;
//     reply = QMessageBox::warning(this, "Warning",
//                                  QString("WARNING: This will PERMANENTLY erase all data on %1!\n\n"
//                                          "This action cannot be undone. Are you absolutely sure you want to proceed?")
//                                      .arg(driveName),
//                                  QMessageBox::Yes | QMessageBox::No);

//     if (reply == QMessageBox::Yes) {
//         bool result = cleanDrive(selectedDrive);
//         if (result) {
//             QMessageBox::information(this, "Success", "Drive wiped successfully!");
//         } else {
//             QMessageBox::critical(this, "Error", "Wipe process failed!");
//         }
//         refreshDrives();
//     }
// }

// void MainWindow::on_drivesComboBox_currentIndexChanged(int index)
// {
//     updateDriveInfo(index);
// }
