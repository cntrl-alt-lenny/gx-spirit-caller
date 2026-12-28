/* DwcAuth_SetServerUrl: write u32 to gDwcAuth_HttpParams.
 *
 * 3-insn 0x10 byte function. Found by 3-insn-shape sweep across
 * main's remaining unmatched 0x10 functions.
 */

extern char gDwcAuth_HttpParams[];

void DwcAuth_SetServerUrl(void *p) {
    *(void **)gDwcAuth_HttpParams = p;
}
