/* Link_SetKind: write u32 at gLinkKind+0x0. */

extern int gLinkKind;

void Link_SetKind(int p) {
    gLinkKind = p;
}
