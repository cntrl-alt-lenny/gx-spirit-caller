#include "../game/power.h"

typedef unsigned short u16;

extern void PMi_CallCallbackAndUnlock(int result);

/* Gets every message about power from the other processor. For an answer that carries a value, the
 * value is stored and the result is 0; for the others the low byte is the result. An error gives
 * 2. */
void PMi_CommonCallback(int unused, unsigned int word, int error) {
    u16 command;
    u16 result;

    if (error != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    command = (word & 0x7f00) >> 8;
    result = word & 0xff;
    if (command >= PM_REGISTER_ANSWER && command <= PM_REGISTER_ANSWER + 4) {
        int index = command - PM_REGISTER_ANSWER;

        result = (u16)(result & 0xff);
        if (gPMi_RegisterReadRequests[index].value != 0) {
            *gPMi_RegisterReadRequests[index].value = result;
        }
        gPMi_RegisterReadRequests[index].ready = 1;
        result = 0;
    } else if (command == PM_SLEEP_START) {
        gPMi_SleepStartReceived = 1;
    } else if (command == 0x62) {
        gPMi_Command62Received = 1;
    } else if (command == PM_GET_LED_PATTERN) {
        if (gPmiWork.ledPattern != 0) {
            *gPmiWork.ledPattern = result;
        }
        result = 0;
    }
    PMi_CallCallbackAndUnlock(result);
}
