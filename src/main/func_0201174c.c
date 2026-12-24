/* func_0201174c: return 0 if Link_GetKind() or global->fb88==3, else
 * func_020196d8(). */
extern int Link_GetKind(void);
extern char gSharedState[];
extern int func_020196d8(void);
int func_0201174c(void){
    if (Link_GetKind()) return 0;
    if (*(int *)(gSharedState + 0xb88) == 3) return 0;
    return func_020196d8();
}
