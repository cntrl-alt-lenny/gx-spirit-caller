/* ScriptObject_SetValue: write entry `index` of the script's values (func_02022260). */

extern int func_02022260(void *p, int idx, unsigned int v);

void ScriptObject_SetValue(void *p, int index, int value) {
    func_02022260(p, index, value);
}
