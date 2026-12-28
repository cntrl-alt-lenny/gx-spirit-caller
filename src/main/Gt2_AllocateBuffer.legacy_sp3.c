extern void *GsMem_Alloc(int size);

int Gt2_AllocateBuffer(char *s, int param1) {
    *(void **)s = GsMem_Alloc(param1);
    if (*(void **)s == 0) {
        return 0;
    }
    *(int *)(s + 4) = param1;
    return 1;
}
