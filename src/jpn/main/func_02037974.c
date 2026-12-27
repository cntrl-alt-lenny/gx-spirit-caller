/* func_02037974: set three members of the sound state back to 0, -1 and -1, then call
 * NNS_SndCaptureStopReverb. */
typedef struct {
    short unk0;
    short unk2;
    char pad4[0xa];
    short unke;
    short unk10;
} Sound;

extern Sound gSound;
extern void NNS_SndCaptureStopReverb(int frames);

void func_02037974(int a) {
    gSound.unk2 = 0;
    gSound.unke = -1;
    gSound.unk10 = -1;
    NNS_SndCaptureStopReverb(a);
}
