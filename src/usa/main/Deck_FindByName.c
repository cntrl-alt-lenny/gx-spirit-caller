/* Deck_FindByName: search-and-return-index. For i in [0, 0x91),
 * call f2(p, f1(i)); if it returns zero, return i. Else return 0
 * after exhausting.
 */

#include <runtime/string_compare.h>

extern char *Deck_GetName(int i);

int Deck_FindByName(void *p) {
    unsigned int i;
    for (i = 0; i < 0x91u; i++) {
        if (strcmp(p, Deck_GetName(i)) == 0) return i;
    }
    return 0;
}
