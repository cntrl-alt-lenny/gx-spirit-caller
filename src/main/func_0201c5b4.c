extern char *GetSystemWork(void);
typedef struct { unsigned char ids[38]; } IdList;
extern const IdList data_020b5a66;
extern int func_020097a4(int n);
extern void PlayerTitle_Unlock(int n);
extern int func_0201934c(int a);
extern int Duelist_GetRecord(int a0, int a1);

void func_0201c5b4(int id) {
    IdList buf;
    unsigned int i;
    GetSystemWork();
    buf = data_020b5a66;
    if (func_020097a4(0x18) != 0) return;
    {
        int kind = 0;
        unsigned char *p = buf.ids;
        for (i = 0; i < sizeof(buf.ids); i++, p++) {
            if (Duelist_GetRecord(func_0201934c(*p), kind) == 0) return;
        }
    }
    PlayerTitle_Unlock(0x18);
}
