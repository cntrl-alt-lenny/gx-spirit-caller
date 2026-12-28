typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

#define REG_VCOUNT (*(u16 *)0x04000006)
#define REG_KEYINPUT (*(u16 *)0x04000130)
#define REG_GXSTAT (*(u32 *)0x04000600)
#define EXTRA_KEYS (*(u16 *)0x027fffa8) /* the keys that the other processor reads */

typedef struct {
    u8 unk00[0x74];
    u8 macAddress[6];
    u16 unk7a;
} ConsoleSettings;

/* The memory that both processors share, as far as this file reads it. */
typedef struct {
    u8 unk000[0x3c];
    u32 frameCount;           /* 0x03c */
    u8 unk040[0x40];
    ConsoleSettings settings; /* 0x080 */
    u8 unk0fc[0xec];
    u32 rtcReply[2];          /* 0x1e8: the clock's replies, see RtcCommonCallback */
    u8 unk1f0[0x1a0];
    u32 unk390;
    u16 unk394;
    u16 unk396;
    u16 unk398;
    u8 unk39a[0x10];
    u16 touch[2];             /* 0x3aa: as TPi_TpCallback reads it */
} SharedWork;

#define SHARED_WORK ((SharedWork *)0x027ffc00)

extern volatile u64 gOsTickOverflows; /* the timer interrupt counts it up */
extern unsigned int Os_ReadTimerZero(void);

/* Fills out, 8 words, with values that differ from moment to moment and from console to console:
 * a seed for random numbers. */
void OS_GetLowEntropyData(u32 *out) {
    SharedWork *work = SHARED_WORK;
    ConsoleSettings *settings = (ConsoleSettings *)((u8 *)work + 0x80);
    u8 *macAddress = settings->macAddress;
    u16 line = REG_VCOUNT;

    out[0] = Os_ReadTimerZero() | ((u32)line << 16);
    out[1] = ((u32)*(u16 *)(macAddress + 4) << 16) ^ (u32)gOsTickOverflows;
    out[2] = work->frameCount ^ ((u32)(gOsTickOverflows >> 32) ^ *(u32 *)macAddress);
    out[2] ^= REG_GXSTAT;
    out[3] = work->rtcReply[0];
    out[4] = work->rtcReply[1];
    out[5] = work->unk390 ^ ((u32)work->unk394 << 16);
    out[6] = ((u32)work->touch[0] << 16) | work->touch[1];
    out[7] = REG_KEYINPUT | EXTRA_KEYS | ((u32)work->unk398 << 16);
}
