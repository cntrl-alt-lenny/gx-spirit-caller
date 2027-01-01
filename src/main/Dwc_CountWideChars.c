/* The length of a text with two bytes per character, without the closing 0. */

#include "game/dwc_session.h"

int Dwc_CountWideChars(unsigned short *arr) {
    int i;

    for (i = 0; arr[i] != 0; i++)
        ;
    return i;
}
