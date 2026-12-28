/* func_02032d58: thunk — `DwcMatch_CloseHostToNewPlayers(func_02032c2c, arg)` where func_02032c2c is a function ptr arg.
 */

extern int DwcMatch_CloseHostToNewPlayers(void (*callback)(void *), void *arg);
struct WifiSession;
extern void func_02032c2c(struct WifiSession *session);

int func_02032d58(struct WifiSession *arg) {
    return DwcMatch_CloseHostToNewPlayers((void (*)(void *))func_02032c2c, arg);
}
