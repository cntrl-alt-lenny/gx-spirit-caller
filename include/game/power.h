/* game/power.h: requests to the other processor about power (PM_..., PMi_...).
 *
 * From our own matched code; the names are ours. Only one request runs at a time: PMi_Lock takes
 * the state, PMi_CommonCallback gets the answer and frees it. */
#ifndef GAME_POWER_H_
#define GAME_POWER_H_

/* `out` is what the caller gave with the callback; PMi_DummyCallback stores the result there. */
typedef void (*PowerCallback)(int result, int *out);

typedef struct {
    int busy;
    PowerCallback callback; /* 0x04 */
    int *out;               /* 0x08 */
    int *ledPattern;        /* 0x0c: where the answer to PM_GET_LED_PATTERN goes */
} PowerWork;                /* 0x10 bytes */

typedef struct {
    unsigned short ready;
    unsigned short *value; /* 0x04: where the answer goes */
} PowerRegisterRead;       /* 8 bytes */

/* A message is one word (FIRST and LAST) or two. The command is in the first, from bit 8; in a
 * reply it is bits 8 to 14. */
#define PM_WORD_FIRST 0x02000000
#define PM_WORD_LAST 0x01000000
#define PM_WORD_SECOND 0x00010000
#define PM_COMMAND(command) ((command) << 8)

#define PM_SLEEP_START 0x60
#define PM_SLEEP 0x61 /* (guess) */
#define PM_UTILITY 0x63
#define PM_SET_LED_PATTERN 0x66
#define PM_GET_LED_PATTERN 0x67
#define PM_REGISTER_ANSWER 0x70 /* plus the number of the register, 0 to 4 */

extern PowerWork gPmiWork;
extern PowerRegisterRead gPMi_RegisterReadRequests[5];
/* PMi_CommonCallback sets them, PMi_SendSleepStart waits for the first and clears both. */
extern volatile int gPMi_SleepStartReceived;
extern volatile int gPMi_Command62Received; /* message 0x62 */

#endif /* GAME_POWER_H_ */
