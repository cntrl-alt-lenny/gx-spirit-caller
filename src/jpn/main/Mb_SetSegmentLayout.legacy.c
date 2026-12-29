/* Modes 0 and 1 halt on an invalid ARM9 or ARM7 segment before writing the output.
 * Some ARM7 segments use the next load address from *loadAddress. Mode 2 maps the ROM header. */

#include "../game/download_play.h"

extern void OS_HaltForever(void);

void Mb_SetSegmentLayout(MbRomHeader *header, const int *kind, MbSegment *segment,
    int *loadAddress) {
    int mode = *kind;
    /* Both address and size must load through the same pointer to match. */
    const MbRomRange *layout;
    unsigned int address, size;
    int invalid, relocate;
    unsigned int end;

    switch (mode) {
    case 0:
        layout = &header->arm9;
        address = layout->address;
        if (address >= 0x02000000 && address < 0x022c0000) {
            size = layout->size;
            if (address + size <= 0x022c0000) {
                segment->size = size;
                segment->address = layout->address;
                segment->loadAddress = segment->address;
                segment->flags &= ~1;
                return;
            }
        }
        OS_HaltForever();
        return;

    case 1:
        layout = &header->arm7;
        address = layout->address;
        size = layout->size;
        end = address + size;
        invalid = 0;
        relocate = 0;

        if (address >= 0x02000000 && address < 0x023fe800) {
            if (end > 0x02300000) {
                if (end < 0x023fe800 && size <= 0x40000) {
                    relocate = 1;
                } else {
                    invalid = 1;
                }
            }
        } else if (address >= 0x037f8000 && address < 0x0380f000) {
            if (end <= 0x0380f000) {
                relocate = 1;
            } else {
                invalid = 1;
            }
        } else {
            invalid = 1;
        }

        if (invalid == 1) {
            OS_HaltForever();
        }

        segment->size = layout->size;
        segment->address = layout->address;
        if (!relocate) {
            segment->loadAddress = segment->address;
        } else {
            segment->loadAddress = *loadAddress;
            *loadAddress = *loadAddress + segment->size;
        }
        segment->flags = (segment->flags & ~1) | 1;
        return;

    case 2:
        segment->size = MB_ROM_HEADER_SIZE;
        segment->address = (unsigned int)MB_RUNNING_HEADER;
        segment->loadAddress = segment->address;
        segment->flags &= ~1;
        return;
    }
}
