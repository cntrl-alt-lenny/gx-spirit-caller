/* Academy_GetScriptPath: dispatch — `x >= 10 ? ReferenceRoom_GetScriptPath(x) : Store_GetScriptPath(x)`. */

extern void ReferenceRoom_GetScriptPath(int x, void *);
extern void Store_GetScriptPath(int x, void *);

void Academy_GetScriptPath(int x, void *arg1) {
    if (x >= 10) {
        ReferenceRoom_GetScriptPath(x, arg1);
        return;
    }
    Store_GetScriptPath(x, arg1);
}
