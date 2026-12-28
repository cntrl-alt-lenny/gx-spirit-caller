#include "../game/scene2d.h"

extern DuelistState *Duelist_GetState(int duelist);
extern void Closet_AddItem(int bit);

/* Gives the player a closet item of the duelist: clothes are the items 0 to 15, duel disks those from
 * 16 on. choice has a bit for each of the two items that some duelists have. For duelists 5 and 75,
 * bit 0 gives item 7, although Duelist_ListClosetItems names item 8 first. */
void Duelist_GiveClosetItem(int duelist, int choice) {
    DuelistState *state;

    GetSystemWork();
    switch (duelist) {
    case 27:
        Closet_AddItem(1);
        break;
    case 63:
        Closet_AddItem(2);
        break;
    case 28:
        Closet_AddItem(3);
        break;
    case 94:
        Closet_AddItem(4);
        break;
    case 25:
        Closet_AddItem(5);
        break;
    case 62:
        Closet_AddItem(9);
        break;
    case 57:
        Closet_AddItem(10);
        break;
    case 41:
        Closet_AddItem(17);
        break;
    case 54:
        Closet_AddItem(19);
        break;
    case 56:
        Closet_AddItem(20);
        break;
    case 53:
        Closet_AddItem(21);
        break;
    case 58:
    case 72:
        Closet_AddItem(22);
        break;
    case 49:
        gSave.clothesAndDisks |= (choice & 1) << 6;
        gSave.clothesAndDisks |= ((choice & 2) != 0) << 18;
        break;
    case 5:
    case 75:
        gSave.clothesAndDisks |= (choice & 1) << 7;
        gSave.clothesAndDisks |= ((choice & 2) != 0) << 8;
        break;
    }
    state = Duelist_GetState(duelist);
    state->givenItems |= choice;
}
