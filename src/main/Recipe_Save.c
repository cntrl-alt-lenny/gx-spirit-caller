extern void func_02008c10(void);
extern void Recipe_SetAvailable(int a, int b, int c);
extern int Save_WriteRecipe(int a, int b);

int Recipe_Save(int which, int a, int b) {
    func_02008c10();
    switch (which) {
    case 0:
        return Save_WriteRecipe(a, b);
    case 1:
        Recipe_SetAvailable(1, a, 1);
        return 1;
    }
    return 0;
}
