#include "game/ov002_choice_ids.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

enum {
    THE_FORCEFUL_SENTRY = 0x132b,
    DUST_TORNADO = 0x137c,
    MONSTER_RELIEF = 0x1579,
    ANTE = 0x15e8,
    D_D_DESIGNATOR = 0x16d3,
    GOOD_GOBLIN_HOUSEKEEPING = 0x1888,
    ELEMENTAL_ABSORBER = 0x1a19
};

extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_QueueShowTargetCopy(int player, int area, int copy);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterRequestedHandCard(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

int Ov002_RunChooseHandCardRequest(int player, int effectId) {
    u16 declaredId = DUEL.requestValues[1];
    u32 i, found;
    Ov002CardWord *entry;
    char message[256];
    switch (DUEL.requestState) {
    case 0:
        found = 0;
        DUEL.replyValues[0] = 0;
        DUEL.replyValues[1] = 0;
        DUEL.replyValues[2] = effectId;
        i = found;
        if (i < DUEL.players[player & 1].handCount) {
            do {
                if (Ov002_FilterRequestedHandCard(player, HAND, i)) {
                    found = 1;
                    break;
                }
                i++;
            } while (i < DUEL.players[player & 1].handCount);
        }
        if (!found) {
            return 1;
        }
        switch (effectId) {
        case MAJOR_RIOT:
            break;
        case THE_FORCEFUL_SENTRY:
            Ov002_ShowPrompt(player, 0x1f);
            break;
        case DUST_TORNADO:
            Ov002_ShowPrompt(player, 0x2e);
            break;
        case MONSTER_RELIEF:
        case 0x17c3:
            Ov002_ShowPrompt(player, MSG_SUMMON_FROM_HAND);
            break;
        case D_D_DESIGNATOR:
            Ov002_FormatText(message, 0x60, Card_GetName(declaredId));
            Ov002_ShowPrompt(player, (int)message);
            break;
        case 0x15dc:
        case GOOD_GOBLIN_HOUSEKEEPING:
            Ov002_ShowPrompt(player, 0x1f);
            break;
        case ANTE:
            Ov002_ShowPrompt(player, 0xf3);
            break;
        case ELEMENTAL_ABSORBER:
            Ov002_ShowPrompt(player, 0x46);
            break;
        }
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(player, effectId, Ov002_FilterRequestedHandCard);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterRequestedHandCard);
        }
        DUEL.requestState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            DUEL.replyValues[0] = DUEL.selectedIndex;
            entry = &DUEL.players[player & 1].hand[DUEL.selectedIndex];
            DUEL.replyValues[1] = COPY_AT(entry);
            DUEL.requestState++;
            return 0;
        }
        DUEL.requestState--;
        return 0;
    case 2:
        Ov002_QueueShowTargetCopy(player, HAND, DUEL.replyValues[1]);
        DUEL.requestState++;
        return 0;
    }
    return 1;
}
