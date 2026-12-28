#include "game/ov002_choice_ids.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} gOv002_DuelRequestAndReply;
#define REQUEST gOv002_DuelRequestAndReply
extern char gOv002_HandCounts[];
#define HAND_COUNT(p) (*(int *)(gOv002_HandCounts + ((p) & 1) * sizeof(Ov002Player)))

enum {
    SOLEMN_JUDGMENT = 0x12fd,
    HORN_OF_HEAVEN = 0x1300,
    DNA_SURGERY = 0x1357,
    MAGIC_DRAIN = 0x140d,
    DRAMATIC_RESCUE = 0x14b3,
    BUBBLE_CRASH = 0x1516,
    DARK_COFFIN = 0x1544,
    YU_JO_FRIENDSHIP = 0x167a,
    SPATIAL_COLLAPSE = 0x16df,
    DNA_TRANSPLANT = 0x171f,
    SIXTH_SENSE = 0x1739,
    TRIAGE = 0x1932,
    ELEMENTAL_ABSORBER = 0x1a19,
    MAUSOLEUM_OF_THE_EMPEROR = 0x1a67
};

extern char *Card_GetTypeName(int type);
extern char *Card_GetAttributeName(int attribute);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_ShowOpponentSelection(int player, int selection);
extern int Ov002_AskYesNo(int text);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern int Ov002_FindCopyByCardId(int a, unsigned int b);
extern int Ov002_CountMonsters(int player);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern int Ov002_AiHasSpellDiscardCandidate(int player);
extern int Ov002_AiGuessHandCardKind(int player, int handIndex);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

int Ov002_RunCardPromptRequest(int player, int effectId, int value) {
    char message[256];
    char format[256];
    int numbers[2];
    int count, i;
    switch (TURN.requestState) {
    case 0:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            switch (effectId) {
            case KURIBOH:
            case GILASAURUS:
            case 0x15dd:
                REQUEST.reply[0] = 1;
                break;
            case MAGIC_DRAIN:
                REQUEST.reply[0] = Ov002_AiHasSpellDiscardCandidate(player);
                break;
            case DARK_COFFIN:
                REQUEST.reply[0] = HAND_COUNT(player) == 0;
                break;
            case ORDEAL_OF_A_TRAVELER:
                REQUEST.reply[0] = Ov002_AiGuessHandCardKind(1 - player, value);
                break;
            case YU_JO_FRIENDSHIP:
                REQUEST.reply[0] = DUEL.players[player & 1].lifePoints <
                                   DUEL.players[(1 - player) & 1].lifePoints;
                break;
            case HORN_OF_HEAVEN:
                REQUEST.reply[0] = (TURN.turnPlayer != player &&
                                    Ov002_CountMonsters(player) > Ov002_CountMonsters(1 - player));
                break;
            case SOLEMN_JUDGMENT:
                REQUEST.reply[0] =
                        (TURN.turnPlayer != player && DUEL.players[player & 1].lifePoints < 3000);
                break;
            case TRIAGE:
                REQUEST.reply[0] = TURN.turnPlayer != player;
                break;
            default:
                REQUEST.reply[0] = 0;
                break;
            }
            return 1;
        }
        TURN.requestState++;
        return 0;
    case 1:
        switch (effectId) {
        case AXE_OF_DESPAIR:
            Ov002_ShowOpponentSelection(player, 0x1ac);
            break;
        case ULTIMATE_OFFERING:
        case DRAMATIC_RESCUE:
        case ELEMENTAL_ABSORBER:
        case 0x1a50:
        case MAUSOLEUM_OF_THE_EMPEROR:
            Ov002_ShowPrompt(player, MSG_NO_HAND_TARGET);
            break;
        case MAJOR_RIOT:
            if (value) {
                Ov002_ShowPrompt(player, MSG_NO_HAND_TARGET);
            } else {
                Ov002_ShowPrompt(player, 0xed);
            }
            break;
        case DNA_SURGERY:
            Ov002_ShowOpponentSelection(player, (int)Card_GetTypeName(value));
            break;
        case EFFECT_KEY_OPPONENT_CHOICE:
            Ov002_AskYesNo(0xe1);
            break;
        case MAGIC_DRAIN:
            Ov002_AskYesNo(0xb);
            break;
        case GILASAURUS:
            Ov002_AskYesNoAboutCard(0xe, Ov002_FindCopyByCardId(player, effectId));
            break;
        case ORDEAL_OF_A_TRAVELER: {
            int first = Ov002_GetEffectOptionMessage(effectId, 0);
            int second = Ov002_GetEffectOptionMessage(effectId, 1);
            int third = Ov002_GetEffectOptionMessage(effectId, 2);
            Ov002_AskFromFourOptions(0x104, first, second, third, 0, 15);
            break;
        }
        case DARK_COFFIN: {
            int first, second;
            int options = 0;
            if (HAND_COUNT(player) != 0) {
                options |= 1;
            }
            if (Ov002_CountMonsters(player) != 0) {
                options |= 2;
            }
            first = Ov002_GetEffectOptionMessage(effectId, 0);
            second = Ov002_GetEffectOptionMessage(effectId, 1);
            Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, first, second, 0, 0, options);
            break;
        }
        case 0x15dd:
            Ov002_AskYesNo(0x55);
            break;
        case PINEAPPLE_BLAST:
            Ov002_ShowPrompt(player, 0x7b);
            break;
        case YU_JO_FRIENDSHIP:
            Ov002_AskYesNo(0x12a);
            break;
        case BUBBLE_CRASH:
        case SPATIAL_COLLAPSE:
            Ov002_ShowPrompt(player, MSG_SEND_TO_GRAVE);
            break;
        case JADE_INSECT_WHISTLE:
            Ov002_ShowPrompt(player, MSG_NO_DECK_TARGET);
            break;
        case DNA_TRANSPLANT:
        case 0x197d:
        case 0x19c2:
            Ov002_ShowOpponentSelection(player, (int)Card_GetAttributeName(value));
            break;
        case SIXTH_SENSE:
            count = 0;
            for (i = 1; i <= 6; i++) {
                if (value & (1 << i)) {
                    numbers[count++] = i;
                }
            }
            Ov002_FormatDialogNumber(format, (const char *)0x129, numbers[0]);
            Ov002_FormatDialogNumber(message, format, numbers[1]);
            Ov002_ShowPrompt(player, (int)message);
            break;
        case 0x17c3:
            Ov002_AskYesNo(0x2f);
            break;
        case 0x1968:
            Ov002_ShowPrompt(player, 0x1f);
            break;
        case INFERNO_RECKLESS_SUMMON:
            if (value) {
                Ov002_ShowPrompt(player, 0x141);
            } else {
                Ov002_ShowPrompt(player, MSG_NO_SUMMON);
            }
            break;
        default:
            Ov002_AskYesNoAboutCard(0xfa, Ov002_FindCopyByCardId(player, effectId));
            break;
        }
        TURN.requestState++;
        return 0;
    default:
        REQUEST.reply[0] = TURN.dialogResult;
        return 1;
    }
}
