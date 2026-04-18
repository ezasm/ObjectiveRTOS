#include "management_functions.h"
#include "runnable.h"
#include "scheduler.h"
#include "compatibility_functions.h"


void add_task_to_queue(runnable* task)
{
	if(is_task_enqueued(task))
		return;
	if(first_task == nullptr || (long)(first_task->time_to_run - tick_counter) > (long)(task->time_to_run - tick_counter))
	{
		task->next_obj = (runnable*)first_task;
		first_task = task;
		return;
	}
	runnable* temp_task = (runnable*)first_task;
	while(temp_task->next_obj != nullptr && 
		 (long)(temp_task->next_obj->time_to_run - tick_counter) <= (long)(task->time_to_run - tick_counter))
		temp_task = temp_task->next_obj;
	task->next_obj = temp_task->next_obj;
	temp_task->next_obj = task;
}

void remove_task_from_queue(runnable* task)
{
	if(first_task == task)
	{
		first_task = task->next_obj;
		return;
	}
	runnable* temp_task = (runnable*)first_task;
	while(true)
	{
		if(temp_task == nullptr)
			return;
		if(temp_task->next_obj == task)
			break;
		temp_task = temp_task->next_obj;
	}
	temp_task->next_obj = task->next_obj;
}


bool is_task_enqueued(runnable* task)
{
	runnable* temp_task = (runnable*)first_task;
	while(temp_task != nullptr)
	{
		if(temp_task == task)
			return true;
		temp_task = temp_task->next_obj;
	}
	return false;
}

bool is_task_finished(runnable* task)
{
	return !is_task_enqueued(task);
}




void time_stamp()
{
	runnable* temp_task = (runnable*)current_task;
	if(temp_task == nullptr)
		return;
	temp_task->time_to_run = tick_counter;
}

void delay_short(unsigned char tick)
{
	unsigned char start = tick_counter;
	while(tick_counter - start < tick);
}

void delay_and_do_nothing(unsigned long tick)
{
	runnable* temp_task = (runnable*)current_task;
	unsigned long start;
	if(temp_task == nullptr)
	{
		start = tick_counter;
	}
	else
	{
		start = current_task->time_to_run;
		current_task->time_to_run += tick;
	}
	while(tick_counter - start < tick);
}


void rerun_task(unsigned long tick)
{
	runnable* temp_task = (runnable*)current_task;
	if(temp_task == nullptr)
	{
		delay_and_do_nothing(tick);
		return;
	}
	temp_task->time_to_run += tick;
	add_task_to_queue(temp_task);
	end_task();
}

void delay_task(unsigned long tick)
{
	runnable* temp_task = (runnable*)current_task;
	if(temp_task == nullptr)
	{
		delay_and_do_nothing(tick);
		return;
	}
	temp_task->time_to_run += tick;

	//so the scheduler does not have a mechanism for preempting tasks, 
	//placing a function here that adds a task to the queue before saving the task context is SAFE because 
	//the next task will be executed when this task will be finished
	add_task_to_queue(temp_task);

	//the function itself allocates space on the heap, saves the task context there and returns to the scheduler
	save_context(temp_task->task_context, (void*)stack_trace);
}

void end_task()
{
	void* temp_ptr = (void*)stack_trace;
	if(temp_ptr != nullptr)
		set_stack_pointer(temp_ptr);
}
