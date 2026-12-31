#include "../game/owner_info.h"
#include "../game/scene2d.h"

/* The European version swaps the console codes for French and German. */
int Save_GetConsoleLanguage(void) {
    struct OwnerInfo owner;

    OS_GetOwnerInfo(&owner);
    if (gSharedState.version == 2) {
        switch (owner.language) {
        case 2: return LANGUAGE_FRENCH;
        case 3: return LANGUAGE_GERMAN;
        case 4: return LANGUAGE_ITALIAN;
        case 5: return LANGUAGE_SPANISH;
        case 0: return LANGUAGE_JAPANESE;
        default: break;
        }
    } else {
        switch (owner.language) {
        case 0: return LANGUAGE_JAPANESE;
        default: break;
        }
    }
    return LANGUAGE_ENGLISH;
}
