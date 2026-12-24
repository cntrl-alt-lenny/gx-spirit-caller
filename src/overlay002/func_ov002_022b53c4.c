struct S022b53c4 {
    int f0;
};

extern int  CardText_Update(void);
extern int  Script_FindObject(int a, int b, int c);
extern int  func_0202c9a0(void);
extern void ScriptObject_SetValue(int a, int b, int c);

void func_ov002_022b53c4(struct S022b53c4 *p) {
    int h;
    if (CardText_Update() == 0)
        return;
    h = Script_FindObject(p->f0, 3, 0);
    ScriptObject_SetValue(h, 0, func_0202c9a0() != 0);
}
