/* Dwc_IsLinkLost: g = *global; return (g && g->f4(u16) == 6). */
extern char *gDwcLink;
int Dwc_IsLinkLost(void){
    char *g = gDwcLink;
    if (g && *(unsigned short *)(g + 4) == 6) return 1;
    return 0;
}
