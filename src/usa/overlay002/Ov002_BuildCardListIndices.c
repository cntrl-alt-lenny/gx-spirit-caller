#include "../game/card_tables.h"

#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"

extern void Memory_FreeBlock(void *block);
extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern unsigned int Card_GetId(int index);
extern int Card_WasObtained(int id);
extern int Card_HasMark1(int card);
extern int Card_IsMonster(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int Ov002_GetCardListCount(void);

void Ov002_BuildCardListIndices(Ov002Dialog *dialog) {
    int j;
    /* The count is unsigned for allocation, but the loop uses a signed comparison. */
    unsigned int count;
    int written;
    unsigned int cardId;
    int i;

    if (dialog->entries != 0) {
        Memory_FreeBlock(dialog->entries);
        dialog->entries = 0;
    }
    if (dialog->cardIds != 0) {
        Memory_FreeBlock(dialog->cardIds);
        dialog->cardIds = 0;
    }
    switch (-dialog->mode) {
    case LIST_DECLARE:
    case DIALOG_DECLARE_NON_FUSION:
    case DIALOG_DECLARE_MONSTER:
        count = gCardTableLength;
        dialog->cardIds = Memory_AllocForGroup((count * 4), 4, 0);
        break;
    default:
        dialog->entries = Memory_AllocForGroup((Ov002_GetCardListCount() * 4), 4, 0);
        for (j = 0; j < Ov002_GetCardListCount(); j++) {
            dialog->entries[j] = j;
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
                dialog->cardIds[written++] = cardId;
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
                dialog->cardIds[written++] = cardId;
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
                dialog->cardIds[written++] = cardId;
            }
        }
        break;
    }
    }
    CARD_LIST.count = written;
}
