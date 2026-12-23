/* NNS_SndStrmStop: if bit 0 of o->f24 is set, tail into ForceStopStrm(o). The
 * `(x<<31)>>31` extract is the signed 1-bit test. legacy_sp3 tier (sub sp,#4 prologue +
 * Style B `pop {pc}`) -> mwcc 1.2/sp4 (.legacy_sp3.c). */
extern void ForceStopStrm(void *);
void NNS_SndStrmStop(int *o){
    if ((o[9] << 31) >> 31) ForceStopStrm(o);
}
