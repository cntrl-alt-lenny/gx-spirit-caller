#include "../game/ov006_core.h"

/* Each view addresses one list from the store base plus its row displacement.
 * Direct indexing moves the field offsets out of the loop and loses two words. */
#define OFFSET(member) ((u32)((CardStore *)0)->member)
typedef struct {
    char pad0000[OFFSET(kindCounts)];
    u16 counts[KINDS];
} KindCounts;

typedef struct {
    char pad0000[OFFSET(sections)];
    short sections[MAX_SECTIONS];
    char padc6de[(LISTS - 1) * sizeof(short[MAX_SECTIONS])];
    short copySections[MAX_SECTIONS];
} SectionStarts;
/* &starts->sections[section] and &starts->copySections[section], added up in the other order. */
#define SECTION_START(starts, section) \
    ((short *)((char *)(starts) + (section) * 2 + OFFSET(sections)))
#define COPY_SECTION_START(starts, section) \
    ((short *)((char *)(starts) + (section) * 2 + OFFSET(copySections)))

/* Finds the first card of each section, writes the entries for the single copies and counts the
 * kinds of cards, all for a list that is already sorted. */
int Ov006_IndexSections(CardStore *store, int list) {
    CardEntry *copies;
    int count;
    int copy;
    int i;
    int j;
    int section;
    int kind;
    CardEntry *entry;
    KindCounts *kinds;
    SectionStarts *starts;

    switch (list) {
    case LIST_TRUNK:
        entry = store->trunkShown;
        copies = 0;
        break;
    case LIST_DECK:
        copies = store->deckCopies;
        entry = store->deckShown;
        break;
    case LIST_SIDE:
        copies = store->sideCopies;
        entry = store->sideShown;
        break;
    case LIST_FUSION:
        copies = store->fusionCopies;
        entry = store->fusionShown;
        break;
    case LIST_RELATED:
        copies = store->relatedCopies;
        entry = store->relatedShown;
        break;
    }

    kinds = (KindCounts *)((char *)store + list * sizeof(store->kindCounts[0]));
    count = store->shownCounts[list];
    copy = 0;
    for (i = 0; i < KINDS; i++) {
        kinds->counts[i] = 0;
    }
    starts = (SectionStarts *)((char *)store + list * sizeof(store->sections[0]));
    for (i = 0; i < MAX_SECTIONS; i++) {
        starts->sections[i] = -1;
        starts->copySections[i] = -1;
    }
    if (gOv006_SortOrders[list] == SORT_NAME && gSave.language == LANGUAGE_JAPANESE) {
        Ov006_LoadReadings(store);
    }

    for (i = 0; i < count; i++, entry++) {
        section = -1;
        switch (gOv006_SortOrders[list]) {
        case SORT_NAME:
            if (gSave.language == LANGUAGE_JAPANESE) {
                u8 *reading = (u8 *)Ov006_GetReading(store, entry->id);

                /* Goes past "$R...(" and the opening quotation mark, 0x8177 in Shift-JIS. */
                while (*(volatile u8 *)reading) {
                    if (reading[0] == '$' && reading[1] == 'R') {
                        reading += 2;
                        while (*reading != '(') {
                            reading += 2;
                        }
                        reading++;
                    } else if (reading[0] == 0x81 && reading[1] == 0x77) {
                        reading += 2;
                    } else {
                        break;
                    }
                }
                section = Ov006_GetLetterSection(store, (u16)(reading[1] | (*reading << 8)));
            } else {
                section = Ov006_GetLetterSection(store, *(u8 *)Card_GetName(entry->id));
            }
            break;
        case SORT_FRAME:
            section = Card_GetFrame(entry->id);
            break;
        case SORT_ATTACK:
            if ((u32)(Card_GetFrame(entry->id) - FRAME_SPELL) > 1) {
                section = Ov006_GetPointsSection(store, (short)Card_GetAttackOrUnknown(entry->id));
            }
            break;
        case SORT_DEFENCE:
            if ((u32)(Card_GetFrame(entry->id) - FRAME_SPELL) > 1) {
                section = Ov006_GetPointsSection(store, (short)Card_GetDefenceOrUnknown(entry->id));
            }
            break;
        case SORT_LEVEL:
            section = Card_GetLevel(entry->id);
            break;
        case SORT_ATTRIBUTE:
            section = Card_GetAttribute(entry->id);
            break;
        case SORT_TYPE:
            section = Card_GetType(entry->id);
            break;
        case SORT_ICON:
            section = Card_GetFrame(entry->id);
            kind = Card_GetIcon(entry->id);
            if (section == FRAME_SPELL) {
                section = gOv006_SpellSections[kind];
            } else if (section == FRAME_TRAP) {
                section = gOv006_TrapSections[kind];
            } else {
                section = -1;
            }
            break;
        case SORT_LIMIT:
            section = Card_GetDeckLimit(entry->id);
            break;
        case SORT_NEW:
            section = Card_IsNew(entry->id) != 0;
            break;
        }
        if (store->onlySeen != 0 && Card_WasObtained(entry->id) == 0) {
            if (gOv006_SortOrders[list] != SORT_NAME && gOv006_SortOrders[list] != SORT_FRAME) {
                section = -1;
            }
        }
        if (section >= 0) {
            if (*SECTION_START(starts, section) < 0) {
                *SECTION_START(starts, section) = i;
                *COPY_SECTION_START(starts, section) = copy;
            }
        }

        if (list == LIST_TRUNK) {
            copy += entry->amount;
        } else {
            for (j = 0; j < entry->amount; j++) {
                CardEntry *to = &copies[copy];

                to->id = entry->id;
                to->amount = 1;
                copy++;
            }
        }

        section = Card_GetFrame(entry->id);
        kind = -1;
        switch (section) {
        case FRAME_NORMAL:
            kind = KIND_NORMAL;
            break;
        case FRAME_EFFECT:
            kind = KIND_EFFECT;
            break;
        case FRAME_RITUAL:
            kind = KIND_RITUAL;
            break;
        case FRAME_FUSION:
            kind = KIND_FUSION;
            break;
        case FRAME_SPELL:
            kind = KIND_SPELL;
            break;
        case FRAME_TRAP:
            kind = KIND_TRAP;
            break;
        }
        if (kind >= 0) {
            kinds->counts[kind] += entry->amount;
        }
        section = Card_GetLevel(entry->id);
        kind = -1;
        if (section >= 7) {
            kind = KIND_LEVEL_7_UP;
        } else if (section >= 5) {
            kind = KIND_LEVEL_5_AND_6;
        } else if (section >= 1) {
            kind = KIND_LEVEL_1_TO_4;
        }
        if (kind >= 0) {
            kinds->counts[kind] += entry->amount;
        }
    }
    if (gOv006_SortOrders[list] == SORT_NAME && gSave.language == LANGUAGE_JAPANESE) {
        Ov006_FreeReadings(store);
    }
    store->copyCounts[list] = copy;
    return 1;
}
