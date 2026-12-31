#include <nitro/mi.h>

#include "../game/card_service.h"

void Cartridge_SetBackupParameters(int backupType) {
    CardRequest *const backup = gCartridgeState.request;

    MI_CpuFill8(&backup->spec, 0, sizeof(BackupSpec));
    backup->backupType = backupType;
    backup->spec.flags = 0x3f;
    if (backupType != 0) {
        const u32 capacity = 1 << ((backupType >> 8) & 0xff);
        const int kind = backupType & 0xff;

        backup->spec.capacity = capacity;
        backup->spec.unk48 = 0xff;
        if (kind == 1) {
            switch (capacity) {
            case 0x200:
                backup->spec.pageSize = 0x10;
                backup->spec.addressBytes = 1;
                backup->spec.unk28 = 5;
                backup->spec.unk48 = 0xf0;
                break;
            case 0x2000:
                backup->spec.pageSize = 0x20;
                backup->spec.addressBytes = 2;
                backup->spec.unk28 = 5;
                backup->spec.unk48 = 0;
                break;
            case 0x10000:
                backup->spec.pageSize = 0x80;
                backup->spec.addressBytes = 2;
                backup->spec.unk28 = 10;
                backup->spec.unk48 = 0;
                break;
            default:
                goto rejectBackupType;
            }
            backup->spec.sectorSize = backup->spec.pageSize;
            backup->spec.flags |= 0x40;
            backup->spec.flags |= 0x100;
            backup->spec.flags |= 0x200;
            return;
        } else if (kind == 2) {
            switch (capacity) {
            case 0x40000:
            case 0x80000:
            case 0x100000:
                backup->spec.unk2c = 25;
                backup->spec.unk30 = 300;
                backup->spec.unk44 = 300;
                backup->spec.unk3c = 5000;
                backup->spec.flags |= 0x80;
                backup->spec.flags |= 0x400;
                break;
            case 0x200000:
                backup->spec.unk3c = 1000;
                backup->spec.unk40 = 3000;
                backup->spec.unk34 = 17000;
                backup->spec.unk38 = 40000;
                backup->spec.unk48 = 0;
                backup->spec.flags |= 0x1000;
                break;
            case 0x800000:
                backup->spec.unk3c = 1000;
                backup->spec.unk40 = 3000;
                backup->spec.unk34 = 68000;
                backup->spec.unk38 = 160000;
                backup->spec.unk48 = 0;
                backup->spec.flags |= 0x1000;
                break;
            default:
                goto rejectBackupType;
            }
            backup->spec.sectorSize = 0x10000;
            backup->spec.pageSize = 0x100;
            backup->spec.addressBytes = 3;
            backup->spec.unk28 = 5;
            backup->spec.flags |= 0x40;
            backup->spec.flags |= 0x100;
            backup->spec.flags |= 0x200;
            backup->spec.flags |= 0x800;
            return;
        } else if (kind == 3) {
            switch (capacity) {
            case 0x2000:
            case 0x8000:
                backup->spec.pageSize = capacity;
                backup->spec.sectorSize = capacity;
                backup->spec.addressBytes = 2;
                backup->spec.unk48 = 0;
                backup->spec.flags |= 0x40;
                backup->spec.flags |= 0x100;
                backup->spec.flags |= 0x200;
                return;
            }
        }
    rejectBackupType:
        backup->backupType = 0;
        backup->spec.capacity = 0;
        gCartridgeState.request->result = 3;
        return;
    }
}
