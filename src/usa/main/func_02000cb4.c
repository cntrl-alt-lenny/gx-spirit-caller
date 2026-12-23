/* func_02000cb4: read pointer field at offset 0xb64 of `data_02103fcc`.
 *
 * Sibling of func_020085b8 — same `return *(data + N)` shape with a non-zero offset.
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char data_02103fcc[];

void *func_02000cb4(void) {
    return *(void **)(data_02103fcc + 0xb64);
}
