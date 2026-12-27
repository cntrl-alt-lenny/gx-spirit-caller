extern void *GsHash_FindItem(void *self, int *key);

int func_0205d648(void **pp, int val, void **out) {
    void *p = *pp;
    int buf[8];
    buf[0] = val;
    void *handle = *(void **)((char *)p + 0x428);
    void *result = GsHash_FindItem(handle, buf);
    if (out != 0) {
        *out = result;
    }
    return result != 0;
}
