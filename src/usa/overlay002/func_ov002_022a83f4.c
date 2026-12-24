/* func_ov002_022a83f4: sprintf a fixed string, spin up a File_Load(4,0)
 * task from it, tag a 0x201e564 command record (kind 9, tag 0xc980,
 * flags -1) and kick it via Task_Invoke. Matches the established
 * "spawn a game task" idiom used by func_ov002_022a80f0.c and the
 * ov006 021c1*.c family (buf[0x28] cmd record, u16 kind-nibble patch). */
#include <nitro/os_format.h>

typedef unsigned char  u8;
typedef unsigned short u16;

extern char data_ov002_022cc270[];
extern int File_Load(void *a, int b, int c);
extern int GraphicsLoad_Init(void *a);
extern int GraphicsLoad_Run(void *a);
extern void Task_Invoke(int a);

void func_ov002_022a83f4(int unused0) {
    char sprintf_buf[0x20];
    u8 buf[0x28];
    int h;

    OS_SPrintf(sprintf_buf, data_ov002_022cc270);
    h = File_Load(sprintf_buf, 4, 0);
    GraphicsLoad_Init(buf);
    *(int *)(buf + 0x0) = h;
    *(u16 *)(buf + 0x14) = (*(u16 *)(buf + 0x14) & ~0xf) | 9;
    *(int *)(buf + 0xc) = 0xc980;
    *(short *)(buf + 0x10) = -1;
    GraphicsLoad_Run(buf);
    Task_Invoke(h);
}
