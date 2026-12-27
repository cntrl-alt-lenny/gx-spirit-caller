/* GsServer_GetStringTable: lazy-init singleton. If the global handle is null,
 * construct it via GsHash_CreateTable with 3 callback pointers; return the
 * (now-populated) global either way. */

extern void *data_0219ebe8;
extern void *GsHash_CreateTable(int elemSize, int count, int capacity, int (*cb1)(int *,
        unsigned int),
                           int (*cb2)(int *, int *), void (*extra)(int *));
extern void func_02068bf8(int *p);
extern int func_02068c08(int *a, int *b);
extern int func_02068c1c(int *p, unsigned int divisor);

void *GsServer_GetStringTable(void *unused0) {
    if (data_0219ebe8 == 0) {
        data_0219ebe8 = GsHash_CreateTable(8, 0x64, 2, func_02068c1c, func_02068c08, func_02068bf8);
    }
    return data_0219ebe8;
}
