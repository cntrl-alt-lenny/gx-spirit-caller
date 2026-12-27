typedef struct {
    unsigned short mailIds[87];
} MailTable;

extern char data_020b485a[];
extern int Duelist_GetPerson(int duelist);
extern void Mail_Add(int id, int value);

void Mail_SendAfterThirtyDuels(int duelist) {
    MailTable table = *(MailTable *)data_020b485a;

    Mail_Add(table.mailIds[Duelist_GetPerson(duelist)], duelist);
}
