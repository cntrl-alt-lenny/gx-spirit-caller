/* SND_SetupAlarm: StyleA -> r=helper2(a0,a3,a4); helper(18,a0,a1,a2,r). */
#include <nitro/snd.h>

extern int SNDi_SetAlarmHandler(int a, int b, int c);
void SND_SetupAlarm(int a0, int a1, int a2, int a3, int a4) {
    int r = SNDi_SetAlarmHandler(a0, a3, a4);
    PushCommand_impl(18, a0, a1, a2, r);
}
