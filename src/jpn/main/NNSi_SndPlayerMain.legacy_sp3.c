#include <nnsys/fnd.h>
#include <nnsys/snd.h>

typedef struct {
    int f_0;
    char pad[6];
    unsigned short h_a;
} state_0_a_t;

typedef struct {
    char pad[8];
    int f_8;
    int f_c;
} state_8_c_t;
struct Func0208b0a4Self {
    int f0;
    int f4;
    int f8;
    int f12;
};
struct Func02087790Obj {
    char pad[0x2c];
    unsigned char f2c;
    char pad2[15];
    unsigned char f3c;
};
extern void ShutdownPlayer(char *player);
extern void ForceStopSeq(struct Func02087790Obj *p);
extern int NNSi_SndFaderIsFinished(state_8_c_t *p);
extern void NNSi_SndFaderUpdate(state_8_c_t *p);
extern void SND_SetPlayerVolume(int player, int volume);
extern void SND_StartPreparedSeq(int player);
extern int SND_IsFinishedCommandTag(unsigned int arg);
extern int SND_GetPlayerStatus(void);
extern state_0_a_t data_021a4788;
extern short data_020c3104[];

void NNSi_SndPlayerMain(void) {
    int mask = SND_GetPlayerStatus();
    char *p = (char *)NNS_FndGetNextListObject(&data_021a4788, 0);
    char *next;
    int d, c, b, a, value;
    int ia, ib, ic;
    char *inner;

    if (p == 0) {
        return;
    }
    do {
        next = (char *)NNS_FndGetNextListObject(&data_021a4788, p);
        if ((unsigned char)p[0x2d] == 0) {
            if (SND_IsFinishedCommandTag(*(unsigned int *)(p + 0x30)) != 0) {
                p[0x2d] = 1;
            }
        }
        if ((unsigned char)p[0x2d] != 0 && (mask & (1 << (unsigned char)p[0x3c])) == 0) {
            ShutdownPlayer(p);
        } else {
            NNSi_SndFaderUpdate((state_8_c_t *)(p + 0x1c));
            inner = *(char **)(p + 4);
            ic = (unsigned char)p[0x41];
            ib = (unsigned char)p[0x40];
            ia = (unsigned char)inner[0x20];
            c = data_020c3104[ic];
            b = data_020c3104[ib];
            a = data_020c3104[ia];
            d = NNSi_SndFaderGet((struct Func0208b0a4Self *)(p + 0x1c));
            d = data_020c3104[d >> 8];
            value = (a + (b + c)) + d;
            if (value < -32768) {
                value = -32768;
            } else if (value > 32767) {
                value = 32767;
            }
            if (value != *(short *)(p + 0x3e)) {
                SND_SetPlayerVolume((unsigned char)p[0x3c], value);
                *(short *)(p + 0x3e) = value;
            }
            if ((unsigned char)p[0x2c] == 2 && NNSi_SndFaderIsFinished((state_8_c_t *)(p +
                0x1c)) != 0) {
                ForceStopSeq((struct Func02087790Obj *)p);
            }
            if ((unsigned char)p[0x2f] != 0) {
                SND_StartPreparedSeq((unsigned char)p[0x3c]);
                p[0x2f] = 0;
            }
        }
        p = next;
    } while (p != 0);
}
