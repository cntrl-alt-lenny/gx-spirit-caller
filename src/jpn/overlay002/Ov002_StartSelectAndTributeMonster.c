#include "../game/ov002_effect_steps.h"

extern char *Card_GetName(int id);
extern int Card_GetAttack(int id);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_TributeOwnSlot(int player, int slot);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot);
extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

/* The player picks a monster to tribute as the cost. Some effects save its stats, id or copy in
 * the target words for later steps. */
int Ov002_StartSelectAndTributeMonster(Ov002Effect *effect, Ov002Effect *previous) {
    char prompt[0x200];
    Ov002SlotTest test;
    int tributeId;
    int player, slot;

    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    switch (EFFECTS.startState) {
    case 0:
        tributeId = 0;
        test = (Ov002SlotTest)Ov002_EffectFitsSlot;
        switch (effect->id) {
        case KURIBOH:
            tributeId = KURIBOH;
            break;
        case 0x167d:
            tributeId = DARK_MAGICIAN;
            break;
        case DEDICATION_THROUGH_LIGHT_AND_DARKNESS:
            tributeId = DARK_MAGICIAN;
            break;
        case 0x187e:
            tributeId = GEARFRIED_THE_IRON_KNIGHT;
            break;
        case SPIRITUAL_WIND_ART_MIYABI:
            test = (Ov002SlotTest)Ov002_FitsSlotTributeByStats;
            break;
        case 0x19b5:
            tributeId = CYBER_DRAGON;
            break;
        case EDGE_HAMMER:
            tributeId = ELEMENTAL_HERO_BLADEDGE;
            break;
        case 0x1b1f:
            tributeId = 0x19a7;
            break;
        }
        if (!Ov002_CountSlotsWhere(effect, test)) {
            return 1;
        }
        if (tributeId) {
            Ov002_FormatText(prompt, MSG_CHOOSE_NAMED_TRIBUTE, Card_GetName(tributeId));
            Ov002_ShowPrompt(effect->player, (int)prompt);
        } else {
            Ov002_ShowPrompt(effect->player, MSG_CHOOSE_TRIBUTE);
        }
        Ov002_StartSlotSelection(effect->player, effect->id, (int)test);
        ++EFFECTS.startState;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            slot = DUEL.selectedArea + DUEL.selectedIndex;
            player = DUEL.selectedPlayer;
            switch (effect->id) {
            case CATAPULT_TURTLE:
                effect->targets[0] = (Ov002_GetSlotAttack(player, slot) + 1) >> 1;
                break;
            case BURST_BREATH:
                effect->targets[0] = Ov002_GetSlotAttack(player, slot);
                effect->choiceCount++;
                break;
            case INSECT_IMITATION:
            case METAMORPHOSIS:
                effect->targets[0] = Ov002_GetSlotLevel(player, slot);
                break;
            case NINJITSU_ART_OF_TRANSFORMATION:
                effect->targets[0] = Ov002_GetSlotLevel(player, slot) + 3;
                effect->choiceCount++;
                break;
            case ORCA_MEGA_FORTRESS_OF_DARKNESS:
                effect->targets[1] = Ov002_GetSlotCardId(player, slot);
                break;
            case SPIRITUAL_EARTH_ART_KUROGANE: {
                Ov002Slot *slots = DUEL.players[player & 1].slots;

                effect->targets[1] = COPY(slots[slot].card);
                break;
            }
            case SPIRITUAL_FIRE_ART_KURENAI:
                effect->targets[0] = Ov002_GetSlotBaseAttack(player, slot);
                break;
            case 0x1855:
            case RAVIEL_LORD_OF_PHANTASMS:
                effect->targets[0] = Ov002_GetSlotBaseAttack(player, slot);
                Ov002_StartMarkOncePerTurn(effect, previous);
                break;
            case 0x1a2b:
            case 0x1a2c:
            case 0x1a2d:
            case 0x1a2e:
            case DESTINY_HERO_DASHER:
            case SUPER_CONDUCTOR_TYRANNO:
                Ov002_StartMarkOncePerTurn(effect, previous);
                break;
            case LINEAR_ACCELERATOR_CANNON: {
                Ov002Slot *selected = &SLOT(player, slot);

                effect->targets[0] = (Card_GetAttack(selected->card.id) + 1) >> 1;
                if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
                    Ov002_AddPlayerEffect(effect->player, effect->id, 1, effect->copy);
                }
                break;
            }
            }
            Ov002_TributeOwnSlot(player, slot);
            return 1;
        }
        --EFFECTS.startState;
        return 0;
    }
    return 0;
}
