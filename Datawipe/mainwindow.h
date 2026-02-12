// // #ifndef MAINWINDOW_H
// // #define MAINWINDOW_H

// // #include <QMainWindow>
// // #include <QList>
// // #include "partitiondeletion.h"

// // QT_BEGIN_NAMESPACE
// // namespace Ui {
// // class MainWindow;
// // }
// // QT_END_NAMESPACE

// // class MainWindow : public QMainWindow
// // {
// //     Q_OBJECT

// // public:
// //     explicit MainWindow(QWidget *parent = nullptr);
// //     ~MainWindow();

// // private slots:
// //     void on_refreshButton_clicked();
// //     void on_wipeButton_clicked();

// // private:
// //     Ui::MainWindow *ui;
// //     QList<DriveInfo> m_drives;

// //     void refreshDrives();
// //     void updateDriveInfo(int index);
// // };

// // #endif // MAINWINDOW_H

// #ifndef MAINWINDOW_H
// #define MAINWINDOW_H

// #include <QMainWindow>
// #include <QList>
// #include "partitiondeletion.h"

// QT_BEGIN_NAMESPACE
// namespace Ui {
// class MainWindow;
// }
// QT_END_NAMESPACE

// class MainWindow : public QMainWindow
// {
//     Q_OBJECT

// public:
//     explicit MainWindow(QWidget *parent = nullptr);
//     ~MainWindow();

// private slots:
//     void on_refreshButton_clicked();
//     void on_wipeButton_clicked();
//     void on_drivesComboBox_currentIndexChanged(int index);

// private:
//     Ui::MainWindow *ui;
//     QList<DriveInfo> m_drives;

//     void refreshDrives();
//     void updateDriveInfo(int index);
// };

// #endif // MAINWINDOW_H
