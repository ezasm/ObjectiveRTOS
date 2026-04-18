#include "scheduler.h"
#include "runnable.h"
#include "compatibility_functions.h"

volatile unsigned long tick_counter = -1;
volatile runnable* first_task = nullptr;
volatile runnable* current_task = nullptr;
volatile void* stack_trace = nullptr;




void ORTOS_next_tick()
{
	//it is assumed that interrupts are disabled by default as interrupt handling code
	unsigned long tick_temp = ++tick_counter;
	if(stack_trace == nullptr) //checking if the scheduler is not working
	{
		if(first_task != nullptr && (long)(first_task->time_to_run - tick_temp) <= 0) //checking if there is a task to be done
		{
			//starting the scheduling process
			PUSH_CALLEE_SAVED_REGISTERS;
			stack_trace = get_stack_pointer(); 
			ENABLE_INTERRUPTS;
			
			do
			{
				//removing the task from the queue and running it
				current_task = first_task;
				first_task = first_task->next_obj;

				//checking whether the task requires restoring the task context or starting it from the beginning
				if(current_task->task_context == nullptr)
				{
					((runnable*)current_task)->run();
				}
				else
				{
					load_context(((runnable*)current_task)->task_context);
				}

				//the task then must:
				// - enqueue the task again with a new execution time
				// - delete itself
				// - nothing, to remain in memory for reading by other tasks

			} while (first_task != nullptr && (long)(first_task->time_to_run - tick_counter) <= 0);
			
			//no current tasks to run, end of scheduling process
			current_task = nullptr;
			stack_trace = nullptr;
			POP_CALLEE_SAVED_REGISTERS;
		}
	}
}



// ATTENTION !!!
//Before starting the scheduler_manual_run function, 
//you must be sure that interrupts are disabled and that this checking operation will be atomic
//Disabling interrupts is not added here for optimization reasons for 
//the interrupt system because interrupts are already disabled by default

// ADDITIONALLY:
//All local variables (and all register contents) in this function can be destroyed by 
//the running task (the task can forcefully return to the scheduler, bypassing the part of 
//the code restoring the register contents from the stack, the stack pointer will remain consistent)


/*
1. In the future, the Scheduler may be wrapped in a class. This will allow creating multiple scheduler instances, 
which would enable:
- assigning priorities to tasks (each scheduler instance could have its own priority),
- giving each scheduler its own independent interrupt source,
- implementing support for architectures with multi-core processors (each core could have its own scheduler).

However, on the AVR architecture, task prioritization would largely defeat the purpose, 
because a hardware interrupt will always be more responsive and precise than an RTOS with task prioritization.
In this regard, this library will work very well together with interrupts, since stack overflow is unlikely.


2. It is also planned to add a watchdog timer that will monitor whether a task runs for too long.
If the time limit is exceeded, the task will be forcibly preempted (bypassing the ABI convention) 
in order to allow other tasks to execute.
*/
