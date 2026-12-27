#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 value, int extra);

int func_ov002_02266138(int player) {
    int slot;
    char *cursor = (char *)&DUEL.players[player & 1];
    Ov002Slot *entry = (Ov002Slot *)(cursor + 0x30);
    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor += sizeof(Ov002Slot), entry++) {
        int id = Ov002_GetSlotCardId(player, slot);
        if (id == 0x1954 && ((Ov002Slot *)(cursor + 0x30))->faceUp != 0) {

            if (Ov002_CheckPackedEffectActivation(((player << 31) & 0x80000000) | 0x600000 |
                                            ((u32)((unsigned long long)slot << 16) & 0x1f0000) |
                                            (u16)id,
                        (u16)(COPY(entry->card)), 0)) {
                return 0;
            }
        }
    }
    return 1;
}
