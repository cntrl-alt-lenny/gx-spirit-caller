/* func_0202223c: indexed-read data_02198408[i]. */

extern struct {
    char pad0[0x10b4];
    void *handles[1];
} data_02197354;

void *func_0202223c(int i) {
    return data_02197354.handles[i];
}
