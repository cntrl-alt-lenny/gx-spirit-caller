/* Gpi_SetError: p = *a0; Gpi_CopyString(p, a2, 0x100); p->f418 = a1. legacy_sp3 tier
 * (1.2/sp4). */
extern void Gpi_CopyString(void *, int, int);
void Gpi_SetError(int *a0, int a1, int a2){
    int *p = (int *)*a0;
    Gpi_CopyString(p, a2, 0x100);
    *(int *)((char *)p + 0x418) = a1;
}
