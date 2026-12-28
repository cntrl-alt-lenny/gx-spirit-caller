#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"

extern int Ov002_AskYesNo(int text);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_DestroySlotToDeckOrExtra(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveMysticSwordsmanLV6(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80: {
        Ov002Slot *slot = DUEL.players[BATTLE.other & 1].slots;
        slot += BATTLE.otherSlot;
        if (slot->card.id == 0) return 0;
        if (BATTLE.other != slot->card.player) {
            DUEL.dialogResult = 0;
        } else if (gOv002_PlayerTypes[effect->player] == 1) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNo(0x137);
        }
        return 0x7f;
    }
    case 0x7f:
        if (DUEL.dialogResult) {
            Ov002_DestroySlotToDeckOrExtra(effect, BATTLE.other, BATTLE.otherSlot);
        } else {
            Ov002_DestroySlot(effect, BATTLE.other, BATTLE.otherSlot);
        }
        break;
    }
    return 0;
}
