extern void Card_ReadGenres(void *, unsigned int *);

int Card_HasGenre(void *arg0, int arg1) {
    unsigned int local[2];
    int idx;
    Card_ReadGenres(arg0, local);
    idx = arg1 / 32;
    return (local[idx] >> (arg1 & 0x1f)) & 1;
}
