/* Allocates a cleared block with the session's allocator. The first argument is not used. */

struct WifiSession;                 /* game/wifi_session.h */

extern struct WifiSession *Wifi_GetSession(void);
extern void *Wifi_AllocateClearedBlock(struct WifiSession *session, int size, int align);

void *Wifi_AllocateSessionMemory(int a, int b, int c) {
    return Wifi_AllocateClearedBlock(Wifi_GetSession(), b, c);
}
