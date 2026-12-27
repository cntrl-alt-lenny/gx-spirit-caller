extern int func_02062510(void *);
extern int Gs_GetSocketError(void);
extern void Dwc_SetError(int, int);
extern int data_0219daf0;
extern int *gDwcControl;

void func_02045cb8(void *arg0) {
    func_02062510(arg0);
    data_0219daf0 = Gs_GetSocketError();
    Dwc_SetError(9, 0xfffe8515);
    *gDwcControl = 0;
}
