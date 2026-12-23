/* func_02068df0: func_02068e24 with the flags 0x80. */
extern int func_02068e24(char *self, int async, int value, unsigned char *items, int count,
                         const char *text, int flags, int arg);

int func_02068df0(char *self, int async, int value, unsigned char *items, int count,
                  const char *text, int arg) {
    return func_02068e24(self, async, value, items, count, text, 0x80, arg);
}
