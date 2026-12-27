/* SOCLi_CreateCommandPacket: look up a slot via SOCLi_AllocCommandPacket(a2) and populate it from
 * (a0, a1, a2). Shared "handle" struct family also touched by SOCLi_ExecCommandPacket
 * (field_8/field_d) and SOCLi_ExecBindCommand (field_0x10.. via a different caller).
 */

typedef struct {
    void *field_0;
    void *field_4;
    void *field_8;
    signed char field_c;
    unsigned char field_d;
} Obj_0206bf94_t;

extern Obj_0206bf94_t *SOCLi_AllocCommandPacket(int wait);

Obj_0206bf94_t *SOCLi_CreateCommandPacket(void *callback, char *socket, int wait) {
    Obj_0206bf94_t *result = SOCLi_AllocCommandPacket(wait);
    if (result == 0) {
        return result;
    }
    result->field_0 = callback;
    result->field_4 = socket;
    result->field_8 = 0;
    result->field_c = *(signed char *)(socket + 0x73);
    result->field_d = (unsigned char)wait;
    return result;
}
