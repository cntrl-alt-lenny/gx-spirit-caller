#include "../game/ov002_command.h"

extern int Ov002_FindCard(int copy);
extern int *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_RemoveDeckCardByWord(int player, int *value);
extern void Ov002_PutOnBottomOfDeck(int arg0, int arg1);
extern void Ov002_PutOnTopOfDeck(int player, int value);

void Ov002_CommandReorderDeckCard(void) {
    int player = COMMAND_PLAYER;
    u16 expectedArea = COMMAND.a;
    u16 copy = COMMAND.b;
    u16 bottom = COMMAND.c;

    int location = Ov002_FindCard(copy);
    u16 playerAndArea = (u16)location;
    int area = (playerAndArea >> 8) & 0xff;

    if (area == expectedArea) {
        int owner = location & 0xff;
        u16 index = (u16)((unsigned int)location >> 16);
        int *word = Ov002_GetCardWord(owner, area, index);
        int card = *word;

        Ov002_RemoveDeckCardByWord(player, &card);

        if (bottom != 0) {
            Ov002_PutOnBottomOfDeck(player, (int)&card);
        } else {
            Ov002_PutOnTopOfDeck(player, (int)&card);
        }

        Ov002_StartScreenCommand(0x14, player, DECK, 0);
    }

    COMMAND_QUEUE.active = 0;
}
