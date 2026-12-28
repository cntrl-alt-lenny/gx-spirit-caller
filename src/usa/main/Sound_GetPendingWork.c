/* Sound_GetPendingWork: combine 2 halfword globals + a call result into
 * a 2-bit flag word.
 */

extern unsigned short gSoundLoadState;
extern unsigned short gSoundLoadState_IsBusy;
extern int            Sound_GetStreamShortageLevel(void);

int Sound_GetPendingWork(void) {
    int flags = 0;
    if ((int)(gSoundLoadState | gSoundLoadState_IsBusy) > 0) flags = 1;
    if (Sound_GetStreamShortageLevel() != 0) flags |= 2;
    return flags;
}
