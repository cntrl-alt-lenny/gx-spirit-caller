#include "../game/thread_state.h"

/* Of variables with the same size, the compiler places the first one last. */
OSThread **gOsCurrentThreadPtr;
void (*gOsSwitchThreadCallback)(OSThread *, OSThread *);
