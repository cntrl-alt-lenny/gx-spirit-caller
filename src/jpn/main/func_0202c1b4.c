/* func_0202c1b4: null-guarded offset call. If arg == 0, return
 * &data_020c69bc (predicated `ldreq + ldmeqia`). Else call
 * func_0202c06c(arg + 0x1f4).
 */

extern char data_020c69bc[];
extern char *func_0202c06c(int id);

char *func_0202c1b4(int id) {
    if (id == 0) return data_020c69bc;
    return func_0202c06c(id + 0x1f4);
}
