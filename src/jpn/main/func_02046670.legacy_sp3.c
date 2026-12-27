extern void func_0204569c(void);
extern int func_020454c8(void);
extern void Dwc_SetError(int error, int code);
extern void func_02045570(void);

/* EUR also builds an error code here; this version always reports error 8 with code 0. */
int func_02046670(void) {
    func_0204569c();
    if (func_020454c8() == 0) {
        return 0;
    }
    Dwc_SetError(8, 0);
    func_02045570();
    return 1;
}
