/* func_02065f04: if *a0 != -1 free it (Gs_CloseSocket); reset *a0 = -1, a0->f16 = 4. */
extern int Gs_CloseSocket(int socket);
void func_02065f04(int *a0){
    if (*a0 != -1) Gs_CloseSocket(*a0);
    *a0 = -1;
    a0[4] = 4;
}
