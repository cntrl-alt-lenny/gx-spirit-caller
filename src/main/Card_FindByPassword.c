extern char data_020c6a88[];
extern int gCardTableLength;
extern int *File_Load(void *a, int b, int c);
extern int Card_GetId(int i);
extern void Task_InvokeLocked(void *p);

int Card_FindByPassword(int key) {
    int r = -1;
    int *tab;
    int i;
    if (key == 0) {
        return r;
    }
    tab = File_Load(data_020c6a88, 4, 0);
    for (i = 1; i < gCardTableLength; i++) {
        if (key == tab[i]) {
            r = Card_GetId(i);
            break;
        }
    }
    if (tab != 0) {
        Task_InvokeLocked(tab);
    }
    return r;
}
