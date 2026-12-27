extern char *GetSystemWork(void);
extern char data_020b5a8c[];

char *MapMark_GetEntry(int idx) {
    (void)GetSystemWork();
    return data_020b5a8c + (idx - 1) * 6;
}
