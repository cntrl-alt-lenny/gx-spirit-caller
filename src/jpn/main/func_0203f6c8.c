extern void DwcAp_DecodeShapData(void *in, void *out);
extern void func_0203f4f4(void *, void *);

void func_0203f6c8(void *arg0, void *arg1) {
    char local[0x18];
    DwcAp_DecodeShapData(arg0, local);
    func_0203f4f4(local, arg1);
}
