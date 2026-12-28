/* Sound_FadeGlobalVolume: sibling of Sound_StartRamp — same interpolation setup,
 * but selects the anim struct by integer index into a global table
 * (`gSoundCategoryVolumes`, 0x10 bytes per entry), and clamps a zero-frame
 * caller to 1 frame rather than returning early.
 *
 * 18 ARM instructions + 1 literal-pool word, 0x4c bytes.
 *
 * Differences from Sound_StartRamp:
 *   (1) Takes an integer `index` instead of a pointer. `entry` is
 *       computed as `gSoundCategoryVolumes + index * 0x10` — hence the need
 *       for the 0x10-byte struct stride in anim_linear_t.
 *   (2) The zero-frames case becomes `frames = 1` (clamp) instead of
 *       early-return. The compiler still emits an early-return check
 *       after the clamp, even though that branch is unreachable —
 *       mwcc at -O4 doesn't prove post-conditional-move nonzero-ness.
 *       The dead branch is real in the baserom, so the C source has
 *       to produce it.
 *
 * See Sound_StartRamp.c for the shared template walkthrough.
 */

extern int Div(int num, int denom);

typedef struct {
    int current;
    int target;
    unsigned short step_incr;
    unsigned short frames_left;
    int _reserved;
} anim_linear_t;

extern anim_linear_t gSoundCategoryVolumes[];

void Sound_FadeGlobalVolume(int index, int target, unsigned short frames) {
    anim_linear_t *entry = &gSoundCategoryVolumes[index];
    int target_q24_8;
    int step;

    if (frames == 0) frames = 1;
    target_q24_8 = target << 8;
    entry->target = target_q24_8;
    entry->frames_left = frames;
    if (frames == 0) return;        /* unreachable; retained to match baserom */

    step = Div(target_q24_8 - entry->current, frames);
    if (step == 0) step = 1;
    entry->step_incr = step;
}
