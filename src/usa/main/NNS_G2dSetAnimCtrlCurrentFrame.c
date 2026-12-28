extern int SetAnimCtrlCurrentFrameImpl_(void *p, unsigned int idx);

typedef struct {
    char  _pad[0xc];
    int   f_c;
} state_0207e910_t;

int NNS_G2dSetAnimCtrlCurrentFrame(state_0207e910_t *controller, int frame) {
    int r = SetAnimCtrlCurrentFrameImpl_(controller, frame);
    if (r != 0) {
        controller->f_c = 0;
    }
    return r;
}
