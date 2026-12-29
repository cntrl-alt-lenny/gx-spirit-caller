#include "../game/system_calls.h"
#include "../game/mail_tables.h"

void Mail_SendSpecial(int index) {
    SpecialMailTable ids = gSpecialMailIds;
    SpecialMailTable values = gSpecialMailDuelists;

    Mail_Add(ids.entries[index], values.entries[index]);
}
