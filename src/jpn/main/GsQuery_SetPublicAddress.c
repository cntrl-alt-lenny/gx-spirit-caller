#include "../game/server_browser.h"

/* Sets the engine's own public address. */
void GsQuery_SetPublicAddress(GsQueryEngine *engine, unsigned int publicAddress) {
    engine->publicAddress = publicAddress;
}
