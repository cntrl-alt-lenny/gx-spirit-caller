/* CPSi_md5_result: copy b into a+0x10 (8B), compute a cyclic-boundary
 * distance from the just-written field, splice in a constant run,
 * copy b into a (8B), then copy b back into a (16B).
 */

extern void func_02078444(void *dst, const void *src, int size);
extern void CPSi_md5_calc(void *dst, const void *data, int len);
extern char data_02101f74[];

void CPSi_md5_result(char *context, char *output) {
    unsigned int x;
    int len;

    func_02078444(output, context + 0x10, 8);

    x = (*(unsigned int *)(context + 0x10) >> 3) & 0x3f;
    if ((int)x < 0x38) {
        len = 0x38 - x;
    } else {
        len = 0x78 - x;
    }
    CPSi_md5_calc(context, data_02101f74, len);

    CPSi_md5_calc(context, output, 8);
    func_02078444(output, context, 0x10);
}
