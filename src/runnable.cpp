#include "runnable.h"
#include "scheduler.h"
#include "management_functions.h"


runnable::runnable()
{
	time_to_run = tick_counter;
	next_obj = nullptr;
	task_context = nullptr;
}


void runnable::start_task(unsigned long delay)
{
	time_to_run += delay;
	add_task_to_queue(this);
}


runnable::~runnable()
{
	remove_task_from_queue(this);
	if(task_context != nullptr)
		delete[] task_context;
}

