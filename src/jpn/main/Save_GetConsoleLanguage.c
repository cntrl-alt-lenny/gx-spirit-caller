#include "../game/scene2d.h"

/* The European version swaps the console codes for French and German. */
extern void OS_GetOwnerInfo(void *out);

int Save_GetConsoleLanguage(void) {
    unsigned char owner[0x50];

    OS_GetOwnerInfo(owner);
    if (gSharedState.version == 2) {
        switch (owner[0]) {
        case 2: return LANGUAGE_FRENCH;
        case 3: return LANGUAGE_GERMAN;
        case 4: return LANGUAGE_ITALIAN;
        case 5: return LANGUAGE_SPANISH;
        case 0: return LANGUAGE_JAPANESE;
        default: goto english;
        }
    }

    switch (owner[0]) {
    case 0: return LANGUAGE_JAPANESE;
    default: goto english;
    }

english:
    return LANGUAGE_ENGLISH;
}
