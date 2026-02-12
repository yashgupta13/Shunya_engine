// #include "mainwindow.h"
#include <iostream>
#include "windows.h"
#include <QApplication>
#include "partitiondeletion.h"
int main(int argc, char *argv[])
{
    // QApplication a(argc, argv);
    // MainWindow w;
    // w.show();
    // return a.exec();
    DriveInfo drives[10];
    std::cout<<"hellop\n";
    for (int i = 0; i < 10; i++) { // check first 10 drives
        DriveInfo d = GetPhysicalDriveInfo(i);
        drives[i]=d;

            if (!d.model.empty()) {
            std::cout<<CheckWipeSupport(d) <<"\n";
            std::cout << "Drive: " << d.name << "\n";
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

    // bool result = cleanDrive(drives[1]);
    // std::cout << "Delete result: " << result<< "\n";
    return 0;
}




