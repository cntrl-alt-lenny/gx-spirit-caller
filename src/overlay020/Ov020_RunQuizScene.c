/* Ov020_RunQuizScene: step the current audio-dispatch phase fn-ptr;
 * advance the cursor only if the handler reports non-zero (done). */
typedef struct {
    char _pad[0xb6c];
    int  fb6c;
} GlobalAudioState;

typedef int (*Ov020StepFn)(void);

extern GlobalAudioState data_021040ac;
extern Ov020StepFn gOv020_QuizSteps[];

int Ov020_RunQuizScene(void) {
    Ov020StepFn fn = gOv020_QuizSteps[data_021040ac.fb6c];
    if (fn != 0) {
        if (fn() != 0) {
            data_021040ac.fb6c += 1;
        }
        return 0;
    }
    return 1;
}
