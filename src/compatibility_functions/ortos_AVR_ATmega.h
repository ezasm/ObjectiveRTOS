#ifndef ortos_AVR_ATmega_h
#define ortos_AVR_ATmega_h



extern "C"
{
	//returns the value of the stack pointer
	void* get_stack_pointer();

	//sets the stack pointer to the given value
	void set_stack_pointer(void*);

	//restores the context and returns to the task, and also clears the contents of allocated memory on the heap
	void load_context(char*& task_context);

	//calculates the stack used by the task, allocates new space on the heap, and saves the task's context there
	//program flow returns to the location the stack pointer was pointing at.
	void save_context(char*& task_context, void* stack_trace);
}

#define SCHEDULER_RUN_FUNCTION_ATTRIBUTE __attribute__((used))
#define ENABLE_INTERRUPTS asm("sei\n")
#define DISABLE_INTERRUPTS asm("cli\n")
#define PUSH_CALLEE_SAVED_REGISTERS asm( \
	"push r2\n" \
	"push r3\n" \
	"push r4\n" \
	"push r5\n" \
	"push r6\n" \
	"push r7\n" \
	"push r8\n" \
	"push r9\n" \
	"push r10\n" \
	"push r11\n" \
	"push r12\n" \
	"push r13\n" \
	"push r14\n" \
	"push r15\n" \
	"push r16\n" \
	"push r17\n" \
	"push r28\n" \
	"push r29\n" \
)
#define POP_CALLEE_SAVED_REGISTERS asm( \
	"pop r29\n" \
	"pop r28\n" \
	"pop r17\n" \
	"pop r16\n" \
	"pop r15\n" \
	"pop r14\n" \
	"pop r13\n" \
	"pop r12\n" \
	"pop r11\n" \
	"pop r10\n" \
	"pop r9\n" \
	"pop r8\n" \
	"pop r7\n" \
	"pop r6\n" \
	"pop r5\n" \
	"pop r4\n" \
	"pop r3\n" \
	"pop r2\n" \
)


/*
In the AVR function calling convention, the function being called can:

r0 		- can destroy
r1 		- always 0
r2-r17 	- must be restored if used
r18-r27	- can destroy
r28-r29	- must be restored if used
r30-r31	- can destroy

And that it is not an interrupt, but a function call, so some registers do not need to be saved at all to keep the task context
For correct operation, it is enough to save only these registers:
r2-r17
r28-r29
Which gives a total of 18 bytes to save the registers to restore the task context

The flags theoretically don't need to be restored either, unless you want to preserve the interrupt flag. 
However, the interrupt flag should always be on during task execution. 
So the flags don't need to be preserved either - it's not an interrupt

And this is the advantage of this system - the system does not interrupt the execution of tasks. 
It is the task that decides when it can be interrupted, so when the context of the task is the smallest.
*/

/*
task_context structure:
	registers		(on AVR ATmega: 18 bytes)
	stack_size		(unsigned int:   2 bytes)
	stack			(dynamically dependent)

BASE_CONTEXT_SIZE -> 18 + 2 = 20
*/





/*
Theoretically, it is possible to save an additional 2 bytes for each task context (for the AVR architecture).

Each array allocated using the malloc function contains meta information about the size of the allocated memory block. 
This memory block is usually the same size as the declared memory size intended to be allocated. 
Therefore, this information can be used to determine the previously specified value to be allocated.

However, there are exceptions to this rule. If a free memory block cannot be divided 
into two smaller ones so that the second block has space for its meta information (minimum 4 bytes required), 
the block will not be divided, and the free memory space will be included in the size of the allocated memory block. 
In this situation, the block size can be up to 3 bytes larger than the intended memory size. 
Therefore, this information cannot be read in this form to read the size of the allocated array.

However, for AVR microcontrollers, the block size is specified in 16 bits, which is excessive. 
For the ATmega328P microcontroller, which has 2 KB of RAM, only 11 bits are sufficient. 
The remaining bits could be used to store other metainformation, such as the difference between 
the size of the allocated array and the size of the allocated memory block, 
and based on this, determine the original size of the allocated array. 
Therefore, it would be possible to use 2 of 5 bits and store metainformation about this difference.

Unfortunately, this would require modifications to the malloc and free functions in the stdlib library, 
which would be insensitive to other metainformation contained in these 2 bytes. 
This would require significant work to achieve and thoroughly test. But it is possible.
It's a pity that defining a working sizeof function for arrays is not standard. :(
*/



#endif
