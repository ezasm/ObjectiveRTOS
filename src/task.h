#ifndef task_h
#define task_h

#include "runnable.h"


class task : public runnable
{
public:
	void (*lambda)();
	//the constructor takes a pointer to the function it is to execute, 
	//the second parameter is responsible for the delay after which the function is to be executed (optional)
	task(void (*task_function)(), unsigned long time_to_start = 0);

	//nothing to do
	void run();
};


#endif
