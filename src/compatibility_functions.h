//#ifndef compatibility_functions_h
//#define compatibility_functions_h

/*
This file is intended to provide easy extension of the library's compatibility with other architectures and compilers, 
and this file is intended to find from the folder those helper functions that will be used by this library.
What functions need to be defined can be found in the original file: compatibility_functions/ortos_AVR_ATmega.h 
*/

#if defined(__AVR__)
	#include "compatibility_functions/ortos_AVR_ATmega.h"
#else
	#warning "This library may not work correctly with this microcontroller architecture."
	#include "compatibility_functions/ortos_AVR_ATmega.h"
#endif


//#endif
