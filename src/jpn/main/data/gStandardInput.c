/* gStandardInput: the standard input of the C library. The outputs follow it in gStdioOutputStreams. */
#include "../../game/standard_file.h"

extern char gStdinBuffer[]; /* its buffer */
extern int Runtime_ReadConsole(void *self, char *arr, unsigned int *countPtr);
extern int Runtime_WriteConsole(int handle, char *arr, unsigned int *countPtr, int arg);
extern int Stdio_CloseConsoleStub(void);

StandardFile gStandardInput = {
    0, 0x124, { 0 }, gStdinBuffer, STANDARD_BUFFER_SIZE, gStdinBuffer, { 0 },
    Runtime_ReadConsole, Runtime_WriteConsole, Stdio_CloseConsoleStub, 0,
};
