#include <nitro/os_format.h>

typedef struct {
    int w0;
    int *p;
} Slot;

extern char *data_020be688[];
extern char data_020c6a3c[];
extern char data_020c6a50[];
extern char data_020c6a64[];
extern Slot gCardData;
extern void PackText_Free(void);
extern int *File_Load(char *a, int b, int c);

void PackText_Load(int a) {
    char b1[0x20];
    char b2[0x20];
    char b3[0x20];
    char *s;
    PackText_Free();
    if (a < 0) {
        return;
    }
    s = data_020be688[a];
    OS_SPrintf(b1, data_020c6a3c, s);
    gCardData.p[0] = (int)File_Load(b1, 4, 0);
    OS_SPrintf(b2, data_020c6a50, s);
    gCardData.p[1] = (int)File_Load(b2, 4, 0);
    OS_SPrintf(b3, data_020c6a64, s);
    gCardData.p[2] = (int)File_Load(b3, 4, 0);
}
