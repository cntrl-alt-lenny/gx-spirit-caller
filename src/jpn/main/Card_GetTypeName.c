/* Card_GetTypeName: sentinel wrapper — if idx==0 return default string,
 * else call DialogText_Get with idx + 0x1f4.
 *
 * 7 insns + 1 pool = 0x20 bytes.
 *
 * Sibling offsets (same sentinel shape, different constants added to
 * idx before the call):
 *   - Card_GetKindName: 0x200 + 0x26 = 0x226
 *   - Card_GetAttributeName: 0x200 + 0x12 = 0x212
 *   - Card_GetIconName: 0x200 + 0x3a = 0x23a
 *
 * These 4 are all "lookup something in range [X, X+N)" helpers over
 * the same inner-struct table that DialogText_Get reads.
 */

extern char data_020c69bc[];
extern char *DialogText_Get(int idx);

char *Card_GetTypeName(int idx) {
    if (idx == 0) return data_020c69bc;
    return DialogText_Get(idx + 0x1f4);
}
