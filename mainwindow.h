#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QScrollArea>
#include <QMessageBox>
#include <vector>
#include <string>
#include "disk_info.h" // Include your header with DriveInfo and PartitionInfo structs

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Custom widget for each drive
class DriveWidget : public QFrame {
    Q_OBJECT

public:
    explicit DriveWidget(const DriveInfo &driveInfo, QWidget *parent = nullptr);
    ~DriveWidget() = default;

private slots:
    void onWipeClicked();

private:
    void setupUI();
    bool wipeDriveFunction(const std::string &driveName);

    DriveInfo m_driveInfo;
    QPushButton *m_wipeButton;
};

// Main window class
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onRefreshClicked();

private:
    void setupUI();
    void loadDrives();
    std::vector<DriveInfo> getDrivesInfo(); // Get drives using loop with GetPhysicalDriveInfo
    // GetPhysicalDriveInfo and CheckWipeSupport are in your header file

    Ui::MainWindow *ui;
    QVBoxLayout *m_drivesLayout;
    QScrollArea *m_scrollArea;
    QWidget *m_scrollContent;
    DriveInfo drives[10]; // Array to store drive info
};

#endif // MAINWINDOW_H
