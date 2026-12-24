typedef struct {
    unsigned short s[87];
} Tbl_0200a19c;

extern char data_020b46b8[];
extern int Duelist_GetPerson(int a);
extern void Mail_Add(int a, int b);

void Mail_SendFromDuelist(int a0) {
    Tbl_0200a19c t = *(Tbl_0200a19c *)data_020b46b8;

    Mail_Add(t.s[Duelist_GetPerson(a0)], a0);
}
