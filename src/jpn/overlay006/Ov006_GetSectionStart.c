#include "../game/ov006_core.h"

/* The first card of a section, or -1. The sections depend on the sort order. */
short Ov006_GetSectionStart(CardStore *store, int list, int section, int copies) {
    if (copies != 0 && list != LIST_TRUNK) {
        return store->copySections[list][section];
    }
    return store->sections[list][section];
}
