#include "../game/scene2d.h"

extern void *Duelist_GetState(int duelist);
extern void Closet_AddItem(int bit);

typedef struct {
    unsigned int : 2;
    unsigned int choices : 2;
} Bits;

void Duelist_GiveClosetItem(int duelist, int choice) {
    Bits *record;

    GetSystemWork();
    switch (duelist) {
    case 0x1b:
        Closet_AddItem(1);
        break;
    case 0x3f:
        Closet_AddItem(2);
        break;
    case 0x1c:
        Closet_AddItem(3);
        break;
    case 0x5e:
        Closet_AddItem(4);
        break;
    case 0x19:
        Closet_AddItem(5);
        break;
    case 0x3e:
        Closet_AddItem(9);
        break;
    case 0x39:
        Closet_AddItem(0xa);
        break;
    case 0x29:
        Closet_AddItem(0x11);
        break;
    case 0x36:
        Closet_AddItem(0x13);
        break;
    case 0x38:
        Closet_AddItem(0x14);
        break;
    case 0x35:
        Closet_AddItem(0x15);
        break;
    case 0x3a:
    case 0x48:
        Closet_AddItem(0x16);
        break;
    case 0x31:
        gSave.clothesAndDisks |= (choice & 1) << 6;
        gSave.clothesAndDisks |= ((choice & 2) != 0) << 18;
        break;
    case 5:
    case 0x4b:
        gSave.clothesAndDisks |= (choice & 1) << 7;
        gSave.clothesAndDisks |= ((choice & 2) != 0) << 8;
        break;
    }
    record = (Bits *)((char *)Duelist_GetState(duelist) + 0x10);
    record->choices |= choice;
}
