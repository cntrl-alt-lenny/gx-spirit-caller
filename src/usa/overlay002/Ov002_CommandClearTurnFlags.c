#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern void Ov002_ExpireTurnEffects(void);

/* The upper half of each flag word expires at the end of a turn. */
void Ov002_CommandClearTurnFlags(void) {
    int player;
    int i;

    Ov002_StartScreenCommand(0x48, COMMAND_PLAYER, 0, 0);
    for (player = 0; player < 2; player++) {
        for (i = 0; i <= 11; i++) {
            SLOT(player, i).flags = (unsigned short)SLOT(player, i).flags;
        }
    }
    DUEL.flags = (unsigned short)DUEL.flags;
    for (player = 0; player < 2; player++) {
        for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
            DUEL.players[player & 1].grave[i].fromEarlierTurn = 1;
        }
        for (i = 0; i < DUEL.players[player & 1].removedCount; i++) {
            DUEL.players[player & 1].removed[i].fromEarlierTurn = 1;
        }
    }
    Ov002_ExpireTurnEffects();
    COMMAND_QUEUE.active = 0;
}
