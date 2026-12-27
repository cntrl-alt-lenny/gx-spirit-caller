/* func_0205d600: thunk — `GsHash_DeleteItem(*(void **)(*p + 0x428))`. */

extern int GsHash_DeleteItem(void *self, void *value);

int func_0205d600(int **p, void *arg1) {
    return GsHash_DeleteItem(*(void **)((char *)*p + 0x428), arg1);
}
