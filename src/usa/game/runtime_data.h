#ifndef GAME_RUNTIME_DATA_H_
#define GAME_RUNTIME_DATA_H_

extern char gAssertFailureFormat[56];
extern char gEmptyText[4];
extern int gErrno;    /* 0x22 after atol when the number does not fit */
extern const unsigned short gWideCharClasses[256];
extern unsigned int gRandSeed;
extern char gStdinBuffer[];    /* its buffer */
extern char gStderrBuffer[];    /* the buffer of the error output */
extern char gStdoutBuffer[];    /* the buffer of the standard output */

#endif /* GAME_RUNTIME_DATA_H_ */
