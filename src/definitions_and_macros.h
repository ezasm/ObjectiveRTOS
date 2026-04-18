#ifndef definitions_and_macros_h
#define definitions_and_macros_h


/*
#ifndef SCHEDULER_TICKS_PER_SECOND
	#warning "Please define SCHEDULER_TICKS_PER_SECOND to correctly calculate scheduler tick times."
#endif
*/

#define SECONDS(x)		((long)(x) * SCHEDULER_TICKS_PER_SECOND / 1)
#define MILLISECONDS(x)	((long)(x) * SCHEDULER_TICKS_PER_SECOND / 1000)
#define MICROSECONDS(x)	((long)(x) * SCHEDULER_TICKS_PER_SECOND / 1000000)


#endif
