#include "../game/card_tables.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"

#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"

extern int Card_HasMark1(int card);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);

void Ov002_BuildCardListIndices(Ov002Dialog *dialog) {
    int j;
    /* The count is unsigned for allocation, but the loop uses a signed comparison. */
    unsigned int count;
    int written;
    unsigned int cardId;
    int i;

    if (dialog->list.entries != 0) {
        Memory_FreeBlock(dialog->list.entries);
        dialog->list.entries = 0;
    }
    if (dialog->list.cardIds != 0) {
        Memory_FreeBlock(dialog->list.cardIds);
        dialog->list.cardIds = 0;
    }
    switch (-dialog->mode) {
    case LIST_DECLARE:
    case DIALOG_DECLARE_NON_FUSION:
    case DIALOG_DECLARE_MONSTER:
        count = gCardTableLength;
        dialog->list.cardIds = Memory_AllocForGroup((count * 4), 4, 0);
        break;
    default:
        dialog->list.entries = Memory_AllocForGroup((Ov002_GetCardListCount() * 4), 4, 0);
        for (j = 0; j < Ov002_GetCardListCount(); j++) {
            dialog->list.entries[j].word = j;
        }
        return;
    }
    written = 0;
    switch (-dialog->mode) {
    case LIST_DECLARE: {
        int i;
        unsigned int cardId;
        for (i = 1; i < (int)count; i++) {
            cardId = Card_GetId(i);
            if (Card_IsToken(cardId) == 0 && (Card_WasObtained(cardId) != 0 ||
                    Card_HasMark1(cardId) != 0)) {
                dialog->list.cardIds[written++].word = cardId;
            }
        }
        break;
    }
    case DIALOG_DECLARE_NON_FUSION: {
        int i;
        unsigned int cardId;
        for (i = 1; i < (int)count; i++) {
            cardId = Card_GetId(i);
            if (Card_IsToken(cardId) == 0 && Card_IsFusion(cardId) == 0 &&
                    (Card_WasObtained(cardId) != 0 || Card_HasMark1(cardId) != 0)) {
                dialog->list.cardIds[written++].word = cardId;
            }
        }
        break;
    }
    case DIALOG_DECLARE_MONSTER: {
        int i;
        unsigned int cardId;
        for (i = 1; i < (int)count; i++) {
            cardId = Card_GetId(i);
            if (Card_IsMonster(cardId) != 0 && Card_IsToken(cardId) == 0 &&
                    Card_IsFusion(cardId) == 0 && (Card_WasObtained(cardId) != 0 ||
                    Card_HasMark1(cardId) != 0)) {
                dialog->list.cardIds[written++].word = cardId;
            }
        }
        break;
    }
    }
    CARD_LIST.count = written;
}
