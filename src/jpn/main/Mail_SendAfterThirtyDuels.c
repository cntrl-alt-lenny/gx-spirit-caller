#include "../game/system_calls.h"
#include "../game/mail_tables.h"

void Mail_SendAfterThirtyDuels(int duelist) {
    MailTable table = gMailThirtyDuelsIds;

    Mail_Add(table.mailIds[Duelist_GetPerson(duelist)], duelist);
}
