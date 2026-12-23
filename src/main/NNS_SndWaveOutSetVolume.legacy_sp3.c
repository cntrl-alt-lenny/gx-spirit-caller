/* NNS_SndWaveOutSetVolume: sp3-routing tier (stmfd {lr}; sub sp,#4; ... ldmfd {pc}).
 * Guard on self->f8; if non-zero call SND_SetChannelVolume(1 << self->f0, arg, 0).
 * Sibling of NNS_SndWaveOutSetPan (.legacy_sp3.c) but with a 3rd const-0 arg.
 * NOTE: filename must be NNS_SndWaveOutSetVolume.legacy_sp3.c to route through mwcc 1.2/sp4.
 */

struct Func02087558Self { int f0; int pad4; int f8; };

extern void SND_SetChannelVolume(int x, int arg, int z);

void NNS_SndWaveOutSetVolume(struct Func02087558Self *self, int arg) {
    if (self->f8 == 0) return;
    SND_SetChannelVolume(1 << self->f0, arg, 0);
}
