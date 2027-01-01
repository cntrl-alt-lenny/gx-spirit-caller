/* Notes where in video memory an image lies; `idx` picks one of the addresses kept for it. */

void G2d_SetImageAddress(int *base, int idx, int value) {
    base[idx] = value;
}
