#include "../game/runtime_data.h"
#include "../game/standard_file.h"

/* Of variables with the same size, the compiler places the first one last. */
char gStdinBuffer[STANDARD_BUFFER_SIZE];
char gStderrBuffer[STANDARD_BUFFER_SIZE];
char gStdoutBuffer[STANDARD_BUFFER_SIZE];
