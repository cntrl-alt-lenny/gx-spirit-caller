/* Recipe_GetNumberOfPerson: u16 lookup table[arg]. */

extern unsigned short data_020b4a6e[];

unsigned int Recipe_GetNumberOfPerson(int person) {
    return data_020b4a6e[person];
}
