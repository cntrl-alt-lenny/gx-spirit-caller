/* ScriptObject_SetValue: write entry `index` of the script's values (func_0202220c). */

extern int func_0202220c(void *p, int idx, unsigned int v);

void ScriptObject_SetValue(void *p, int index, int value) {
    func_0202220c(p, index, value);
}
