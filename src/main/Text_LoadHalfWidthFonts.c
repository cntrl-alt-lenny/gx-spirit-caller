#include <nitro/fs.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct {
    int a;
    int b;
} Pair_02001a34;

typedef struct {
    char pad[0xb4];
    void *f_b4;
} State_02001a34;

extern Pair_02001a34 data_02102d04[];
extern Pair_02001a34 data_020b46e0[];
extern char data_020c3e24[];
extern char data_020c3e34[];
extern State_02001a34 gTextSettings;
extern void Text_FreeFonts(void);
extern int File_Load(void *buf, int a, int b);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(int h);

void Text_LoadHalfWidthFonts(int mask) {
    char buf[32];
    char date[0x48];
    int i;
    int h;

    Text_FreeFonts();
    for (i = 0; i < 5; i++) {
        if ((mask >> i) & 1) {
            FS_InitFile(date);
            OS_SPrintf(buf, data_020c3e24, data_020b46e0[i].a);
            data_02102d04[i].a = File_Load(buf, 4, 2);
        }
    }
    if (gTextSettings.f_b4 != 0) {
        return;
    }
    gTextSettings.f_b4 = Task_PostLocked(0x1000, 4, 2);
    h = File_Load(data_020c3e34, 4, 2);
    MIi_CpuCopyFast(h, gTextSettings.f_b4, 0x1000);
    Task_InvokeLocked(h);
}
