#include "../game/download_play.h"
#include "../game/download_state.h"

/* Of variables with the same size, the compiler places the first one last. */
unsigned char gMbNextGameInfoId;
void (*gMbGameInfoSendCallback)(unsigned int gameId);
int gMbGameInfoCallbackTiming;
