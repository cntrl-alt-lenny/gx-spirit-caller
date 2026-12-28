/* Recipe_GetNumberOfPerson: u16 lookup table[arg]. */

extern unsigned short gRecipeNumberByPerson[];

unsigned int Recipe_GetNumberOfPerson(int person) {
    return gRecipeNumberByPerson[person];
}
