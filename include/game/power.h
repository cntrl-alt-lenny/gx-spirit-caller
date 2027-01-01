/* game/power.h: requests to the other processor about power (PM_..., PMi_...).
 *
 * From our own matched code; the names are ours. Only one request runs at a time: PMi_Lock takes
 * the state, PMi_CommonCallback gets the answer and frees it. */
#ifndef GAME_POWER_H_
#define GAME_POWER_H_

#include "game/library_objects.h"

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
#define PM_COMMAND_62 0x62 /* only received; meaning open */
#define PM_UTILITY 0x63
#define PM_SET_LED_PATTERN 0x66
#define PM_GET_LED_PATTERN 0x67
#define PM_REGISTER_ANSWER 0x70 /* plus the number of the register, 0 to 4 */

extern PowerWork gPmiWork;
extern PowerRegisterRead gPMi_RegisterReadRequests[5];
/* PMi_CommonCallback sets them, PMi_SendSleepStart waits for the first and clears both. */
extern volatile int gPMi_SleepStartReceived;
extern volatile int gPMi_Command62Received; /* message 0x62 */

extern int PM_ForceToPowerOff(void);
extern int PM_ForceToPowerOffAsync(PowerCallback callback, int *out);
extern int PM_GetBackLight(int *backlightBit3, int *backlightBit2);
extern int PM_GetLCDPower(void);
extern int PM_GetLEDPatternAsync(int *pattern, PowerCallback callback, int *out);
extern void PM_GoSleepMode(unsigned int flags, unsigned int valueA, unsigned int valueB);
extern void PM_Init(void);
extern int PM_SendUtilityCommandAsync(unsigned int code, PowerCallback callback, int *out);
extern int PM_SetBackLightAsync(int screen, int state, PowerCallback callback, int *arg);
extern void PMi_AppendList(PmCallback **head, PmCallback *new_node);
extern void PMi_CallCallbackAndUnlock(int result);
extern void PMi_DeleteList(PmCallback **head, PmCallback *node);
extern void PMi_DummyCallback(int value, int *ptr);
extern void PMi_PrependList(PmCallback **head, PmCallback *new_node);
extern int PMi_ReadRegisterAsync(int index, unsigned short *value, void (*callback)(int result,
    int *out), int *out);
extern int PMi_SendLEDPatternCommand(int pattern);
extern int PMi_SendLEDPatternCommandAsync(int pattern, PowerCallback callback, int *out);
extern int PMi_SendSleepStart(unsigned short flags, unsigned short value);
extern int PMi_SetLCDPower(int mode, int a, int skip, int flag);
extern int PMi_SetLEDAsync(int mode, PowerCallback callback, int *arg);
/* Return zero after reading the light pattern. */
extern int Pm_ReadLedPattern(int *value);
extern int Pm_ReadRegister(int index, unsigned short *value);
extern int Pm_SetBacklight(int screen, int state);
extern int Pm_SetLed(int mode);
extern int Sleep_IsDisabled(void);
extern void Sleep_SetDisabled(int disabled);

#endif /* GAME_POWER_H_ */
