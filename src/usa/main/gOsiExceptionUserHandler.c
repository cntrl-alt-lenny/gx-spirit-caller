#include "../game/os_state.h"

/* Of variables with the same size, the compiler places the first one last. */
unsigned int gOsPreviousExceptionHandler;
unsigned int gOsiExceptionUserHandler;
unsigned int gOsiExceptionUserHandlerArg;
