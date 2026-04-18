#ifndef runnable_h
#define runnable_h



class runnable
{
public:
	//This method is used to implement a task in the child class
	virtual void run() = 0;

	runnable* next_obj;
	unsigned long time_to_run;
	char* task_context;


	//Does nothing, the child class must use the start method to start executing the task.
	runnable();

	//The destructor will remove the task from the list if it is in it.
	virtual ~runnable();

	//Adds a task to the queue with the given start delay in ticks (optional).
	void start_task(unsigned long delay = 0);
};


#endif
