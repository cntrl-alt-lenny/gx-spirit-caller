/* Card_GetName: g = *global; k = Card_GetIndex(a0); return g->f4 + g->f8[k*2].
 * (g->f8 is an int table, indexed by the call result doubled.) */
extern int *gCardData;
extern int Card_GetIndex(int);
int Card_GetName(int a0){
    int *g = gCardData;
    int k = Card_GetIndex(a0);
    int *tbl = (int *)g[2];
    return g[1] + tbl[k * 2];
}
