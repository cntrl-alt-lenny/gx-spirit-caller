/* Sound_ProcessLoadWork: build a result flag word from two sub-queries.
 *   if ((g->h0 | g->h2) != 0 && Sound_ProcessLoadQueue() == 1) r = 1; else r = 0;
 *   if (Sound_GetStreamShortageLevel() >= 3) { Sound_FillStreamBuffers(r); r |= 0x80; }
 *   return r;
 * orrs r0,r1,r0 -> first operand g->h0 picks dest (operand order).
 */

typedef struct {
    unsigned short h0;   /* +0x00 */
    unsigned short h2;   /* +0x02 */
} Flags;

extern Flags gSoundLoadState;
extern int  Sound_ProcessLoadQueue(void);
extern int  Sound_GetStreamShortageLevel(void);
extern void Sound_FillStreamBuffers(int r);

int Sound_ProcessLoadWork(void) {
    int r = 0;

    if ((gSoundLoadState.h0 | gSoundLoadState.h2) != 0) {
        if (Sound_ProcessLoadQueue() == 1) {
            r = 1;
        }
    }
    if (Sound_GetStreamShortageLevel() >= 3) {
        Sound_FillStreamBuffers(r);
        r |= 0x80;
    }
    return r;
}
