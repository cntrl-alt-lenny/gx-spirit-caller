/* Reset on error. Return immediately when WH_StateInEndParent reports nonzero. */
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
extern int  WH_StateInEndParent(void);
extern void Wh_Reset(void);

void Wh_OnParentPacketsEnded(WhAnswer *answer) {
    if (answer->error != 0) {
        Wh_SetError(answer->error);
        Wh_Reset();
        return;
    }
    if (WH_StateInEndParent() != 0) return;
    if (gWhConnectToFirst.log != 0) {
        gWhConnectToFirst.log(gWhEndParentFailedLog);
    }
    Wh_Reset();
}
