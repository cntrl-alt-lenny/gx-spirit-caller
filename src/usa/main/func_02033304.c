/* func_02033304: P-9 early-return — kind-filter + helper call. */

extern int func_020455d0(void);
extern int Wifi_CaptureError(void *p);

int func_02033304(void *p) {
    int kind = func_020455d0();
    if (kind == 4) goto end;
    if (kind != 7 && kind != 8) goto end;
    if (Wifi_CaptureError(p) != 0) return -1;
end:
    return 0;
}
