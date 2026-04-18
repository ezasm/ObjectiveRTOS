//Itanium C++ ABI - Name Mangling
.extern _Znaj  //void* operator new[](unsigned int size)
.extern _ZdaPv //void operator delete[](void* ptr)

//information on how much memory should be allocated to store only registers (task context without stack)
#define BASE_CONTEXT_SIZE 20



.global get_stack_pointer
get_stack_pointer:
    in r24, 0x3D //__SP_L__
    in r25, 0x3E //__SP_H__
    ret

.global set_stack_pointer
set_stack_pointer:
    out 0x3E, r25 //__SP_H__
    out 0x3D, r24 //__SP_L__
    ret



//void load_context(char*& task_context);
.global load_context
load_context:
	//get *task_context, and **task_context = nullptr
	movw r30, r24
	ldd r24, Z+0
	ldd r25, Z+1
	std Z+0, r1
	std Z+1, r1

	//registers restore
	movw r30, r24
	ld r2, Z+
	ld r3, Z+
	ld r4, Z+
	ld r5, Z+
	ld r6, Z+
	ld r7, Z+
	ld r8, Z+
	ld r9, Z+
	ld r10, Z+
	ld r11, Z+
	ld r12, Z+
	ld r13, Z+
	ld r14, Z+
	ld r15, Z+
	ld r16, Z+
	ld r17, Z+
	ld r28, Z+
	ld r29, Z+

	//load stack size
	ld r26, Z+
	ld r27, Z+

	//stack restore
	add r30, r26
	adc r31, r27
1:	sbiw r26, 1
	brcs 1f
	ld r23, -Z
	push r23
	rjmp 1b
1:	
	//call void operator delete[](void* ptr)
	call _ZdaPv

	ret



//void save_context(char*& task_context, void* stack_trace);
.global save_context
save_context:
	push r25
	push r24 //**task_context

	rcall get_stack_pointer //only modifies r24, r25

	//get stack size
	adiw r24, 4 //fix: 2 from push + 2 for return to scheduler
	sub r22, r24
	sbc r23, r25 //stack size = stack_trace pointer - current stack pointer

	push r23
	push r22 //stack size

	//get context size
	movw r24, r22
	adiw r24, BASE_CONTEXT_SIZE //BASE_CONTEXT_SIZE = 20

	//call void* operator new[](unsigned int size)
	call _Znaj

	pop r26
	pop r27 //stack size
	pop r30
	pop r31 //**task_context

	//save pointer in **task_context
	std Z+0, r24
	std Z+1, r25

	//registers copy
	movw r30, r24
	st Z+, r2
	st Z+, r3
	st Z+, r4
	st Z+, r5
	st Z+, r6
	st Z+, r7
	st Z+, r8
	st Z+, r9
	st Z+, r10
	st Z+, r11
	st Z+, r12
	st Z+, r13
	st Z+, r14
	st Z+, r15
	st Z+, r16
	st Z+, r17
	st Z+, r28
	st Z+, r29

	//save stack size
	st Z+, r26
	st Z+, r27

	//stack copy
1:	sbiw r26, 1
	brcs 1f
	pop r23
	st Z+, r23
	rjmp 1b

1:	ret


