extern void DwcAp_DecodeShapData(void *in, void *out);
extern void func_0203f544(void *, void *);

void func_0203f718(void *arg0, void *arg1) {
    char local[0x18];
    DwcAp_DecodeShapData(arg0, local);
    func_0203f544(local, arg1);
}
