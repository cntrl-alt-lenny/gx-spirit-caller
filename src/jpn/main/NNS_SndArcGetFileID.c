/* NNS_SndArcGetFileID: copy two adjacent fields from `*data_021a5720` (deref-then-pair-read) to
 * caller's out struct.
 *
 * **C-2 trick**: cache `p` to a local before the two reads, so
 * mwcc emits a single `&data_021a5720` materialisation followed
 * by both ops via the same pointer register.
 */

extern char *data_021a5720;

typedef struct {
    int a;
    int b;
} pair_0208904c_t;

void NNS_SndArcGetFileID(pair_0208904c_t *out) {
    /* Copy as a struct so mwcc emits ldr-ldr-str-str (load both
     * fields before storing) — matches target's order. */
    *out = *(pair_0208904c_t *)((char *)data_021a5720 + 0x7c);
}
