/* Card_GetKindName: sentinel wrapper — idx==0 returns default string,
 * else call DialogText_Get with (idx + 0x226). Sibling of
 * Card_GetTypeName; the shape uses add-add pair (0x26 + 0x200) rather
 * than a single add because 0x226 doesn't fit a rot-8 ARM immediate.
 */

extern char data_020c69bc[];
extern char *DialogText_Get(int idx);

char *Card_GetKindName(int idx) {
    if (idx == 0) return data_020c69bc;
    return DialogText_Get(idx + 0x226);
}
