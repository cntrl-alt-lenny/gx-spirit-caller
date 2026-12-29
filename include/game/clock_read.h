#ifndef GAME_CLOCK_READ_H_
#define GAME_CLOCK_READ_H_

/* Request date and time readings and convert clock values. */

extern int RTC_GetDateAsync(void *date, void (*callback)(int result, int arg), int arg);
extern int RTC_GetTimeAsync(void *time, void (*callback)(int result, int arg), int arg);
extern int RTCi_ConvertTimeToSecond(int *t);
extern int RTCi_ReadRawDateAsync(void);
extern int RTCi_ReadRawTimeAsync(void);
extern int RtcBCD2HEX(unsigned int bcd);
extern void RtcCommonCallback(int unused, unsigned int message, int error);
extern void RtcGetResultCallback(int result, int unused);
extern int RtcSendPxiCommand(int command);
extern void RtcWaitBusy(void);
extern int date2sec(void);

#endif /* GAME_CLOCK_READ_H_ */
