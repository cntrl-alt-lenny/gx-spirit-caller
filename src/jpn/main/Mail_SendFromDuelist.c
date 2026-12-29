#include "../game/mail_tables.h"

extern int Duelist_GetPerson(int duelist);
extern void Mail_Add(int id, int value);

void Mail_SendFromDuelist(int duelist) {
    MailTable table = gPersonMailIds;

    Mail_Add(table.mailIds[Duelist_GetPerson(duelist)], duelist);
}
