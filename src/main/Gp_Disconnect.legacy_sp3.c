/* Gp_Disconnect: bails out if obj is null, obj's field_0 pointer is
 * null, or field_0->field_0x108 is nonzero. Otherwise notifies
 * Gpi_Disconnect(obj, 1) then Gpi_ResetConnection(obj).
 */
extern void Gpi_Disconnect(void *self, int flag);
extern int Gpi_ResetConnection(void *pp);

void Gp_Disconnect(char *obj) {
    char *inner;

    if (obj == 0) return;

    inner = *(char **)obj;
    if (inner == 0) return;

    if (*(int *)(inner + 0x108) != 0) return;

    Gpi_Disconnect(obj, 1);
    Gpi_ResetConnection(obj);
}
