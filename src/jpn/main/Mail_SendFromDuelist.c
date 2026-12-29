#include "../game/system_calls.h"
#include "../game/mail_tables.h"

void Mail_SendFromDuelist(int duelist) {
    MailTable table = gPersonMailIds;

    Mail_Add(table.mailIds[Duelist_GetPerson(duelist)], duelist);
}
