#include "game/mail_tables.h"
#include "game/system_calls.h"

void Mail_CheckThirtyDuels(int duelist) {
    int drawn, won, lost;

    GetSystemWork();
    drawn = Duelist_GetRecord(duelist, RESULT_DRAWN);
    won = Duelist_GetRecord(duelist, RESULT_WON);
    lost = Duelist_GetRecord(duelist, RESULT_LOST);
    if (drawn + (won + lost) == 30) {
        Mail_SendAfterThirtyDuels(duelist);
    }
}
