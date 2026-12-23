/* func_02037974: set three members of the sound state back to 0, -1 and -1, then call
 * NNS_SndCaptureStopReverb. */
typedef struct {
    short unk0;
    short unk2;
    char pad4[0xa];
    short unke;
    short unk10;
} Sound;

extern Sound data_0219b200;
extern void NNS_SndCaptureStopReverb(int a);

void func_02037974(int a) {
    data_0219b200.unk2 = 0;
    data_0219b200.unke = -1;
    data_0219b200.unk10 = -1;
    NNS_SndCaptureStopReverb(a);
}
