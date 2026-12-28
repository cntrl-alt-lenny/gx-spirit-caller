typedef struct MbTask MbTask;

extern int MBi_CallReset(void);

void MBi_OnReset(MbTask *task) {
    MBi_CallReset();
}
