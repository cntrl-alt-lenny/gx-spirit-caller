#include "../game/ov002_command.h"
#include "game/ov002_screen.h"

extern int Ov002_StartScreenCommand(int command, int value0, int value1, int value2);
extern int Ov002_IsScreenCommandBusy(int screen);
extern void Ov002_ShuffleDeck(int player);

/* A and B of the command are the two halves of the random seed for the shuffle. */
void Ov002_CommandDeckShuffle(void) {
    int player;
    int step;
    unsigned int seedLow;
    unsigned int seedHigh;
    unsigned int seed;

    player = COMMAND_PLAYER;
    seedLow = COMMAND.a;
    seedHigh = COMMAND.b;
    step = COMMAND_QUEUE.step;
    seed = seedLow | (seedHigh << 16);

    switch (step) {
    case 0:
        if (DUEL.players[player & 1].deckCount < 2) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        Ov002_StartScreenCommand(SCREEN_SHUFFLE_DECK, player, 0, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_SHUFFLE_DECK) != 0) {
            return;
        }
        DUEL.randomSeed = seed;
        Ov002_ShuffleDeck(player);
        Ov002_StartScreenCommand(SCREEN_PILE_COUNT, player, DECK, 0);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
