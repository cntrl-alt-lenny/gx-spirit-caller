#include "../game/wifi_session.h"

extern void *Wifi_GetLinkTask(void);
extern void *Task_AllocMemory(int size, int unused1, int unused2);     /* a new task node */
extern void Task_ClearMemory(void *block, int size);                   /* clears */
extern unsigned long long Task_ScheduleNode(void *node, unsigned long long flags,
                                            void (*on_run)(void *), int (*check)(void *));
extern void Task_EndNode(void *node);
extern int Wifi_InitLinkTask(LinkTask *task);                           /* sets the link up */
extern void Wifi_UpdateLinkTask(void *task);                              /* one step */
extern int Wifi_ShutdownLink(void *node);                               /* shuts the link down */

/* Starts the task of the link if there is none. Returns the id of its node, or 0. */
unsigned long long Wifi_StartLinkTask(void) {
    LinkTask *task;
    unsigned long long id;
    LinkTask *running;

    running = Wifi_GetLinkTask();
    if (running != 0) {
        return running->nodeId;
    }

    task = Task_AllocMemory(sizeof(LinkTask), 0x200000, 0x05000000);
    if (task != 0) {
        Task_ClearMemory(task, sizeof(LinkTask));
        id = Task_ScheduleNode(task, 0x0500000000200000ULL, Wifi_UpdateLinkTask,
                               Wifi_ShutdownLink);
        if (id == 0 || Wifi_InitLinkTask(task) < 0) {
            Task_EndNode(task);
            id = 0;
        }
    } else {
        id = 0;
    }
    return id;
}
