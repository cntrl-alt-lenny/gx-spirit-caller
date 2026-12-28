/* DwcLogin_IsLoggedIn: g = *global; return (g && g->f4(word) == 5). Word-field sibling
 * of Dwc_IsLinkLost; shares the gDwcLogin pointer-global with DwcLogin_ClearFields04And30. */
extern char *gDwcLogin;
int DwcLogin_IsLoggedIn(void){
    char *g = gDwcLogin;
    if (g && *(int *)(g + 4) == 5) return 1;
    return 0;
}
