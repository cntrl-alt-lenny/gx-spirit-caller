/* func_0203953c: find-or-create record. If data_0219c480.f_4 is set, tail
 * calls NNS_SndArcGetFileAddress(p0) directly. Otherwise computes (r6,r7) selector
 * bits from p2's 0x400/0x200 flags, looks up an existing record via
 * Sound_FindArchiveBlock (bumps its f_1c counter if found), else allocates+inits a
 * new one via NNS_SndArcGetFileSize/func_02038c84 and optionally posts it via
 * func_02038e58/NNS_SndArcSetFileAddress when p2&0x8000 is set.
 */
#include <nnsys/fnd.h>

typedef unsigned char u8;

typedef struct {
    unsigned short f_0;
    char pad2[2];
    unsigned short f_4;
} Ctl;

typedef struct {
    char pad0[8];
    int f_8;
    int f_c;
    char pad10[0x14 - 0x10];
    int f_14;
    int f_18;
    u8 f_1c;
    u8 f_1d;
    u8 f_1e;
    u8 f_1f;
    char f_20[1];
} Rec;

extern Ctl data_0219c480;
extern void *data_0219b330;
extern int data_0219c494;

extern void *func_02038c84(void *heap, int size, int alignment);
extern int func_02038e58(int *pos, int id, void *dst, int size, int off, int base);
extern void func_02038fb0(Rec *t);
extern void *Sound_FindArchiveBlock(int a0);
extern void NNS_SndArcSetFileAddress(int index, void *address);
extern unsigned int NNS_SndArcGetFileAddress(unsigned int idx);
extern unsigned int NNS_SndArcGetFileSize(unsigned int idx);

void *func_0203953c(int p0, int p1, int p2) {
    Rec *rec;
    int r6, r7;

    if (data_0219c480.f_4 != 0) {
        return (void *)NNS_SndArcGetFileAddress(p0);
    }

    if (p2 & 0x400) {
        r6 = -1;
        r7 = 2;
        if (p2 & 0x200) r7 = 1;
    } else {
        r7 = 0;
        r6 = 1;
    }

    rec = (Rec *)Sound_FindArchiveBlock(p0);
    if (rec != 0) {
        rec->f_1c = rec->f_1c + 1;
    } else {
        unsigned int r4 = NNS_SndArcGetFileSize(p0);
        if (r4 == 0) return 0;

        rec = func_02038c84(data_0219b330, r4 + 0x20, r6 << 5);
        if (rec == 0) return 0;

        rec->f_14 = p0;
        rec->f_8 = 0;
        rec->f_1c = 1;
        rec->f_18 = 0;
        rec->f_1f = (u8)r7;
        rec->f_1e = (u8)p1;
        rec->f_c = r4;
        rec->f_1d = 2;

        if (p2 & 0x8000) {
            if ((unsigned int)func_02038e58(0, p0, rec->f_20, r4, 0, 0) != r4) {
                return 0;
            }
            rec->f_1d = 1;
            NNS_SndArcSetFileAddress(p0, rec->f_20);
        }
        NNS_FndAppendListObject(&data_0219c494, rec);
    }

    data_0219c480.f_0 = 0x81;
    func_02038fb0(rec);
    return rec;
}
