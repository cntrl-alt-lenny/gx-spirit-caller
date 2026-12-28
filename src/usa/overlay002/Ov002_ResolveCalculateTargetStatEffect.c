#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern char gOv002_HandCounts[];
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotDefense(int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);
extern int Card_IsToken(int id);
extern int Card_GetAttack(int id);
extern int Ov002_CountInGrave(int side, unsigned int id);

/* Works out a number for the card and stores it with a lasting effect on the target. */
int Ov002_ResolveCalculateTargetStatEffect(Ov002Effect *effect) {
    int player, slot, i, offset, value;
    int target;

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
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
                value = Ov002_GetSlotDefense(player, slot);
                if (value >= 65535) {
                    value = 65535;
                }
                break;
            case ENERGY_DRAIN:
                value = *(int *)(gOv002_HandCounts + PLAYER_OFFSET(1 - effect->player)) * 200;
                break;
            case UNION_ATTACK:
                for (i = 0, offset = 0; i <= LAST_MONSTER_SLOT; i++, offset += sizeof(Ov002Slot)) {
                    if (i != slot) {
                        char *row = ROW_BYTES(effect->player);

                        if (((Ov002CardWord *)(row + 0x30 + offset))->id &&
                                CURSOR_SLOT(row + offset).faceUp &&
                                !CURSOR_SLOT(row + offset).battlePosition) {
                            value += Ov002_GetSlotAttack(effect->player, i);
                            Ov002_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, 1);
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
                value = (Ov002_GetSlotAttack(player, slot) + 1) >> 1;
                break;
            case 0x19b4:
                value = Ov002_CountInGrave(effect->player, 0x19a7) * 400;
                break;
            }
            Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 2, (u16)value);
        }
    }
    return 0;
}
