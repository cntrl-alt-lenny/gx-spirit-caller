#include "../game/server_browser.h"

int GsServer_IsNull(GsServer *server) {
    return server == gGsNoServer;
}
