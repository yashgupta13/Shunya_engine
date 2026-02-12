#pragma once
#include <windows.h>
#include <winioctl.h>   // IOCTL_STORAGE_QUERY_PROPERTY, IOCTL_DISK_GET_LENGTH_INFO
#include <string>
#include <vector>
// Storage structures
#include <ntddstor.h>   // STORAGE_PROPERTY_QUERY, STORAGE_DEVICE_DESCRIPTOR
#include <ntdddisk.h>   // DISK structures, GET_LENGTH_INFORMATION
#include "ds.h"

#ifndef PARTITION_BASIC_DATA_GUID
// Basic data partition GUID: EBD0A0A2-B9E5-4433-87C0-68B6B72699C7
static const GUID PARTITION_BASIC_DATA_GUID =
    { 0xEBD0A0A2, 0xB9E5, 0x4433, {0x87,0xC0,0x68,0xB6,0xB7,0x26,0x99,0xC7} };
#endif

#ifndef PARTITION_SYSTEM_GUID
// EFI System partition GUID: C12A7328-F81F-11D2-BA4B-00A0C93EC93B
static const GUID PARTITION_SYSTEM_GUID =
    { 0xC12A7328, 0xF81F, 0x11D2, {0xBA,0x4B,0x00,0xA0,0xC9,0x3E,0xC9,0x3B} };
#endif

#ifndef PARTITION_MSFT_RECOVERY_GUID
// Microsoft Recovery partition GUID: 27F5A0D2-1E53-4E20-BD6D-1FDD3B2C38C0
static const GUID PARTITION_MSFT_RECOVERY_GUID =
    { 0x27F5A0D2, 0x1E53, 0x4E20, {0xBD,0x6D,0x1F,0xDD,0x3B,0x2C,0x38,0xC0} };
#endif



inline std::vector<PartitionInfo> ListDrivePartitions(int driveIndex);
// -----------------------------
// Helpers
// -----------------------------
inline std::string GetBusTypeString(int busType) {
    switch (busType) {
    case BusTypeScsi: return "SCSI";
    case BusTypeAta: return "SATA";
    case BusTypeNvme: return "NVMe";
    case BusTypeUsb: return "USB";   // refined later if SSD/HDD
    case BusTypeSas: return "SAS";
    default: return "Unknown";
    }
}

// -----------------------------
// Get Drive Info Function
// -----------------------------
inline DriveInfo GetPhysicalDriveInfo(int driveIndex) {
    DriveInfo info{};
    info.name = "\\\\.\\PhysicalDrive" + std::to_string(driveIndex);

    HANDLE hDevice = CreateFileA(info.name.c_str(),
                                 GENERIC_READ | GENERIC_WRITE,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE,
                                 NULL, OPEN_EXISTING, 0, NULL);
    if (hDevice == INVALID_HANDLE_VALUE) {
        return info; // invalid or not present
    }

    BYTE buffer[1024] = {0};
    DWORD bytesReturned = 0;
    int detectedBusType = -1;

    // Query Device Descriptor
    STORAGE_PROPERTY_QUERY query{};
    query.PropertyId = StorageDeviceProperty;
    query.QueryType = PropertyStandardQuery;

    if (DeviceIoControl(hDevice, IOCTL_STORAGE_QUERY_PROPERTY,
                        &query, sizeof(query),
                        &buffer, sizeof(buffer),
                        &bytesReturned, NULL)) {

        STORAGE_DEVICE_DESCRIPTOR* desc = (STORAGE_DEVICE_DESCRIPTOR*)buffer;

        if (desc->ProductIdOffset)
            info.model = (char*)(buffer + desc->ProductIdOffset);
        if (desc->SerialNumberOffset)
            info.serialNumber = (char*)(buffer + desc->SerialNumberOffset);
        if (desc->ProductRevisionOffset)
            info.firmware = (char*)(buffer + desc->ProductRevisionOffset);

        detectedBusType = desc->BusType;
        info.busType = GetBusTypeString(detectedBusType);
    }

    // HDD vs SSD (seek penalty check)
    STORAGE_PROPERTY_QUERY querySeek{};
    querySeek.PropertyId = StorageDeviceSeekPenaltyProperty;
    querySeek.QueryType = PropertyStandardQuery;

    DEVICE_SEEK_PENALTY_DESCRIPTOR seekPenalty{};
    if (DeviceIoControl(hDevice, IOCTL_STORAGE_QUERY_PROPERTY,
                        &querySeek, sizeof(querySeek),
                        &seekPenalty, sizeof(seekPenalty),
                        &bytesReturned, NULL)) {
        info.physicalType = seekPenalty.IncursSeekPenalty ? "HDD" : "SSD";
    } else {
        info.physicalType = "Unknown";
    }

    // If bus is USB, append SSD/HDD
    if (detectedBusType == BusTypeUsb && info.physicalType != "Unknown") {
        info.busType = "USB " + info.physicalType;
    }

    // Capacity
    GET_LENGTH_INFORMATION lengthInfo{};
    if (DeviceIoControl(hDevice, IOCTL_DISK_GET_LENGTH_INFO,
                        NULL, 0,
                        &lengthInfo, sizeof(lengthInfo),
                        &bytesReturned, NULL)) {
        info.size = lengthInfo.Length.QuadPart;
    }

    CloseHandle(hDevice);

    //partions
    info.partitions=ListDrivePartitions(driveIndex);
    return info;
}
inline std::string CheckWipeSupport(const DriveInfo& info) {
    if (info.busType.find("SATA") != std::string::npos) {
        // SATA/ATA drives usually support SECURITY ERASE
        return "Likely (ATA Secure Erase)";
    }
    else if (info.busType.find("NVMe") != std::string::npos) {
        // NVMe drives usually support FormatNVM or Sanitize
        return "Likely (NVMe Sanitize / Format NVM)";
    }
    else if (info.busType.find("SAS") != std::string::npos ||
             info.busType.find("SCSI") != std::string::npos) {
        return "Possible (SCSI Sanitize command)";
    }
    else if (info.busType.find("USB") != std::string::npos) {
        // Most USB enclosures block low-level wipe commands
        return "Not directly (USB bridge hides wipe commands)";
    }
    return "Unknown";
}

inline std::string PartitionTypeToString(const PARTITION_INFORMATION_EX& part) {
    if (part.PartitionStyle == PARTITION_STYLE_MBR) {
        switch (part.Mbr.PartitionType) {
        case PARTITION_FAT_12: return "FAT12";
        case PARTITION_FAT_16: return "FAT16";
        case PARTITION_IFS:    return "NTFS/ExFAT";
        case PARTITION_EXTENDED: return "Extended";
        case PARTITION_HUGE:   return "FAT32";
        default: return "MBR Other";
        }
    } else if (part.PartitionStyle == PARTITION_STYLE_GPT) {
        // We can check specific GPT partition type GUIDs if needed
        if (IsEqualGUID(part.Gpt.PartitionType, PARTITION_BASIC_DATA_GUID))
            return "Basic Data";
        else if (IsEqualGUID(part.Gpt.PartitionType, PARTITION_SYSTEM_GUID))
            return "EFI System";
        else if (IsEqualGUID(part.Gpt.PartitionType, PARTITION_MSFT_RECOVERY_GUID))
            return "Recovery";
        else
            return "GPT Other";
    }
    return "Unknown";
}

// Function to list partitions of a physical drive
inline std::vector<PartitionInfo> ListDrivePartitions(int driveIndex) {
    std::vector<PartitionInfo> partitions;
    std::string devicePath = "\\\\.\\PhysicalDrive" + std::to_string(driveIndex);

    HANDLE hDevice = CreateFileA(devicePath.c_str(),
                                 GENERIC_READ,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE,
                                 NULL, OPEN_EXISTING, 0, NULL);

    if (hDevice == INVALID_HANDLE_VALUE) {
        return partitions; // no partitions
    }

    BYTE buffer[4096] = {0};
    DWORD bytesReturned = 0;

    if (DeviceIoControl(hDevice,
                        IOCTL_DISK_GET_DRIVE_LAYOUT_EX,
                        NULL, 0,
                        buffer, sizeof(buffer),
                        &bytesReturned, NULL)) {

        DRIVE_LAYOUT_INFORMATION_EX* layout =
            reinterpret_cast<DRIVE_LAYOUT_INFORMATION_EX*>(buffer);

        for (DWORD i = 0; i < layout->PartitionCount; i++) {
            const PARTITION_INFORMATION_EX& part = layout->PartitionEntry[i];
            if (part.PartitionLength.QuadPart == 0) continue; // skip empty slots

            PartitionInfo pi;
            pi.index = part.PartitionNumber;
            pi.offset = part.StartingOffset.QuadPart;
            pi.size   = part.PartitionLength.QuadPart;
            pi.type   = PartitionTypeToString(part);

            partitions.push_back(pi);
        }
    }

    CloseHandle(hDevice);
    return partitions;
}

