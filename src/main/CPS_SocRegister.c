/* CPS_SocRegister: 2-deref store at offset 0xa4 (data->f_4 → ptr → [+0xa4] = arg). */

extern char gOsThreadInfo[];

void CPS_SocRegister(int v) {
    char *p = *(char **)(gOsThreadInfo + 0x4);
    *(int *)(p + 0xa4) = v;
}
