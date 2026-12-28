extern char *gMbWork;
extern int Mb_IsValidChildId(unsigned int a);
extern void Mb_NotifyChildEvent(int child, int state, void *data);

void Mb_SetChildState(int child, int state, void *data) {
    if (Mb_IsValidChildId(child)) {
        char *row = gMbWork + (child - 1) * 4;
        row = row + 0x1000;
        *(int *)(row + 0x4e8) = state;
    }
    Mb_NotifyChildEvent(child, state, data);
}
