/* func_02047790: g = *global; return (g && g->f4(word) == 5). Word-field sibling
 * of func_020454c8; shares the gDwcLogin pointer-global with func_02047fb8. */
extern char *gDwcLogin;
int func_02047790(void){
    char *g = gDwcLogin;
    if (g && *(int *)(g + 4) == 5) return 1;
    return 0;
}
