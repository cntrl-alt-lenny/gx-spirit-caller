/* GameText_GetCardAttribute: similar to GameText_GetCardType with offset 0x212.
 * (split as +0x12 + +0x200 because 0x212 doesn't fit in 8-bit
 * rotated immediate.)
 */

extern char data_020c69bc[];
extern char *GameText_Get(int id);

char *GameText_GetCardAttribute(int id) {
    if (id == 0) return data_020c69bc;
    return GameText_Get(id + 0x212);
}
