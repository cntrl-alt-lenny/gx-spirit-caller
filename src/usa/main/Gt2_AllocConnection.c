/* Gt2_AllocConnection: thunk — `GsMem_Alloc(0xa0, b, c, d)`. */
extern void *GsMem_Alloc(int size);
void *Gt2_AllocConnection(void) {
    return GsMem_Alloc(0xa0);
}
