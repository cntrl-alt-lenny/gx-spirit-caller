#include "../game/wifi_session.h"
#include "../game/packet_queue.h"

PacketQueue *gCurrentPacketQueue;
void *gWirelessLinkWork;
LinkSendList *gCurrentSendQueue;
