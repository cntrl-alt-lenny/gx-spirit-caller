/* Gpi_SetError: p = *a0; Gpi_CopyString(p, a2, 0x100); p->f418 = a1. legacy_sp3 tier
 * (1.2/sp4). */
extern void Gpi_CopyString(void *dst, int src, int capacity);

void Gpi_SetError(int *context, int error, int message) {
    int *p = (int *)* context;

    Gpi_CopyString(p, message, 0x100);
    *(int *)((char *)p + 0x418) = error;
}
