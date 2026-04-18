#ifndef scheduler_h
#define scheduler_h

#include "compatibility_functions.h"
#include "runnable.h"


//Measures the current time in ticks.
extern volatile unsigned long tick_counter;

//Pointer to the first task in the queue.
extern volatile runnable* first_task;

//The task that the scheduler is currently executing.
extern volatile runnable* current_task;

//DO NOT MODIFY!! 
//Stack pointer measurement made by scheduler, 
//so that the context saver function can know how much stack the task has used
extern volatile void* stack_trace;




//Moves the scheduler to the next step and executes the tasks if they are available at this time.
//Note that interrupts must be disabled before calling this function. 
//Interrupts may remain enabled after this function has completed execution.
extern "C" void ORTOS_next_tick() SCHEDULER_RUN_FUNCTION_ATTRIBUTE;


#endif
