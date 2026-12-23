/* func_02068d7c: func_02068db0 with the flags 0x80. */
extern int func_02068db0(char *self, int async, int value, unsigned char *items, int count,
                         const char *text, int flags, int arg);

int func_02068d7c(char *self, int async, int value, unsigned char *items, int count,
                  const char *text, int arg) {
    return func_02068db0(self, async, value, items, count, text, 0x80, arg);
}
