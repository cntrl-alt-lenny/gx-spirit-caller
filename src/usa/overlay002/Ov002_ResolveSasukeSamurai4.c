#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"

extern int Ov002_AskForCoinChoice(int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);

int Ov002_ResolveSasukeSamurai4(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (gOv002_PlayerTypes[effect->player] == 1) {
            DUEL.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(effect->player, effect->slot, 1, DUEL.dialogResult);
        return 0x7e;
    case 0x7e:
        if (DUEL.replyValues[1]) {
            if (BATTLE.player == effect->player && BATTLE.slot == effect->slot) {
                Ov002_DestroySlot(effect, BATTLE.other, BATTLE.otherSlot);
            } else {
                Ov002_DestroySlot(effect, BATTLE.player, BATTLE.slot);
            }
        }
        return 0;
    }
    return 0;
}
