#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov002Effect *other);
extern int Ov002_CanActivateHandAgainstEffect(int player, int index, Ov002Effect *other);
extern int Ov002_IsChainReplyException(u16 *linkId, int replyId);

int Ov002_HasChainReply(Ov002Effect *link, int player, int applyFilter) {
    int restricted = 0;
    int hasException = 0;
    int scan, slot, replyId;
    unsigned int handIndex;

    if (link->category == 0 || link->category == 3) {
        if (player == link->player) {
            restricted = 1;
        }
    }
    if (restricted) {
        for (scan = 0; scan <= FIELD_SLOT; scan++) {
            switch (Ov002_GetSlotCardId(player, scan)) {
            case 0x1ae9:
            case 0x1aea:
            case MIRACULOUS_REBIRTH:
            case MYSTICAL_WIND_TYPHOON:
            case ACCUMULATED_FORTUNE:
                hasException = 1;
                break;
            }
        }
        for (handIndex = 0; handIndex < DUEL.players[player & 1].handCount; handIndex++) {
            switch (DUEL.players[player & 1].hand[handIndex].id) {
            case MIRACULOUS_REBIRTH:
            case MYSTICAL_WIND_TYPHOON:
            case ACCUMULATED_FORTUNE:
                hasException = 1;
                break;
            }
        }
    }
    for (scan = 0; scan < 2; scan++) {
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            replyId = Ov002_GetSlotCardId(scan, slot);
            if (replyId && Ov002_CanActivateSlotAgainstEffect(player, scan, slot, link)) {
                if (!applyFilter || !restricted || hasException ||
                        Ov002_IsChainReplyException((u16 *)link, replyId)) {
                    return 1;
                }
            }
        }
    }
    for (handIndex = 0; handIndex < DUEL.players[player & 1].handCount; handIndex++) {
        replyId = DUEL.players[player & 1].hand[handIndex].id;
        if (Ov002_CanActivateHandAgainstEffect(player, handIndex, link)) {
            if (!applyFilter || !restricted || hasException ||
                    Ov002_IsChainReplyException((u16 *)link, replyId)) {
                return 1;
            }
        }
    }
    return 0;
}
