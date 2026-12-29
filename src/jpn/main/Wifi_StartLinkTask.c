#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/*
 * Task_AllocMemory  a new task node
 * Task_ClearMemory  clears
 * Wifi_InitLinkTask  sets the link up
 * Wifi_UpdateLinkTask  one step
 */

extern int Wifi_ShutdownLink(TaskNode *node);                               /* shuts the link down */

/* Starts the task of the link if there is none. Returns the id of its node, or 0. */
unsigned long long Wifi_StartLinkTask(void) {
    LinkTask *task;
    unsigned long long id;
    LinkTask *running;

    running = Wifi_GetLinkTask();
    if (running != 0) {
        return running->node.id;
    }

    task = Task_AllocMemory(sizeof(LinkTask), 0x200000, 0x05000000);
    if (task != 0) {
        Task_ClearMemory(task, sizeof(LinkTask));
        id = Task_ScheduleNode(&task->node, 0x0500000000200000ULL, Wifi_UpdateLinkTask,
                               Wifi_ShutdownLink);
        if (id == 0 || Wifi_InitLinkTask(task) < 0) {
            Task_EndNode(&task->node);
            id = 0;
        }
    } else {
        id = 0;
    }
    return id;
}
