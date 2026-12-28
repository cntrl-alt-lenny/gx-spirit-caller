/* Scripts from ten onwards belong to the reference room. */
extern void ReferenceRoom_GetScriptPath(int script, char *path);
extern void Store_GetScriptPath(int script, char *path);

void Academy_GetScriptPath(int script, char *path) {
    if (script >= 10) {
        ReferenceRoom_GetScriptPath(script, path);
        return;
    }
    Store_GetScriptPath(script, path);
}
