/* Map numbers start at 102, the corresponding place indices start at 1. */
int MapPlace_GetBitMask(int number) {
    return 1 << (number - 102);
}
