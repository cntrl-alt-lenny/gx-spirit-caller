typedef struct {
    char _pad_00[0x8];
    int field_8;
    char _pad_0c[0x10 - 0xc];
    unsigned int field_10;
} Obj_0201bd30;

extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_GetWeekday(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);

int StoryEvent_CheckGoToSchool(Obj_0201bd30 *obj) {
    char *sw = GetSystemWork();

    if (!(obj->field_8 == 0 && *(int *)(sw + 0x918) == 0)) {
        goto done;
    }
    if (SysWork_GetTimeSlot() != 0) {
        goto done;
    }
    if (SysWork_IsWeekday() == 0) {
        goto done;
    }

    if (StoryEvent_GetTrigger(obj) != 5) {
        if (StoryEvent_GetTrigger(obj) != 4) {
            goto done;
        }
    }

    if (SysWork_GetWeekday() == 1) {
        if (StoryEvent_GetTrigger(obj) == 4) {
            obj->field_10 |= 0x20000;
        } else {
            obj->field_10 |= 0x10000;
        }
    } else {
        if (StoryEvent_GetTrigger(obj) == 4) {
            obj->field_10 |= 0x8000;
        } else {
            obj->field_10 |= 0x4000;
        }
    }

done:
    return 0;
}
