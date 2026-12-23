/* Ov018_CheckSkipTouch: if the pen was pressed this frame, raise the redraw
 * flag (bit 2 of +0x9b4 in the OAM mirror).
 *
 *     bl func_02006148; cmp r0,#0; ldmeqia sp!,{r4,pc}
 *     add r0,r4,#0x900; ldrh r1,[r0,#0xb4]; orr r1,#4; strh r1,[r0,#0xb4]
 */

extern char gOv018_Title[];
extern int func_02006148(void);

void Ov018_CheckSkipTouch(void) {
    char *oam = gOv018_Title;
    if (func_02006148() == 0) return;
    *(unsigned short *)(oam + 0x9b4) |= 4;
}
