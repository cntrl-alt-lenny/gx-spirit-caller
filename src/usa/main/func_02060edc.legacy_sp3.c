/* func_02060edc: if a cached state != -1, flush it through 2 notify
 * calls, then reset it, re-init, and (conditionally) clear 3 globals. */

extern int data_02101274;
extern int data_0219e430;
extern signed char *data_0219e434;
extern int data_0219e444;

extern void GsMem_Free(void *block);
extern int func_02054de0(int a, int b);
extern int Gs_CloseSocket(int socket);
extern void GsData_ClearRequests(void);

void func_02060edc(void)
{
    if (data_02101274 != -1) {
        func_02054de0(data_02101274, 2);
        Gs_CloseSocket(data_02101274);
    }

    data_02101274 = -1;
    GsData_ClearRequests();

    if (data_0219e434 == 0)
        return;

    GsMem_Free(data_0219e434);
    data_0219e434 = 0;
    data_0219e444 = 0;
    data_0219e430 = 0;
}
