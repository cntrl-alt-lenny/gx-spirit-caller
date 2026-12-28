typedef struct {
    unsigned short mailIds[87];
} MailTable;

extern char gPersonMailIds[];
extern int Duelist_GetPerson(int duelist);
extern void Mail_Add(int id, int value);

void Mail_SendFromDuelist(int duelist) {
    MailTable table = *(MailTable *)gPersonMailIds;

    Mail_Add(table.mailIds[Duelist_GetPerson(duelist)], duelist);
}
