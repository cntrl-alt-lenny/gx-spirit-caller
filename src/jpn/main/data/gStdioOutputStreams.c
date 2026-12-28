/* gStdioOutputStreams: the standard output (used by printf) and the error output of the C library. */
#include "../../game/standard_file.h"

extern char gStderrBuffer[]; /* the buffer of the error output */
extern char gStdoutBuffer[]; /* the buffer of the standard output */
extern int Runtime_ReadConsole(void *self, char *arr, unsigned int *countPtr);
extern int Runtime_WriteConsole(int handle, char *arr, unsigned int *countPtr, int arg);
extern int Stdio_CloseConsoleStub(void);

StandardFile gStdioOutputStreams[2] = {
    {
        1, 0x128, { 0 }, gStdoutBuffer, STANDARD_BUFFER_SIZE, gStdoutBuffer, { 0 },
        Runtime_ReadConsole, Runtime_WriteConsole, Stdio_CloseConsoleStub, 0,
    },
    {
        2, 0x108, { 0 }, gStderrBuffer, STANDARD_BUFFER_SIZE, gStderrBuffer, { 0 },
        Runtime_ReadConsole, Runtime_WriteConsole, Stdio_CloseConsoleStub, 0,
    },
};
