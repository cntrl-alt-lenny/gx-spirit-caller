extern void func_02008bf4(void);
extern int Save_EraseRecipe(void *);
extern void Recipe_SetAvailable(int, void *, int);

int Recipe_Delete(int arg0, void *arg1) {
    func_02008bf4();
    switch (arg0) {
    case 0:
        return Save_EraseRecipe(arg1);
    case 1:
        Recipe_SetAvailable(1, arg1, 0);
        return 1;
    default:
        return 0;
    }
}
