#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateWithRequiredFaceUpAlly(Ov002Effect *effect, Ov002Effect *context) {
    /* The default path keeps the incoming argument until a card ID replaces it. */
    int requiredId = (int)context;
    unsigned int event = effect->event;

    if (event != EVENT_USE_SPELL_TRAP_TABLE) {
        int id = effect->id;
        switch (id) {
        case 0x1760:
            requiredId = 0x173c;
            break;
        case 0x1765:
            requiredId = 0x173c;
            break;
        case BURST_RETURN:
            requiredId = ELEMENTAL_HERO_BURSTINATRIX;
            break;
        case BUBBLE_ILLUSION:
            requiredId = ELEMENTAL_HERO_BUBBLEMAN;
            break;
        }
        if (Ov002_CountFaceUpCardsOf(effect->player, requiredId) == 0) {
            return 0;
        }
    }
    return 1;
}
