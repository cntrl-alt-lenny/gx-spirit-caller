/* An error or a zero result from WH_StateInStartChild leads to state 9. */
#include "../game/wh_messages.h"

typedef void (*WhLogFunc)(void *message);

typedef struct {
    char            _pad[0x38];
    WhLogFunc       log;         /* +0x38 */
} WhLogSettings;

typedef struct {
    char              _pad0[0x2];
    unsigned short    error;     /* +0x2 */
} WhAnswer;

extern WhLogSettings gWhConnectToFirst;
extern void Wh_SetError(unsigned int error);
extern int  WH_StateInStartChild(void);
extern void Wh_SetState(int x);

void WH_StateOutSetChildWEPKey(WhAnswer *answer) {
    if (answer->error != 0) {
        Wh_SetError(answer->error);
        Wh_SetState(9);
        return;
    }
    if (WH_StateInStartChild() != 0) return;
    if (gWhConnectToFirst.log != 0) {
        gWhConnectToFirst.log(gWhWepKeyStartChildFailedLog);
    }
    Wh_SetState(9);
}
