/* Scene_GetDefaultBgVariant: always 1. Mode 2 looks at the index, but the answer for 7 is the same. The
 * compiler keeps that comparison only because it is a switch. */
int Scene_GetDefaultBgVariant(int place, int area) {
    int allowed = 1;

    switch (place) {
    case 2:
        switch (area) {
        case 7:
            allowed = 1;
            break;
        }
        break;
    }
    return allowed;
}
