/* Card_GetIconName: sentinel wrapper — idx==0 returns default string,
 * else call DialogText_Get with (idx + 0x23a). Sibling of
 * Card_GetTypeName.
 */

extern char data_020c69bc[];
extern char *DialogText_Get(int idx);

char *Card_GetIconName(int idx) {
    if (idx == 0) return data_020c69bc;
    return DialogText_Get(idx + 0x23a);
}
