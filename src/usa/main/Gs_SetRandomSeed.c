extern int gGsRandomSeed;

void Gs_SetRandomSeed(int a0) {
    int r1;
    if (a0 != 0) {
        r1 = a0 & ~0x80000000;
    } else {
        r1 = 1;
    }
    gGsRandomSeed = r1;
}
