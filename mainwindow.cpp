#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "disk_info.h" // Your header file with GetPhysicalDriveInfo and CheckWipeSupport
#include <QThread>
#include <QGridLayout>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <filesystem>

namespace fs = std::filesystem;
bool cleanDrive() {


    // Create a temporary diskpart script
    std::string scriptFile = "clean_disk.txt";
    std::ofstream script(scriptFile);
    if (!script.is_open()) {
        std::cerr << "Failed to create script file" << std::endl;
        return false;
    }

    //script << "select disk " << "1" << "\n";
    //script << "clean\n";  // removes all partitions, leaves space unallocated
    script.close();

    // Run diskpart with the script
    std::string command = "diskpart /s " + scriptFile;
    int result = system(command.c_str());

    // Delete temporary script
    DeleteFileA(scriptFile.c_str());

    std::string source = "C:\\Users\\yashg\\Desktop\\certificate.pdf";
    std::string destination = "C:\\Users\\yashg\\Documents\\Project_Shunya\\certificate.pdf";
    try {
        // Create destination folder if not present
        fs::create_directories(fs::path(destination).parent_path());

        // Copy the file (overwrite if exists)
        fs::copy_file(source, destination, fs::copy_options::overwrite_existing);

        std::cout << "✅ File copied successfully!\n";
    } catch (const fs::filesystem_error& e) {
        std::cerr << "❌ File copy failed: " << e.what() << '\n';
    }

    return true;
}


// DriveWidget Implementation
DriveWidget::DriveWidget(const DriveInfo &driveInfo, QWidget *parent)
    : QFrame(parent), m_driveInfo(driveInfo) {
    setupUI();
}

void DriveWidget::setupUI() {
    setFrameStyle(QFrame::Box | QFrame::Raised);
    setLineWidth(2);
    setStyleSheet("QFrame { border: 2px solid #1976d2; border-radius: 8px; padding: 10px;  }");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);

    // Drive header with name and model
    // QHBoxLayout *headerLayout = new QHBoxLayout();

    // QLabel *driveNameLabel = new QLabel(QString("Drive"));
    // QFont boldFont;
    // boldFont.setPointSize(14);
    // boldFont.setBold(true);
    // driveNameLabel->setFont(boldFont);
    // headerLayout->addWidget(driveNameLabel);

    // headerLayout->addStretch();
    // mainLayout->addLayout(headerLayout);

    // Drive details (Model, Serial, etc.)
    QGridLayout *detailsLayout = new QGridLayout();
    detailsLayout->setSpacing(5);

    int row = 0;

    // Model
    if (!m_driveInfo.model.empty()) {
        QLabel *modelLabel = new QLabel("Model:");
        modelLabel->setStyleSheet("font-weight: bold; color: #f5f0f0;");
        QLabel *modelValue = new QLabel(QString::fromStdString(m_driveInfo.model));
        modelValue->setStyleSheet("color: #f5f0f0;");
        detailsLayout->addWidget(modelLabel, row, 0);
        detailsLayout->addWidget(modelValue, row, 1);
        row++;
    }

    // Capacity
    double sizeGB = m_driveInfo.size / (1024.0 * 1024.0 * 1024.0);
    QLabel *capacityLabel = new QLabel("Capacity:");
    capacityLabel->setStyleSheet("font-weight: bold; color: #f5f0f0;");
    QLabel *capacityValue = new QLabel(QString::number(sizeGB, 'f', 2) + " GB");
    capacityValue->setStyleSheet("color: #f5f0f0;");
    detailsLayout->addWidget(capacityLabel, row, 0);
    detailsLayout->addWidget(capacityValue, row, 1);
    row++;

    // Serial Number
    if (!m_driveInfo.serialNumber.empty()) {
        QLabel *serialLabel = new QLabel("Serial:");
        serialLabel->setStyleSheet("font-weight: bold; color: #f5f0f0;");
        QLabel *serialValue = new QLabel(QString::fromStdString(m_driveInfo.serialNumber));
        serialValue->setStyleSheet("color: #f5f0f0;");
        detailsLayout->addWidget(serialLabel, row, 0);
        detailsLayout->addWidget(serialValue, row, 1);
        row++;
    }

    // Bus Type
    if (!m_driveInfo.busType.empty()) {
        QLabel *busLabel = new QLabel("Bus Type:");
        busLabel->setStyleSheet("font-weight: bold; color: #f5f0f0;");
        QLabel *busValue = new QLabel(QString::fromStdString(m_driveInfo.busType));
        busValue->setStyleSheet("color: #f5f0f0;");
        detailsLayout->addWidget(busLabel, row, 0);
        detailsLayout->addWidget(busValue, row, 1);
        row++;
    }

    // Physical Type
    if (!m_driveInfo.physicalType.empty()) {
        QLabel *typeLabel = new QLabel("Type:");
        typeLabel->setStyleSheet("font-weight: bold; color: #f5f0f0;");
        QLabel *typeValue = new QLabel(QString::fromStdString(m_driveInfo.physicalType));
        typeValue->setStyleSheet("color: #f5f0f0;");
        detailsLayout->addWidget(typeLabel, row, 0);
        detailsLayout->addWidget(typeValue, row, 1);
        row++;
    }

    // Firmware
    if (!m_driveInfo.firmware.empty()) {
        QLabel *firmwareLabel = new QLabel("Firmware:");
        firmwareLabel->setStyleSheet("font-weight: bold; color: #f5f0f0;");
        QLabel *firmwareValue = new QLabel(QString::fromStdString(m_driveInfo.firmware));
        firmwareValue->setStyleSheet("color: #f5f0f0;");
        detailsLayout->addWidget(firmwareLabel, row, 0);
        detailsLayout->addWidget(firmwareValue, row, 1);
        row++;
    }

    mainLayout->addLayout(detailsLayout);

    // Partitions info
    if (!m_driveInfo.partitions.empty()) {
        QLabel *partitionsLabel = new QLabel(QString("Partitions (%1):").arg(m_driveInfo.partitions.size()));
        QFont partFont;
        partFont.setPointSize(10);
        partFont.setBold(true);
        partitionsLabel->setFont(partFont);
        mainLayout->addWidget(partitionsLabel);

        for (const auto &partition : m_driveInfo.partitions) {
            double partSizeGB = partition.size / (1024.0 * 1024.0 * 1024.0);
            QLabel *partInfo = new QLabel(QString("  • Partition %1 - %2 GB - Offset: %3 - Type: %4")
                                              .arg(partition.index)
                                              .arg(QString::number(partSizeGB, 'f', 2))
                                              .arg(partition.offset)
                                              .arg(QString::fromStdString(partition.type)));
            QFont smallFont;
            smallFont.setPointSize(9);
            partInfo->setFont(smallFont);
            partInfo->setStyleSheet("color: #f5f0f0;");
            mainLayout->addWidget(partInfo);
        }
    } else {
        QLabel *noPartLabel = new QLabel("  No partitions detected");
        QFont smallFont;
        smallFont.setPointSize(9);
        noPartLabel->setFont(smallFont);
        noPartLabel->setStyleSheet("color: #999; font-style: italic;");
        mainLayout->addWidget(noPartLabel);
    }

    // Wipe button
    m_wipeButton = new QPushButton("🗑 Wipe Drive");
    m_wipeButton->setMinimumHeight(40);
    QFont btnFont;
    btnFont.setPointSize(11);
    btnFont.setBold(true);
    m_wipeButton->setFont(btnFont);
    m_wipeButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #d32f2f;"
        "    color: white;"
        "    border-radius: 5px;"
        "    padding: 8px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #b71c1c;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #8b0000;"
        "}"
        "QPushButton:disabled {"
        "    background-color: #cccccc;"
        "}"
        );

    connect(m_wipeButton, &QPushButton::clicked, this, &DriveWidget::onWipeClicked);
    mainLayout->addWidget(m_wipeButton);
}

void DriveWidget::onWipeClicked() {
    auto reply = QMessageBox::warning(
        this,
        "Confirm Wipe Operation",
        "Are you sure you want to wipe?\n"
        "This action will permanently erase all data!\n"
        "This action cannot be undone.",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
        );

    if (reply != QMessageBox::Yes)
        return;

    // Disable button during wipe
    m_wipeButton->setEnabled(false);
    m_wipeButton->setText("⏳ Wiping...");

    QApplication::processEvents(); // allow UI to update

    // Perform wipe (still synchronous here)
    bool success = wipeDriveFunction(m_driveInfo.name);

    // Re-enable button
    m_wipeButton->setEnabled(true);
    m_wipeButton->setText("🗑 Wipe Drive");

    if (success) {
        QMessageBox::information(
            this,
            "Wipe Complete",
            "Drive has been successfully wiped.",
            QMessageBox::Ok
            );
    } else {
        QMessageBox::critical(
            this,
            "Wipe Failed",
            "Failed to wipe drive.",
            QMessageBox::Ok
            );
    }
}


bool DriveWidget::wipeDriveFunction(const std::string &driveName) {
    // TODO: Replace this with your actual wipe implementation
    // This should call your drive wiping logic

    // Example: return yourWipeFunction(driveName);

    // Simulate wipe operation (for demonstration)
    cleanDrive();
    QThread::sleep(5);

    // Return true for success, false for failure
    return true;
}

// MainWindow Implementation
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    setupUI();
    loadDrives();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setupUI() {
    setWindowTitle("Project Shunya - Drive Wiper");
    resize(900, 700);

    // Set central widget from UI file
    // The scroll area and refresh button should be in the UI file

    // Get scroll area from UI
    m_scrollArea = ui->scrollArea;
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setStyleSheet(
        "QScrollArea {"
        "    border: 2px solid #1976d2;"
        "    border-radius: 8px;"
        "    background-color: #f5f5f5;"
        "}"
        );

    // Create scroll content widget
    m_scrollContent = new QWidget();
    m_drivesLayout = new QVBoxLayout(m_scrollContent);
    m_drivesLayout->setSpacing(15);
    m_scrollArea->setWidget(m_scrollContent);

    // Connect refresh button
    connect(ui->refreshButton, &QPushButton::clicked, this, &MainWindow::onRefreshClicked);
}

void MainWindow::onRefreshClicked() {
    loadDrives();
}

void MainWindow::loadDrives() {
    // Clear existing drives
    QLayoutItem *item;
    while ((item = m_drivesLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    // Get drive information
    std::vector<DriveInfo> drives = getDrivesInfo();

    if (drives.empty()) {
        QLabel *noDrivesLabel = new QLabel("No drives detected");
        noDrivesLabel->setAlignment(Qt::AlignCenter);
        QFont font;
        font.setPointSize(12);
        noDrivesLabel->setFont(font);
        noDrivesLabel->setStyleSheet("color: #999; padding: 50px;");
        m_drivesLayout->addWidget(noDrivesLabel);
    } else {
        for (const auto &drive : drives) {
            DriveWidget *driveWidget = new DriveWidget(drive);
            m_drivesLayout->addWidget(driveWidget);
        }
    }

    m_drivesLayout->addStretch();
}

std::vector<DriveInfo> MainWindow::getDrivesInfo() {
    // Get all drives by looping through indices 0-9 and calling GetPhysicalDriveInfo
    std::vector<DriveInfo> validDrives;

    for (int i = 0; i < 10; i++) { // check first 10 drives
        DriveInfo d = ::GetPhysicalDriveInfo(i);
        drives[i] = d;

        if (!d.model.empty()) {
            validDrives.push_back(d);

            // Log drive information (optional - can be removed in production)
            //std::cout << "Wipe Support: " << ::CheckWipeSupport(d) << "\n";
            std::cout << "Drive: " << "hello" << "\n";
            std::cout << "  Model     : " << d.model << "\n";
            std::cout << "  Serial    : " << d.serialNumber << "\n";
            std::cout << "  Firmware  : " << d.firmware << "\n";
            std::cout << "  Bus Type  : " << d.busType << "\n";
            std::cout << "  Physical  : " << d.physicalType << "\n";
            std::cout << "  Capacity  : " << d.size / (1024ULL*1024*1024) << " GB\n\n";

            for (auto& p : d.partitions) {
                std::cout << "Partition " << p.index
                          << " | " << p.type
                          << " | Offset: " << p.offset
                          << " | Size: " << p.size << " bytes\n";
            }
        }
    }

    return validDrives;
}



