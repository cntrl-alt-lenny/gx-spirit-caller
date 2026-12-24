/* GameText_GetCardType: null-guarded offset call. If arg == 0, return
 * &data_020c69bc (predicated `ldreq + ldmeqia`). Else call
 * GameText_Get(arg + 0x1f4).
 */

extern char data_020c69bc[];
extern char *GameText_Get(int id);

char *GameText_GetCardType(int id) {
    if (id == 0) return data_020c69bc;
    return GameText_Get(id + 0x1f4);
}
