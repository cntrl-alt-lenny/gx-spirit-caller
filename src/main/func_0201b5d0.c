/* func_0201b5d0: two counted loops calling a helper.
 *   GetSystemWork() (discarded);
 *   for (i = 0; i < 5;  i++) func_0201b504(i + 1);
 *   for (i = 0; i < 16; i++) func_0201b504(i + 0x11);
 */

extern char *GetSystemWork(void);
extern void func_0201b504(int x);

void func_0201b5d0(void) {
    int i;
    GetSystemWork();
    for (i = 0; i < 5; i++) {
        func_0201b504(i + 1);
    }
    for (i = 0; i < 16; i++) {
        func_0201b504(i + 0x11);
    }
}
