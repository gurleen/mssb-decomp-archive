#ifndef __STATIC_TASK_H_
#define __STATIC_TASK_H_

#include "mssbTypes.h"

// Defined in task_queue.c. Kept apart from task_queue.h because most files view gCurrentTask through their own task type.
// InsertQueue returns the new QueueTask, whose work area starts at 0x14.
void* InsertQueue(void (*func)(void), u16 priority);
void RemoveQueue(void);

#endif // !__STATIC_TASK_H_
