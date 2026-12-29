#include "../game/file_system.h"

int IsValidArchiveBinary(NarcHeader *header) {
    if (header->magic != 0x4352414e) {
        return 0;
    }
    if (header->byteOrder != 0xfffe) {
        return 0;
    }
    return header->version == 0x100;
}
