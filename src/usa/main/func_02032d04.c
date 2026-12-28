/* func_02032d04: thunk — `DwcMatch_CloseHostToNewPlayers(func_02032bd8, arg)` where func_02032bd8 is a function ptr arg.
 */

extern int DwcMatch_CloseHostToNewPlayers(void (*callback)(void *), void *arg);
struct WifiSession;
extern void func_02032bd8(struct WifiSession *session);

int func_02032d04(struct WifiSession *arg) {
    return DwcMatch_CloseHostToNewPlayers((void (*)(void *))func_02032bd8, arg);
}
