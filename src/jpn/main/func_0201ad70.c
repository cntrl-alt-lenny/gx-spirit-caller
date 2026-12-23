extern char *GetSystemWork(void);
extern unsigned char data_0210666c[];
extern unsigned char data_02104e6c[];
extern void func_0200994c(int);
extern void func_02009dd0(void);
extern void func_02009e80(void);
extern void func_02009f34(void);
extern void func_0200a364(void);
extern void func_02019018(int);
extern int func_02019054(int);
/* This call supplies no arguments although the existing thunk declares four. */
extern int func_0201908c();
extern void func_0201a354(void);
extern int func_0201a384(int);
extern int func_0201a3b8(void);
extern int func_0201a420(int);
extern int func_0201a464(void);
extern char *func_0201b71c(void);

typedef struct { unsigned short pad, timer; int other; } TimerEntry;
typedef struct { char pad[0xa80]; TimerEntry entries[16]; } Timers;
void func_0201ad70(void) {
    int i;
    char *sw = GetSystemWork();
    unsigned char *p;
    for (i = 0; i < 2 - (*(unsigned short *)(data_0210666c + 0x5c) & 3); i++) {
        func_02009f34();
    }
    *(unsigned short *)(data_0210666c + 0x5c) = 0;
    for (i = 0; i < 0x5f; i++, sw += 0x18) {
        *(unsigned int *)(sw + 0x10) &= ~0xff0;
    }
    switch (func_0201908c()) {
    case 1: func_02009dd0(); break;
    case 2: func_02009e80(); break;
    case 5:
        if (func_0201a420(func_02019054(1))) {
            *(unsigned int *)func_0201b71c() |= 0x4000;
        }
        break;
    case 6:
        if (func_0201a464()) {
            *(unsigned int *)func_0201b71c() &= ~0x4000;
        }
        if (func_0201a384(func_02019054(1))) {
            *(unsigned int *)func_0201b71c() |= 0x2000;
        }
        break;
    case 0:
        if (func_0201a3b8()) {
            func_0201a354();
            *(unsigned int *)func_0201b71c() &= ~0x2000;
        }
        break;
    }
    for (i = 0; i < 0x10; i++) {
        if (((Timers *)data_02104e6c)->entries[i].timer != 0)
            --((Timers *)data_02104e6c)->entries[i].timer;
    }
    func_0200a364();
    func_02019018(1);
    p = data_02104e6c;
    for (i = 0; i < 0x1a; i++, p += 0x1c) {
        func_0200994c(i + 1);
        switch (i) {
        case 5: case 13: case 15: case 16:
            p[0x156d] = 0x32;
            break;
        }
    }
}

