#ifndef GAME_TASK_MEMORY_H_
#define GAME_TASK_MEMORY_H_

/* Only the size is forwarded to the allocator. */
extern void *Task_AllocMemory(int size, int unused1, int unused2);
extern void Task_ClearMemory(void *self, int n);

#endif /* GAME_TASK_MEMORY_H_ */
