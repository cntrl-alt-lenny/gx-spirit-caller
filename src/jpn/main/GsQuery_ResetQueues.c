#include "../game/server_browser.h"

void GsQuery_ResetQueues(GsQueryEngine *engine) {
    GsQuery_InitQueue(&engine->pending);
    GsQuery_InitQueue(&engine->active);
}
