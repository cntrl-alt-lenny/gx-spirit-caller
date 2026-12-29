#include "../game/ov002_command.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"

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
        Ov002CardWord *word = Ov002_GetCardWord(owner, area, index);
        Ov002CardWord card = *word;

        Ov002_RemoveDeckCardByWord(player, &card);

        if (bottom != 0) {
            Ov002_PutOnBottomOfDeck(player, &card);
        } else {
            Ov002_PutOnTopOfDeck(player, &card);
        }

        Ov002_StartScreenCommand(0x14, player, DECK, 0);
    }

    COMMAND_QUEUE.active = 0;
}
