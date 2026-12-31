#ifndef GAME_OS_STATE_H_
#define GAME_OS_STATE_H_

extern int gRootHeapListInitialised;
extern volatile unsigned short gOsiResetReady;    /* OSi_DoResetSystem waits for it */
extern int gOsExitThreadStack;
extern unsigned int gOsLastThreadId;
extern int gOsExtendedArenaEnabled;
extern int gOsArenaInitialized;
extern unsigned int gOsPreviousExceptionHandler;
extern unsigned int gOsiExceptionUserHandler;
extern unsigned int gOsiExceptionUserHandlerArg;    /* OSi_DisplayExContext hands it to the handler */
extern int gOsLocksInitDone;
extern unsigned short gOsiResetInitDone;
extern unsigned short gOsVAlarmAvailable;
extern unsigned long long data_021a66e8;
extern int data_021a66e4;
extern int data_021a66e0;
extern int gOsThreadAvailable;
extern unsigned short gOsReservedTimers;
extern unsigned short gPxiFifoInitialised;

#endif /* GAME_OS_STATE_H_ */
