/* func_0202c1d4: similar to func_0202c1b4 with offset 0x212.
 * (split as +0x12 + +0x200 because 0x212 doesn't fit in 8-bit
 * rotated immediate.)
 */

extern char data_020c69bc[];
extern char *func_0202c06c(int id);

char *func_0202c1d4(int id) {
    if (id == 0) return data_020c69bc;
    return func_0202c06c(id + 0x212);
}
