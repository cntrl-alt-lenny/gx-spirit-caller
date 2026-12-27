typedef struct {
    char _pad[0x1a0];
    int field_1a0;
} ov000_obj_144_t;

extern ov000_obj_144_t *data_0219dc88;

void DwcMatch_SetState(int state) {
    data_0219dc88->field_1a0 = state;
}
