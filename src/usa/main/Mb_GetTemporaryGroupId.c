/* Mb_GetTemporaryGroupId: WmParentParameter.groupId, at the start of the MbLink. */

extern char *gMbCommWork;
unsigned short Mb_GetTemporaryGroupId(void) {
    return *(unsigned short *)(gMbCommWork + 0xc);
}
