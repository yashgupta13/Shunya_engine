// #include <iostream>
// #include <windows.h>
// #include <winioctl.h>
// #include <initguid.h>
// #include <ntddstor.h>   // storage structures & IOCTLs
// #include <string>
// #include <iostream>
// struct DriveInfo {
//     std::string name;          // e.g. "\\\\.\\PhysicalDrive0"
//     std::string model;         // Model name
//     std::string serialNumber;  // Serial number
//     std::string firmware;      // Firmware revision
//     std::string busType;       // SATA, NVMe, USB, etc.
//     std::string physicalType;  // HDD, SSD
//     unsigned long long size;   // Capacity in bytes
// };


// std::string GetBusTypeString(STORAGE_BUS_TYPE busType) {
//     switch (busType) {
//     case BusTypeScsi: return "SCSI";
//     case BusTypeAta: return "SATA";
//     case BusTypeNvme: return "NVMe";
//     case BusTypeUsb: return "USB";
//     case BusTypeSas: return "SAS";
//     default: return "Unknown";
//     }
// }

// DriveInfo GetPhysicalDriveInfo(int driveIndex) {
//     DriveInfo info{};
//     info.name = "\\\\.\\PhysicalDrive" + std::to_string(driveIndex);

//     HANDLE hDevice = CreateFileA(info.name.c_str(),
//                                  GENERIC_READ | GENERIC_WRITE,
//                                  FILE_SHARE_READ | FILE_SHARE_WRITE,
//                                  NULL, OPEN_EXISTING, 0, NULL);
//     if (hDevice == INVALID_HANDLE_VALUE) {
//         return info;
//     }

//     BYTE buffer[1024];
//     DWORD bytesReturned;

//     // ---------------------
//     // Query Device Property
//     // ---------------------
//     STORAGE_PROPERTY_QUERY query{};
//     query.PropertyId = StorageDeviceProperty;
//     query.QueryType = PropertyStandardQuery;

//     if (DeviceIoControl(hDevice, IOCTL_STORAGE_QUERY_PROPERTY,
//                         &query, sizeof(query),
//                         &buffer, sizeof(buffer),
//                         &bytesReturned, NULL)) {

//         STORAGE_DEVICE_DESCRIPTOR* desc = (STORAGE_DEVICE_DESCRIPTOR*)buffer;

//         if (desc->ProductIdOffset)
//             info.model = (char*)(buffer + desc->ProductIdOffset);
//         if (desc->SerialNumberOffset)
//             info.serialNumber = (char*)(buffer + desc->SerialNumberOffset);
//         if (desc->ProductRevisionOffset)
//             info.firmware = (char*)(buffer + desc->ProductRevisionOffset);

//         info.busType = GetBusTypeString(desc->BusType);
//     }

//     // ---------------------
//     // Check Seek Penalty (HDD vs SSD)
//     // ---------------------
//     STORAGE_PROPERTY_QUERY querySeek{};
//     querySeek.PropertyId = StorageDeviceSeekPenaltyProperty;
//     querySeek.QueryType = PropertyStandardQuery;

//     DEVICE_SEEK_PENALTY_DESCRIPTOR seekPenalty{};
//     if (DeviceIoControl(hDevice, IOCTL_STORAGE_QUERY_PROPERTY,
//                         &querySeek, sizeof(querySeek),
//                         &seekPenalty, sizeof(seekPenalty),
//                         &bytesReturned, NULL)) {
//         info.physicalType = seekPenalty.IncursSeekPenalty ? "HDD" : "SSD";
//     }

//     // ---------------------
//     // Get drive capacity
//     // ---------------------
//     GET_LENGTH_INFORMATION lengthInfo{};
//     if (DeviceIoControl(hDevice, IOCTL_DISK_GET_LENGTH_INFO,
//                         NULL, 0,
//                         &lengthInfo, sizeof(lengthInfo),
//                         &bytesReturned, NULL)) {
//         info.size = lengthInfo.Length.QuadPart;
//     }

//     CloseHandle(hDevice);
//     return info;
// }

// int main() {
//     for (int i = 0; i < 10; i++) { // check first 10 drives
//         DriveInfo d = GetPhysicalDriveInfo(i);
//         if (!d.model.empty()) {
//             std::cout << "Drive: " << d.name << "\n";
//             std::cout << "  Model     : " << d.model << "\n";
//             std::cout << "  Serial    : " << d.serialNumber << "\n";
//             std::cout << "  Firmware  : " << d.firmware << "\n";
//             std::cout << "  Bus Type  : " << d.busType << "\n";
//             std::cout << "  Physical  : " << d.physicalType << "\n";
//             std::cout << "  Capacity  : " << d.size / (1024ULL*1024*1024) << " GB\n\n";
//         }
//     }
//     return 0;
// }
