#include "game/shared_work.h"
#include "game/console_settings.h"
#include "../game/system_start.h"
#include "../game/system_values.h"
#include "../game/tick_count.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

#define REG_VCOUNT (*(u16 *)0x04000006)
#define REG_KEYINPUT (*(u16 *)0x04000130)
#define REG_GXSTAT (*(u32 *)0x04000600)
#define EXTRA_KEYS (*(u16 *)0x027fffa8) /* the keys that the other processor reads */

#define SHARED_WORK ((SharedWork *)0x027ffc00)

/* Collect and combine timer, display, console and input values into eight seed words. */
void OS_GetLowEntropyData(u32 *out) {
    SharedWork *work = SHARED_WORK;
    ConsoleSettings *settings = (ConsoleSettings *)((u8 *)work + (int)&((SharedWork *)0)->settings);
    u8 *macAddress = settings->macAddress;
    u16 line = REG_VCOUNT;

    out[0] = Os_ReadTimerZero() | ((u32)line << 16);
    /* The timer interrupt counts up gOsTickOverflows. */
    out[1] = ((u32)*(u16 *)(macAddress + 4) << 16) ^ (u32)gOsTickOverflows;
    out[2] = work->frameCount ^ ((u32)(gOsTickOverflows >> 32) ^ *(u32 *)macAddress);
    out[2] ^= REG_GXSTAT;
    out[3] = work->rtcReply[0];
    out[4] = work->rtcReply[1];
    out[5] = work->unk390 ^ ((u32)work->unk394 << 16);
    out[6] = ((u32)work->touch[0] << 16) | work->touch[1];
    out[7] = REG_KEYINPUT | EXTRA_KEYS | ((u32)work->unk398 << 16);
}
