/* func_02047fb8: g = *global; if g, clear g->f4 and g->f30 (re-reading g).
 * Legacy mwcc 1.2/sp2p3 predicates the stores; 2.0 branches (early bxeq). */
extern char *gDwcLogin;
void func_02047fb8(void){
    if (gDwcLogin){
        *(int *)(gDwcLogin + 4) = 0;
        *(int *)(gDwcLogin + 0x30) = 0;
    }
}
