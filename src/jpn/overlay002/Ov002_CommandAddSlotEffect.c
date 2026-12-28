#include "../game/ov002_command.h"

extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov002_AppendCopyEffect(int copy, int kindAndParameter, int pair, int value);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandAddSlotEffect(void) {
    int player = COMMAND_PLAYER;
    int target = COMMAND.a;
    int effect = COMMAND.b;
    int value = COMMAND.c;
    int slotOrIndex = (unsigned char)target;
    int kindAndParameter = (unsigned char)(target >> 8);
    int key = effect & 0x7fff;

    if (effect & 0x8000) {
        Ov002_AppendCopyEffect(player + (slotOrIndex << 1), kindAndParameter, key, value);
    } else {
        Ov002_AppendSlotEffect(player, slotOrIndex, kindAndParameter, key, value);
    }
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
