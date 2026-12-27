#include "../game/ov002_command.h"

extern int data_ov002_022cd664[];

extern void Ov002_RecordSlotAttack(int self, int slot);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

/* An attack still counts when it is negated. */
void Ov002_CommandNegateAttack(void) {
    int player = COMMAND_PLAYER;
    int slot = COMMAND.a;

    if (DUEL.linked == 0 || data_ov002_022cd664[DUEL.turnPlayer] != 2) {
        DUEL.battleStep = 0xb;
        DUEL.battleStepState = 0;
    }
    Ov002_RecordSlotAttack(player, slot);
    DUEL.flags &= ~2;
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
