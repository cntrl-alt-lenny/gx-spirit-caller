/* func_02060f50: if a cached state != -1, flush it through 2 notify
 * calls, then reset it, re-init, and (conditionally) clear 3 globals. */

extern int data_02101354;
extern int data_0219e510;
extern signed char *data_0219e514;
extern int data_0219e524;

extern void GsMem_Free(void *block);
extern int func_02054e54(int a, int b);
extern int Gs_CloseSocket(int socket);
extern void GsData_ClearRequests(void);

void func_02060f50(void)
{
    if (data_02101354 != -1) {
        func_02054e54(data_02101354, 2);
        Gs_CloseSocket(data_02101354);
    }

    data_02101354 = -1;
    GsData_ClearRequests();

    if (data_0219e514 == 0)
        return;

    GsMem_Free(data_0219e514);
    data_0219e514 = 0;
    data_0219e524 = 0;
    data_0219e510 = 0;
}
