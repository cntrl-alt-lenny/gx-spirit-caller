#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CanFlipSummon(int a, int b);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Card_GetFlipKind(int id);

int Ov002_AiShouldFlipBeforeTribute(int player, int slotIndex) {
    int id;

    if (Ov002_CanFlipSummon(player, slotIndex) != 0) {
        id = Ov002_GetSlotCardId(player, slotIndex);
        switch (id) {
        case 0x1533:
        case STEALTH_BIRD:
        case 0x19f1:
            return 1;
        case MORPHING_JAR:
            return DUEL.players[player & 1].handCount <= 5;
        case REAPER_OF_THE_CARDS:
        case TRAP_MASTER:
        case MAN_EATER_BUG:
        case HANE_HANE:
        case PENGUIN_SOLDIER:
        case 0x1227:
        case JOWLS_OF_DARK_DEMISE:
        case ELECTROMAGNETIC_BAGWORM:
        case 0x1413:
        case SWARM_OF_SCARABS:
        case SWARM_OF_LOCUSTS:
        case GUARDIAN_SPHINX:
        case 0x16ba:
        case NIGHT_ASSAILANT:
        case 0x17e0:
        case 0x186e:
        case 0x1877:
        case 0x18ba:
        case 0x18bb: {
            Ov002Slot *slot = DUEL.players[player & 1].slots;
            Ov002Effect effect = { 0 };
            effect.id = id;
            effect.player = (u16)player;
            effect.slot = (u16)slotIndex;
            effect.copy = (u16)(COPY(slot[slotIndex].card));
            effect.category = 1;
            if (Ov002_CountFittingSlotsOf(&effect, 1 - player) == 0) {
                return 0;
            }
            break;
        }
        case GREENKAPPA:
            if (Ov002_CountSpellsAndTrapsWithFilters(1 - player, 0, 1, 1) < 2) {
                return 0;
            }
            break;
        }
        return Card_GetFlipKind(id);
    }
    return 0;
}
