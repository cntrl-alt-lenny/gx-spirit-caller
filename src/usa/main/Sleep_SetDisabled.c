/* Sleep_SetDisabled: write u32 at gSaveState+0x0. */

extern char gSaveState[];

void Sleep_SetDisabled(void *p) {
    *(void **)gSaveState = p;
}
