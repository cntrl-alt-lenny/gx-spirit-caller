#include "../game/ov002_command.h"

extern void Ov002_RemoveLinksBySource(int index, u16 source, int removeAll);
extern void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
extern void Ov002_RemoveEffectsByKindAndPair(int index, int pair, int kind, int removeAll);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandRemoveSlotEffect(void) {
    int player = COMMAND_PLAYER;
    int target = COMMAND.a;
    int effect = COMMAND.b;
    int options = COMMAND.c;
    int slotOrIndex = (unsigned char)target;
    int kind = (unsigned char)(target >> 8);
    int key = effect & 0x7fff;
    int all = (unsigned char)options;
    int exactKind = (unsigned char)(options >> 8);

    if (effect & 0x8000) {
        Ov002_RemoveEffectsById(DUEL.records[slotOrIndex * 2 + player].chain, (unsigned short)key, all);
    } else if (exactKind) {
        Ov002_RemoveEffectsByKindAndPair(SLOT(player, slotOrIndex).chain, (unsigned short)key, kind, all);
    } else if (kind >= 6) {
        Ov002_RemoveLinksBySource(SLOT(player, slotOrIndex).chain, (unsigned short)key, all);
    } else {
        Ov002_RemoveEffectsById(SLOT(player, slotOrIndex).chain, (unsigned short)key, all);
    }
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
