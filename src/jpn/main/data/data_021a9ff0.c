/* The lock of standard output: printf uses the mutex at +0x00. The rest has no known user. */
#include "../../game/standard_file.h"

StdoutMutexBlock gRuntimeStdoutMutex;
