#ifndef GAME_EXIT_CALLBACKS_H_
#define GAME_EXIT_CALLBACKS_H_

typedef void (*ExitFunction)(void);

typedef struct {
    ExitFunction last;          /* 0x0: called after all the others */
    ExitFunction beforeExit;    /* 0x4: called by exit */
    int count;                  /* 0x8: functions in gExitFunctions */
    int isAborting;             /* 0xc: set by abort */
} ExitWork;

/* A single record. Its address also marks the end of the cartridge thread stack.
 * The array declaration preserves the code in __exit. */
extern ExitWork gExitState[];
extern ExitFunction gExitFunctions[];

#endif /* GAME_EXIT_CALLBACKS_H_ */
