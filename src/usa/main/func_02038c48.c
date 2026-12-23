#include <nnsys/snd_arc.h>

typedef struct Obj02038c98 {
    char          pad_14[0x14];
    int           f14;   /* +0x14 */
    char          pad_1e[0x1e - 0x18];
    unsigned char f1e;   /* +0x1e */
} Obj02038c98;

extern int  func_0207d230(void *p);
extern void SND_DestroyBank(void *a);
extern void SND_DestroyWaveArc(void *a);
extern int  data_0219b250;
extern int  NNS_FndFreeToExpHeap(int a, void *b);

int func_02038c48(Obj02038c98 *obj, int flag) {
    func_0207d230(obj);
    if (flag != 0) {
        switch (obj->f1e) {
        case 0:
            break;
        case 1:
            if (NNS_SndArcGetFileAddress(obj->f14) != 0) {
                SND_DestroyBank((char *)obj + 0x20);
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        case 2:
        case 7:
            if (NNS_SndArcGetFileAddress(obj->f14) != 0) {
                SND_DestroyWaveArc((char *)obj + 0x20);
            }
            break;
        }
    }
    return NNS_FndFreeToExpHeap(data_0219b250, obj);
}
