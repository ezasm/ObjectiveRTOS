#ifndef management_functions_h
#define management_functions_h

#include "runnable.h"


//Adds a task to the queue
void add_task_to_queue(runnable* task);

//Removes a task from the queue
void remove_task_from_queue(runnable* task);

//Checks if the task is in the queue
bool is_task_enqueued(runnable* task);

//Checks if the task has been completed, a completed task is understood as one that is not in the queue
bool is_task_finished(runnable* task);



//Adds the currently executed task to the task queue with information about the new call time, and then ends the task, 
//after this function the rest of the code will not be executed
void rerun_task(unsigned long tick);

//Remembers the context and location of the task, executes the delay, and then returns to continue the task after some time
void delay_task(unsigned long tick);

//Forcefully ends the task at this point, after this function the rest of the code will not be executed
void end_task();

//NOTE: only intended for very short delays where context switching takes too long,
//executes a delay without switching to other tasks, but blocks the execution of other tasks
void delay_and_do_nothing(unsigned long tick);

//Faster version of delay_and_do_nothing that doesn't check and save the timestamp, uses the char type for better performance
void delay_short(unsigned char tick);

//Remembers the current time from which the delay functions are to refer,
//by default it is the time since the last delay or rerun function was executed
void time_stamp();


#endif
