/* func_02018ae0: always 1. Mode 2 looks at the index, but the answer for 7 is the same. The
 * compiler keeps that comparison only because it is a switch. */
int func_02018ae0(int mode, int index) {
    int allowed = 1;

    switch (mode) {
    case 2:
        switch (index) {
        case 7:
            allowed = 1;
            break;
        }
        break;
    }
    return allowed;
}
