/* Ov002_IsHandOpen: indexed-table bit read (unsigned >> for lsr). */
extern char data_ov002_022cf288[];
int Ov002_IsHandOpen(int a0) {
    return (*(unsigned int *)(data_ov002_022cf288 + (a0 & 1) * 0x868) >> 1) & 1;
}
