/* func_ov006_021c189c: Fill32 + multi-field init — zero 0x105c bytes,
 * clear obj[0x44], obj[0x48], set obj[0x70] = arg1, return 1.
 */

extern void Fill32(unsigned int value, void *dest, int size_bytes);
extern char data_ov006_0225ca98[];

int func_ov006_021c189c(void *obj, int arg1) {
    Fill32(0, data_ov006_0225ca98, 0x105c);
    *(int *)((char *)obj + 0x44) = 0;
    *(int *)((char *)obj + 0x48) = 0;
    *(int *)((char *)obj + 0x70) = arg1;
    return 1;
}
