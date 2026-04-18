#include "task.h"
#include "scheduler.h"
#include "management_functions.h"
#include "compatibility_functions.h"



task::task(void (*task_function)(), unsigned long time_to_start)
{
	lambda = task_function;
	start_task(time_to_start);
}


void task::run()
{
	lambda();
}
