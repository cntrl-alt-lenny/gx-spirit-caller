#ifndef GAME_ROM_HEADER_H_
#define GAME_ROM_HEADER_H_

typedef struct {
    char pad[0x60];
    unsigned int w60;
} RomHeader;
extern RomHeader *gCardRomHeader;

#endif
