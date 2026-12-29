#include "../game/ov019_core.h"

/* Fills the list with everybody the player has a result with. */
void Ov019_CollectDuelists(DuelistList *list) {
    int count = 0;
    int i;
    int duelist;
    int met;
    ListEntry *entry = list->entries;

    for (i = 1; i < DUELIST_NUMBERS; i++) {
        /* The number that belongs to this part of the story; the same as in Ov019_GetPortrait. */
        duelist = i;
        switch (i) {
        case DUELIST_SYRUS:
            if ((u32)gSave.system.chapter >= 0x24) {
                duelist = DUELIST_SYRUS_2;
            }
            break;
        case DUELIST_CHUMLEY:
            if ((u32)gSave.system.chapter >= 0x29) {
                duelist = DUELIST_CHUMLEY_2;
            }
            break;
        case DUELIST_CHAZZ:
            if ((u32)gSave.system.chapter > 0x17) {
                duelist = DUELIST_CHAZZ_2;
            } else if ((u32)gSave.system.chapter == 0x17 && gSave.system.part >= 4) {
                duelist = DUELIST_CHAZZ_2;
            }
            break;
        case DUELIST_ZANE:
            if ((u32)gSave.system.chapter > 0x2b) {
                duelist = DUELIST_DARK_ZANE;
            } else if ((u32)gSave.system.chapter == 0x2b && gSave.system.part >= 3) {
                duelist = DUELIST_DARK_ZANE;
            }
            break;
        case DUELIST_BLAIR:
            duelist = DUELIST_BLAIR_2;
            break;
        }
        met = 0;
        met += Duelist_GetRecord(duelist, RECORD_WINS);
        met += Duelist_GetRecord(duelist, RECORD_LOSSES);
        met += Duelist_GetRecord(duelist, RECORD_DRAWS);
        met = met > 0;
        if (Ov019_CanListDuelist(list, duelist, count + 1) && met) {
            entry->duelist = duelist;
            entry->showPlace = Duelist_IsPlaceVisible(duelist);
            entry->place = Duelist_GetRecordedArea(i);
            entry++;
            count++;
        }
    }
    list->count = count;
}
