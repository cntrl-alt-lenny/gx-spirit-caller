/* Card_GetAttributeName: sentinel wrapper — idx==0 returns default string,
 * else call DialogText_Get with (idx + 0x212). Sibling of
 * Card_GetTypeName.
 */

extern char data_020c6a9c[];
extern char *DialogText_Get(int idx);

char *Card_GetAttributeName(int idx) {
    if (idx == 0) return data_020c6a9c;
    return DialogText_Get(idx + 0x212);
}
