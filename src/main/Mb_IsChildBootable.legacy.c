extern char *gMbWork;
extern int Mb_IsValidChildId(unsigned int x);

int Mb_IsChildBootable(unsigned int x) {
    if (gMbWork && Mb_IsValidChildId(x)) {
        char *row = gMbWork + (x - 1) * 4;
        row = row + 0x1000;
        if (*(int *)(row + 0x4e8) == 7) return 1;
    }
    return 0;
}
