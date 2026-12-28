#include "../game/ov002_list_view.h"

extern int Ov002_GetDisplayedListCardId(Ov002ListView *dialog, int index);
extern void Ov002_MergeSortCardList(Ov002ListView *list, int lo, int hi);
extern unsigned short Card_GetSortOrder(int id);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_GetFrame(int id);
extern int Card_IsMonster(int id);
extern void Task_InvokeLocked(void *block);
extern void *Task_PostLocked(int size, int alignment, int group);
extern void Ov002_DrawDialogChoice(Ov002ListView *dialog, int index);
extern void Ov002_DrawListCardDetails(Ov002ListView *list);

void Ov002_SortCardList(Ov002ListView *list, int mode) {
    int i, id, value;

    list->sort = mode;
    switch (-list->mode) {
    case 0x4b:
    case DIALOG_DECLARE_NON_FUSION:
    case DIALOG_DECLARE_MONSTER:
        if (mode == SORT_LIST_ORDER) {
            mode = SORT_NAME;
        }
        list->entries = list->cardIds;
    }
    switch (mode) {
    case SORT_LIST_ORDER:
        for (i = 0; i < list->count; i++) {
            list->entries[i].key = list->entries[i].word;
        }
        break;
    case SORT_NAME:
        for (i = 0; i < list->count; i++) {
            list->entries[i].key =
                    Card_GetSortOrder(Ov002_GetDisplayedListCardId((Ov002ListView *)list, i));
        }
        break;
    case SORT_ATTACK:
        for (i = 0; i < list->count; i++) {
            id = Ov002_GetDisplayedListCardId((Ov002ListView *)list, i);
            value = Card_GetAttack(id);
            list->entries[i].key = 0xffff - value - Card_IsMonster(id);
        }
        break;
    case SORT_DEFENCE:
        for (i = 0; i < list->count; i++) {
            id = Ov002_GetDisplayedListCardId((Ov002ListView *)list, i);
            value = Card_GetDefence(id);
            list->entries[i].key = 0xffff - value - Card_IsMonster(id);
        }
        break;
    case SORT_LEVEL:
        for (i = 0; i < list->count; i++) {
            list->entries[i].key = 0xffff -
                    Card_GetLevel(Ov002_GetDisplayedListCardId((Ov002ListView *)list, i));
        }
        break;
    case SORT_FRAME:
        for (i = 0; i < list->count; i++) {
            list->entries[i].key = Card_GetFrame(Ov002_GetDisplayedListCardId((Ov002ListView *)list,
                    i));
        }
        break;
    case SORT_ATTRIBUTE:
        for (i = 0; i < list->count; i++) {
            list->entries[i].key =
                    Card_GetAttribute(Ov002_GetDisplayedListCardId((Ov002ListView *)list, i));
        }
        break;
    case SORT_TYPE:
        for (i = 0; i < list->count; i++) {
            id = Ov002_GetDisplayedListCardId((Ov002ListView *)list, i);
            value = Card_GetType(id);
            list->entries[i].key = (value << 4) + Card_GetIcon(id);
        }
        break;
    }
    list->scratch = Task_PostLocked(((list->count / 2 + 1) * 4), 4, 0);
    Ov002_MergeSortCardList((Ov002ListView *)list, 0, list->count - 1);
    for (i = 0; i < list->count; i++) {
        list->entries[i].word = (unsigned short)list->entries[i].word;
    }
    Task_InvokeLocked(list->scratch);
    switch (-list->mode) {
    case 0x4b:
    case DIALOG_DECLARE_NON_FUSION:
    case DIALOG_DECLARE_MONSTER:
        list->entries = 0;
        break;
    }
    list->scroll = 0;
    list->index = 0;
    Ov002_DrawDialogChoice(list, 0);
    list->slider.top = list->scroll;
    Ov002_DrawListCardDetails(list);
}
