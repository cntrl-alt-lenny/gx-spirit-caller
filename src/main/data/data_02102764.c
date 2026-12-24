/* data_02102764: the standard output (used by printf) and the error output of the C library. */
typedef struct {
    int handle;
    unsigned int mode;
    int unk08[5];
    char *buffer;                   /* 0x1c */
    unsigned int bufferSize;
    char *position;                 /* 0x24: in the buffer */
    int unk28[5];
    int (*read)();                  /* 0x3c */
    int (*write)();
    int (*close)();
    int unk48;
} StandardFile;                     /* 0x4c bytes */

extern char data_021aa160[];
extern char data_021aa260[];
extern int func_020b41f8();
extern int func_020b4248();
extern int func_020b427c();

StandardFile data_02102764[2] = {
    {
        1, 0x128, { 0 }, data_021aa260, 0x100, data_021aa260, { 0 },
        func_020b41f8, func_020b4248, func_020b427c, 0,
    },
    {
        2, 0x108, { 0 }, data_021aa160, 0x100, data_021aa160, { 0 },
        func_020b41f8, func_020b4248, func_020b427c, 0,
    },
};
