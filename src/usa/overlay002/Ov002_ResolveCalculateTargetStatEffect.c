#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf098[];
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotDefense(int, int);
extern int Ov002_GetSlotAttack(int, int);
extern int func_ov002_021d5918(Ov002Effect *, int, int, u16, u16, u16);
extern int Card_IsToken(int id);
extern int Card_GetAttack(int id);
extern int Ov002_CountInGrave(int side, unsigned int id);

int Ov002_ResolveCalculateTargetStatEffect(Ov002Effect *effect) {
    int side, index, i, off, value;
    int packed;

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        packed = Ov002_GetTargetSlot(effect, 0);
        side = (u8)packed;
        index = (u8)((u16)packed >> 8);
        if (Ov002_EffectStillFitsSlot((int)effect, side, index) != 0) {
            value = 0;
            switch (effect->id) {
            case DEAL_OF_PHANTOM:
                value = Ov002_CountMonstersInGrave(effect->player) * 100;
                break;
            case BARK_OF_DARK_RULER:
                value = effect->targets[2];
                break;
            case THE_SECRET_OF_THE_BANDIT:
                value = 1 - effect->player;
                break;
            case WILD_NATURE_S_RELEASE:
                value = Ov002_GetSlotDefense(side, index);
                if (value >= 65535) {
                    value = 65535;
                }
                break;
            case ENERGY_DRAIN:
                value = *(int *)(data_ov002_022cf098 + ((1 - effect->player) & 1) * 0x868) * 200;
                break;
            case UNION_ATTACK:
                for (i = 0, off = 0; i <= 4; i++, off += 20) {
                    if (i != index) {
                        char *p = ((char *)&DUEL) + (effect->player & 1) * (int)sizeof(Ov002Player);
                        if (((Ov002CardWord *)(p + 0x30 + off))->id && *(u16 *)(p + 0x38 + off) &&
                                !*(u16 *)(p + 0x36 + off)) {
                            value += Ov002_GetSlotAttack(effect->player, i);
                            func_ov002_021d5918(effect, effect->player, i, effect->id, 2, 1);
                        }
                    }
                }
                if (value >= 65535) {
                    value = 65535;
                }
                break;
            case GIFT_OF_THE_MARTYR:
                if (Card_IsToken(effect->targets[1]) == 0) {
                    value = Card_GetAttack(effect->targets[1]);
                }
                break;
            case HERO_HEART:
                value = (Ov002_GetSlotAttack(side, index) + 1) >> 1;
                break;
            case 0x19b4:
                value = Ov002_CountInGrave(effect->player, 0x19a7) * 400;
                break;
            }
            func_ov002_021d5918(effect, side, index, effect->id, 2, (u16)value);
        }
    }
    return 0;
}
