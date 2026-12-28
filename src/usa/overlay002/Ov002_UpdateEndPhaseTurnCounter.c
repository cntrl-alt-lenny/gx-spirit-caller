#include "../game/ov002_turn.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a, unsigned short b,
        unsigned short c);

int Ov002_UpdateEndPhaseTurnCounter(int player, int effectId, int duration) {
    u32 index;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, effectId) != 0) {
        index = SLOT(player, PLAYER_EFFECTS).chain;
        while (index != 0) {
            Ov002Node *entry = &DUEL.nodes[index];
            index = entry->next;
            if (entry->kind == 1 && entry->effectId == effectId) {
                Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER,
                        effectId, 1, duration - entry->unk2High);
            }
        }
    }
    return 1;
}
