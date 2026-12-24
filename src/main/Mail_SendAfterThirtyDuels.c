typedef struct {
    unsigned short s[87];
} Tbl_0200a204;

extern char data_020b485a[];
extern int Duelist_GetPerson(int a);
extern void Mail_Add(int a, int b);

void Mail_SendAfterThirtyDuels(int a0) {
    Tbl_0200a204 t = *(Tbl_0200a204 *)data_020b485a;

    Mail_Add(t.s[Duelist_GetPerson(a0)], a0);
}
