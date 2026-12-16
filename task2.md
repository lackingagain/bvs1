## Task 2
**Inspection** 
 1. In *context.h*, which CPU registers are represented by struct context
    ra, sp, s[0], ..., s[11]
 2. In *context.S*, which registers are saved from the current execution and restored for the next execution?
    ra, sp, s[0], ..., s[11]
 3. In the Makefile, which variable names the provided process library, and where is that library added to the final linker command?
 4. Which two process source/interface files are deliberately absent from the branch?
hello-bvs1.c & libprocess.c

## Task 4
**Prediction**
char value[] = "BVS1";

first: 
    swap value[0] and value[1]
yield
    swap value[2] and value[3]

inital value:       "BVS1"
value before yield: "VBS1"
final value:        "CB1S"

## Task 5
**Helper**
After the process is resumed, where should execution continue inside permute()?
Right after the process_yield() at 'tmp = value[2];'

## Task 9
 1. Which stack is active while worker() and permute() are running?

 2. Which application calls are still active when permute() yields?
 3. Where does the local array value live while those calls are active?
 4. What does the saved process sp reconnect the CPU to?
 5. What role does the saved process ra play when the process is resumed?
 6. Why is preserving the stack alone no:qt enough to resume the same execution?
