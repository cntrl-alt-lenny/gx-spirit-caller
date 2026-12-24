extern char *GetSystemWork(void);
typedef struct { unsigned char ids[38]; } IdList;
extern const IdList data_020b5a66;
extern int PlayerTitle_IsUnlocked(int n);
extern void PlayerTitle_Unlock(int n);
extern int Duelist_GetForPerson(int a);
extern int Duelist_GetRecord(int a0, int a1);

void PlayerTitle_CheckDuelists(int id) {
    IdList buf;
    unsigned int i;
    GetSystemWork();
    buf = data_020b5a66;
    if (PlayerTitle_IsUnlocked(0x18) != 0) return;
    {
        int kind = 0;
        unsigned char *p = buf.ids;
        for (i = 0; i < sizeof(buf.ids); i++, p++) {
            if (Duelist_GetRecord(Duelist_GetForPerson(*p), kind) == 0) return;
        }
    }
    PlayerTitle_Unlock(0x18);
}
