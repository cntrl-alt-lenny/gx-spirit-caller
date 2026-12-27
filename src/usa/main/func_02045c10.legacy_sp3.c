extern int func_0206249c(void *);
extern int Gs_GetSocketError(void);
extern void Dwc_SetError(int, int);
extern int data_0219da10;
extern int *gDwcControl;

void func_02045c10(void *arg0) {
    func_0206249c(arg0);
    data_0219da10 = Gs_GetSocketError();
    Dwc_SetError(9, 0xfffe8515);
    *gDwcControl = 0;
}
