/* func_02068df0: GsBrowser_RequestServerList with the flags 0x80. */
extern int GsBrowser_RequestServerList(char *self, int async, int value, unsigned char *items, int count,
                         const char *text, int flags, int arg);

int func_02068df0(char *self, int async, int value, unsigned char *items, int count,
                  const char *text, int arg) {
    return GsBrowser_RequestServerList(self, async, value, items, count, text, 0x80, arg);
}
