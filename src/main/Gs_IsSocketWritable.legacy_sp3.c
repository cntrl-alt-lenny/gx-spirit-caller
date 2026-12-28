/* Gs_IsSocketWritable: out-param query — Gs_PollSocket(a0,0,&out,0); return out on
 * success (==1) else 0. legacy_sp3 tier (1.2/sp4). */
extern int Gs_PollSocket(int fd, int *rd, int *wr, int *ex);
int Gs_IsSocketWritable(int a0){
    int local = 0;
    if (Gs_PollSocket(a0, 0, &local, 0) == 1) return local;
    return 0;
}
