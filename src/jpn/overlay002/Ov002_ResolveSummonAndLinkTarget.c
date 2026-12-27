#include "../game/ov002_effect_steps.h"
#include "../game/ov002_selection.h"

extern unsigned int Card_GetIcon(int id);
extern u32 Ov002_FindCard(u32 copy);
extern void *Ov002_GetCardWordByCopy(int copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern int func_ov002_021c3528(int, int, int);
extern void func_ov002_021d5c58(int player, int source, int target);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveSummonAndLinkTarget(Ov002Effect *effect, int previous) {
    int side = effect->player;
    int index = effect->slot;
    Ov002CardWord *rec = &SLOT(side, index).card;
    int key, mode, ok;
    u32 packed;
    int high, a;

    if (effect->copy != COPY_AT(rec)) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!effect->effectNegated && Ov002_CanActivateSpecialSummonWithFreeZone(effect,
                previous) && effect->unk7 == 1) {
            key = Ov002_GetTargetCopy(effect, 0);
            packed = Ov002_FindCard(key);
            a = (u8)packed;
            high = (u16)(packed >> 16);
            if (effect->id != MIRACULOUS_DESCENT) {
                ok = (u8)((u16)packed >> 8) == 14 && func_ov002_021c3304(effect->player, a, high);
            } else {
                ok = (u8)((u16)packed >> 8) == 15 && func_ov002_021c3528(effect->player, a, high);
            }
            if (ok) {
                mode = 2;
                func_ov002_021e2a4c();
                switch (effect->id) {
                case PREMATURE_BURIAL:
                case CALL_OF_THE_HAUNTED:
                case AUTONOMOUS_ACTION_UNIT:
                case 0x1b65:
                    mode = 0;
                    break;
                case SOUL_RESURRECTION:
                    mode = 1;
                    break;
                }
                func_ov002_0227ab74(effect->player, Ov002_GetCardWordByCopy(key),
                        1, mode, 0);
                return 0x7f;
            }
        }
        if (Card_GetIcon(effect->id) == 3) {
            effect->sendToGrave = 1;
        }
        return 0;
    case 0x7f:
        switch (effect->id) {
        case CALL_OF_THE_HAUNTED:
        case SOUL_RESURRECTION:
        case MIRACULOUS_DESCENT:
        case FOSSIL_EXCAVATION:
        case 0x1b65:
            Ov002_QueueAddSlotEffect(effect->player, data_ov002_022cd220.slot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 0x17, 0);
            break;
        case PREMATURE_BURIAL:
        case AUTONOMOUS_ACTION_UNIT:
        case FULFILLMENT_OF_THE_CONTRACT:
        case RE_FUSION:
        case SYMBOL_OF_HERITAGE:
            func_ov002_021d5c58(effect->player, (u16)((u8)effect->player | ((u8)effect->slot << 8)),
                    (u16)((u8)effect->player | ((u8)data_ov002_022cd220.slot << 8)));
            break;
        }
        return 0x64;
    case 0x64:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
