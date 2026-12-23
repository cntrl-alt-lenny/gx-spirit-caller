/* CPS_SocUse: q = global->f4->fa4; if non-null, point q->f0 back at f4 and
 * clear f8/f44/f60/f38. (Shares data_021a63d0 with CPS_SocDatagramMode.) */
extern char data_021a63d0[];
void CPS_SocUse(void){
    char *p = *(char **)(data_021a63d0 + 4);
    char *q = *(char **)(p + 0xa4);
    if (!q) return;
    *(int *)q = (int)p;
    *(char *)(q + 8) = 0;
    *(int *)(q + 0x44) = 0;
    *(int *)(q + 0x60) = 0;
    *(int *)(q + 0x38) = 0;
}
