extern char *GetSystemWork(void);
extern char data_020b5998[];

char *MapMark_GetEntry(int idx) {
    (void)GetSystemWork();
    return data_020b5998 + (idx - 1) * 6;
}
