/* Recipe_GetNumberOfPerson: u16 lookup table[arg]. */

extern unsigned short data_020b497a[];

unsigned int Recipe_GetNumberOfPerson(int person) {
    return data_020b497a[person];
}
