typedef struct {
    unsigned short id;
    unsigned short lo : 6;
    unsigned short kind : 6;
    unsigned short mode : 2;
    unsigned short hi : 2;
} Rec;

struct Ov002Effect;
extern int Ov002_StartOptionalActivation(void *effect, void *previous);

int func_ov002_021f7798(Rec *self, struct Ov002Effect *arg) {
    if (self->mode == 1 && self->kind == 5) {
        return 1;
    }
    switch (self->id) {
    case 0x1503:
        return Ov002_StartOptionalActivation(self, arg);
    }
    return 1;
}
