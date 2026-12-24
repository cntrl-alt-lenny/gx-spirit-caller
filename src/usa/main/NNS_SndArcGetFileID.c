/* NNS_SndArcGetFileID: copy two adjacent fields from `*gSndArcCurrent` (deref-then-pair-read) to
 * caller's out struct.
 *
 * **C-2 trick**: cache `p` to a local before the two reads, so
 * mwcc emits a single `&gSndArcCurrent` materialisation followed
 * by both ops via the same pointer register.
 */

extern char *gSndArcCurrent;

typedef struct {
    int a;
    int b;
} pair_0208904c_t;

void NNS_SndArcGetFileID(pair_0208904c_t *out) {
    /* Copy as a struct so mwcc emits ldr-ldr-str-str (load both
     * fields before storing) — matches target's order. */
    *out = *(pair_0208904c_t *)((char *)gSndArcCurrent + 0x7c);
}
