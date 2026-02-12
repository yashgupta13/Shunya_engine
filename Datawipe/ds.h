#ifndef DS_H
#define DS_H
#include <iostream>
#include <vector>
struct PartitionInfo {
    int index;
    unsigned long long offset;
    unsigned long long size;
    std::string type;
};

struct DriveInfo {
    std::string name;          // e.g. "\\\\.\\PhysicalDrive0"
    std::string model;         // Model name
    std::string serialNumber;  // Serial number
    std::string firmware;      // Firmware revision
    std::string busType;       // SATA, NVMe, USB HDD/SSD, etc.
    std::string physicalType;  // HDD, SSD
    std::vector<PartitionInfo> partitions;
    unsigned long long size;   // Capacity in bytes
};

#endif // DS_H
