// // #ifndef PARTITIONDELETION_H
// // #define PARTITIONDELETION_H
// // #pragma once

// // // PartitionDeletion.h
// // // Deletes (and optionally wipes) a partition on Windows by removing its partition-table entry.
// // // ⚠ WARNING: Destructive operations. Use on test drives only and run as Administrator.

// // #include <windows.h>
// // #include <winioctl.h>
// // #include <ntdddisk.h>
// // #include <string>
// // #include <vector>
// // #include <iostream>
// // #include <memory>
// // #include <cstring>
// // #include <cstddef>
// // #include <stdexcept>
// // #include <algorithm> // for std::min

// // // NOTE: "ds.h" should declare/define your DriveInfo and PartitionInfo structs,
// // // or include this header that defines them prior to including PartitionDeletion.h.
// // // If you keep DriveInfo / PartitionInfo here, you can remove the ds.h include.
// // #include "ds.h"

// // // --------------------- Internal Helpers ---------------------

// // // Open physical drive handle
// // inline HANDLE OpenPhysicalDrive(const std::string& diskPath, bool writeAccess = true) {
// //     DWORD access = writeAccess ? (GENERIC_READ | GENERIC_WRITE) : GENERIC_READ;
// //     return CreateFileA(diskPath.c_str(),
// //                        access,
// //                        FILE_SHARE_READ | FILE_SHARE_WRITE,
// //                        NULL,
// //                        OPEN_EXISTING,
// //                        0,
// //                        NULL);
// // }

// // // Overwrite a partition with zeros
// // inline void OverwriteRangeWithZeros(HANDLE hDisk,
// //                                     unsigned long long offset,
// //                                     unsigned long long length) {
// //     if (hDisk == INVALID_HANDLE_VALUE)
// //         throw std::runtime_error("Invalid disk handle");

// //     const size_t BUF_SIZE = 1024 * 1024; // 1 MiB buffer
// //     std::unique_ptr<BYTE[]> buf(new BYTE[BUF_SIZE]);
// //     memset(buf.get(), 0, BUF_SIZE);

// //     LARGE_INTEGER li;
// //     li.QuadPart = offset;
// //     if (!SetFilePointerEx(hDisk, li, NULL, FILE_BEGIN))
// //         throw std::runtime_error("SetFilePointerEx failed before overwrite");

// //     unsigned long long remaining = length;
// //     DWORD written = 0;
// //     while (remaining > 0) {
// //         DWORD toWrite = (DWORD)std::min<unsigned long long>(remaining, BUF_SIZE);
// //         if (!WriteFile(hDisk, buf.get(), toWrite, &written, NULL))
// //             throw std::runtime_error("WriteFile failed during overwrite");
// //         if (written == 0) break;
// //         remaining -= written;
// //     }

// //     // best-effort flush
// //     FlushFileBuffers(hDisk);
// // }

// // // --------------------- Public API ---------------------

// // // Delete a partition by PartitionNumber
// // // drive: DriveInfo with drive.name set to something like "\\\\.\\PhysicalDrive0"
// // // partitionNumber: the PartitionNumber from PARTITION_INFORMATION_EX (1-based typical)
// // // wipeData: if true, overwrite the partition region with zeros before deleting

// // inline bool DeletePartition(const DriveInfo drive,
// //                             int partitionNumber,
// //                             bool wipeData = true) {

// //     std::cout<<"test location"<<drive.name;

// //     HANDLE hDisk = OpenPhysicalDrive(drive.name, true);
// //     if (hDisk == INVALID_HANDLE_VALUE) {
// //         std::cerr << "Failed to open disk " << drive.name
// //                   << ", error: " << GetLastError() << "\n";
// //         return false;
// //     }

// //     // Get drive layout
// //     const DWORD INITIAL_BUF = 64 * 1024;
// //     std::vector<BYTE> getBuf(INITIAL_BUF);
// //     DWORD bytesReturned = 0;
// //     if (!DeviceIoControl(hDisk,
// //                          IOCTL_DISK_GET_DRIVE_LAYOUT_EX,
// //                          NULL, 0,
// //                          getBuf.data(), (DWORD)getBuf.size(),
// //                          &bytesReturned, NULL)) {
// //         std::cerr << "IOCTL_DISK_GET_DRIVE_LAYOUT_EX failed: "
// //                   << GetLastError() << "\n";
// //         CloseHandle(hDisk);
// //         return false;
// //     }

// //     DRIVE_LAYOUT_INFORMATION_EX* layout =
// //         reinterpret_cast<DRIVE_LAYOUT_INFORMATION_EX*>(getBuf.data());
// //     DWORD partCount = layout->PartitionCount;
// //     if (partCount == 0) {
// //         std::cerr << "No partitions on disk.\n";
// //         CloseHandle(hDisk);
// //         return false;
// //     }

// //     // Find the partition
// //     int foundIdx = -1;
// //     for (DWORD i = 0; i < partCount; ++i) {
// //         if ((int)layout->PartitionEntry[i].PartitionNumber == partitionNumber) {
// //             foundIdx = (int)i;
// //             break;
// //         }
// //     }
// //     if (foundIdx < 0) {
// //         std::cerr << "Partition number " << partitionNumber
// //                   << " not found.\n";
// //         CloseHandle(hDisk);
// //         return false;
// //     }

// //     PARTITION_INFORMATION_EX targetPart = layout->PartitionEntry[foundIdx];

// //     // Wipe partition data
// //     if (wipeData && targetPart.PartitionLength.QuadPart > 0) {
// //         try {
// //             std::cout << "Wiping partition at offset "
// //                       << targetPart.StartingOffset.QuadPart
// //                       << " size " << targetPart.PartitionLength.QuadPart
// //                       << " ...\n";
// //             OverwriteRangeWithZeros(hDisk,
// //                                     (unsigned long long)targetPart.StartingOffset.QuadPart,
// //                                     (unsigned long long)targetPart.PartitionLength.QuadPart);
// //             std::cout << "Wipe finished.\n";
// //         } catch (const std::exception& ex) {
// //             std::cerr << "Wipe failed: " << ex.what() << "\n";
// //             CloseHandle(hDisk);
// //             return false;
// //         }
// //     }

// //     // Build new layout without the target partition
// //     if (partCount == 0) {
// //         std::cerr << "Unexpected: partition count is zero.\n";
// //         CloseHandle(hDisk);
// //         return false;
// //     }

// //     DWORD newCount = (partCount > 0) ? (partCount - 1) : 0;
// //     size_t baseSize = offsetof(DRIVE_LAYOUT_INFORMATION_EX, PartitionEntry);
// //     size_t newSize = baseSize + (size_t)newCount * sizeof(PARTITION_INFORMATION_EX);
// //     std::vector<BYTE> newBuf(newSize);
// //     memset(newBuf.data(), 0, newBuf.size());

// //     // copy header portion
// //     memcpy(newBuf.data(), getBuf.data(), baseSize);

// //     DRIVE_LAYOUT_INFORMATION_EX* newLayout =
// //         reinterpret_cast<DRIVE_LAYOUT_INFORMATION_EX*>(newBuf.data());
// //     newLayout->PartitionCount = newCount;
// //     newLayout->PartitionStyle = layout->PartitionStyle;

// //     if (layout->PartitionStyle == PARTITION_STYLE_MBR) {
// //         newLayout->Mbr = layout->Mbr;
// //     } else if (layout->PartitionStyle == PARTITION_STYLE_GPT) {
// //         newLayout->Gpt = layout->Gpt;
// //     }

// //     PARTITION_INFORMATION_EX* destEntries =
// //         reinterpret_cast<PARTITION_INFORMATION_EX*>(newBuf.data() + baseSize);
// //     DWORD destIdx = 0;
// //     for (DWORD i = 0; i < partCount; ++i) {
// //         if ((int)i == foundIdx) continue;
// //         destEntries[destIdx++] = layout->PartitionEntry[i];
// //     }

// //     // Commit new layout
// //     DWORD outBytes = 0;
// //     if (!DeviceIoControl(hDisk,
// //                          IOCTL_DISK_SET_DRIVE_LAYOUT_EX,
// //                          newBuf.data(), (DWORD)newBuf.size(),
// //                          NULL, 0,
// //                          &outBytes, NULL)) {
// //         std::cerr << "IOCTL_DISK_SET_DRIVE_LAYOUT_EX failed: "
// //                   << GetLastError() << "\n";
// //         CloseHandle(hDisk);
// //         return false;
// //     }

// //     // Refresh properties so UI updates
// //     DWORD dummy = 0;
// //     DeviceIoControl(hDisk, IOCTL_DISK_UPDATE_PROPERTIES,
// //                     NULL, 0, NULL, 0, &dummy, NULL);

// //     CloseHandle(hDisk);
// //     std::cout << "Partition " << partitionNumber
// //               << " deleted successfully from " << drive.name << ".\n";
// //     return true;
// // }

// // #endif // PARTITIONDELETION_H
// // drive_cleaner.h
// #pragma once

#include "ds.h"       // your DriveInfo and PartitionInfo structs
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <windows.h>


// Cleans the drive completely and leaves all space unallocated
inline bool cleanDrive(const DriveInfo drive) {
    if (drive.name.find("PhysicalDrive") == std::string::npos) {
        std::cerr << "Invalid drive name: " << drive.name << std::endl;
        return false;
    }

    // Extract disk number from "\\\\.\\PhysicalDriveX"
    std::string diskStr = drive.name;
    size_t pos = diskStr.find("PhysicalDrive");
    if (pos == std::string::npos) return false;
    int diskNumber = std::stoi(diskStr.substr(pos + 13));

    // Create a temporary diskpart script
    std::string scriptFile = "clean_disk.txt";
    std::ofstream script(scriptFile);
    if (!script.is_open()) {
        std::cerr << "Failed to create script file" << std::endl;
        return false;
    }

    script << "select disk " << diskNumber << "\n";
    script << "clean\n";  // removes all partitions, leaves space unallocated
    script.close();

    // Run diskpart with the script
    std::string command = "diskpart /s " + scriptFile;
    int result = system(command.c_str());

    // Delete temporary script
    DeleteFileA(scriptFile.c_str());

    if (result == 0) {
        std::cout << "Drive cleaned successfully: " << drive.name << std::endl;
        return true;
    } else {
        std::cerr << "Failed to clean drive: " << drive.name << std::endl;
        return false;
    }
}

 // namespace DriveUtils

