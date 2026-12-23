#include "../game/ov017_core.h"

typedef struct {
    u32 cards[SPIRITS + 1];
} SpiritCards;

/* The name of an entry. A spirit has the name of its card. */
char *Ov017_GetChoiceName(ChoiceList *list, int index) {
    switch (list->kind) {
    case CHOOSE_CLOTHES:
        return func_0202c06c(list->choices[index] + TEXT_CLOTHES);
    case CHOOSE_DISK:
        return func_0202c06c(list->choices[index] + TEXT_DISKS);
    case CHOOSE_SPIRIT: {
        char buffer[256];
        SpiritCards spirits = *(const SpiritCards *)gOv017_ListSpiritCards;
        int length;
        char *s;

        if (list->choices[index] == 0) {
            return func_0202c06c(TEXT_SPIRIT_EFFECTS);  /* "None" */
        }
        length = 0;
        strcpy(buffer, func_0202b0ac(spirits.cards[list->choices[index]]));
        if (data_02104e6c.language == LANGUAGE_GERMAN
            && spirits.cards[list->choices[index]] == CARD_JERRY_BEANS_MAN) {
            /* This name is too long: leave out the spaces. */
            if (buffer[0] != 0) {
                s = buffer;
                do {
                    if (*s != ' ') {
                        gOv017_ChoiceName[length++] = *s;
                    }
                } while (*++s != 0);
            }
            gOv017_ChoiceName[length] = 0;
        } else {
            strcpy(gOv017_ChoiceName, buffer);
        }
        return gOv017_ChoiceName;
    }
    case CHOOSE_TITLE:
        return func_0202c06c(list->choices[index] + TEXT_TITLES);
    }
    return 0;
}
