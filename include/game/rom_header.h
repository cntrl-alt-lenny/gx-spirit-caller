#ifndef GAME_ROM_HEADER_H_
#define GAME_ROM_HEADER_H_

/* One of the two programs on the card. */
typedef struct {
    unsigned int offset; /* on the card */
    unsigned int entry;
    unsigned int address;
    unsigned int size;
} RomProgram;

typedef struct {
    char pad00[0xc];
    char gameCode[4];  /* 0x0c */
    char makerCode[2]; /* 0x10 */
    char pad12[0xe];
    RomProgram arm9;   /* 0x20 */
    RomProgram arm7;   /* 0x30 */
    char pad40[0x20];  /* the file tables and the overlay tables, as RomRegion */
    unsigned int w60;  /* how the card wants to be read: for the register 0x040001a4 */
} RomHeader;
extern RomHeader *gCardRomHeader;

/* The header of the program that runs, in the memory that both processors share. */
#define RUNNING_ROM_HEADER ((RomHeader *)0x027ffe00)
#define ROM_HEADER_SIZE 0x160

#endif
