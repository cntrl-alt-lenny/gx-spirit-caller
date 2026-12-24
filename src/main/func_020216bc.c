/* func_020216bc: read entry `index` of the script's values (ScriptObject_GetValue). */

extern int ScriptObject_GetValue(void *base, int i);

int func_020216bc(void *p, int index) {
    return ScriptObject_GetValue(p, index);
}
