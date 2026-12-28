#include "../game/server_browser.h"

void GsServer_SetReplyAddress(GsServer *server, int replyAddress) {
    server->unk10 = replyAddress;
}
