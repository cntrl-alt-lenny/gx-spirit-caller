/* func_02068cb0: take a server out of the browser's list, if it is in it. */
typedef struct {
    char pad0[0x4c];
    char list[4];           /* the first bytes; its size is not known */
} Browser;

extern int func_0206b704(void *list, void *server);
extern void func_0206b5fc(void *list, int index);

void func_02068cb0(Browser *browser, void *server) {
    int index = func_0206b704(browser->list, server);

    if (index == -1) return;
    func_0206b5fc(browser->list, index);
}
