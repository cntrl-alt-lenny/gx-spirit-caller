/* func_0206b4fc: lookup-or-create cache entry. Build a probe key {a1,...} on
 * the stack, look it up via GsServer_GetStringTable(a0)+GsHash_FindItem(handle,&key); if
 * found, bump its refcount (f_4) and return its value (f_0); otherwise
 * compute a fresh value via Gs_DuplicateString(a1), register it via
 * GsServer_GetStringTable(a0)+GsHash_SetItem(handle,&key) with refcount 1, and return
 * the fresh value.
 */

typedef struct {
    char *f_0;
    int f_4;
    int f_8;
} key_t;

extern void *GsServer_GetStringTable(void *a0);
extern key_t *GsHash_FindItem(void *self, key_t *key);
extern char *Gs_DuplicateString(void *self);
extern void GsHash_SetItem(void *self, key_t *key);

char *func_0206b4fc(void *a0, void *a1) {
    key_t local;
    local.f_0 = a1;
    void *handle = GsServer_GetStringTable(a0);
    key_t *entry = GsHash_FindItem(handle, &local);
    if (entry != 0) {
        entry->f_4 = entry->f_4 + 1;
        return entry->f_0;
    }
    local.f_0 = Gs_DuplicateString(a1);
    local.f_4 = 1;
    void *handle2 = GsServer_GetStringTable(a0);
    GsHash_SetItem(handle2, &local);
    return local.f_0;
}
