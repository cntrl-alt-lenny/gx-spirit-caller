typedef struct {
    unsigned short mailIds[87];
} MailTable;

extern char gMailThirtyDuelsIds[];
extern int Duelist_GetPerson(int duelist);
extern void Mail_Add(int id, int value);

void Mail_SendAfterThirtyDuels(int duelist) {
    MailTable table = *(MailTable *)gMailThirtyDuelsIds;

    Mail_Add(table.mailIds[Duelist_GetPerson(duelist)], duelist);
}
