/*
# Destructor in C

__attribute__((cleanup(func))) is a compiler extension in GCC 
and Clang that automatically runs a specified function when a 
local variable goes out of scope. It brings RAII-style (Resource 
Acquisition Is Initialization) resource management to C, allowing 
you to automatically free memory, close files, or unlock mutexes 
without repetitive goto cleanup chains.

How It Works

When a variable declared with this attribute exits its lexical 
block (via normal execution, an early return, break, or continue),
the compiler injects a call to func:
• Function Signature. The cleanup function must return void and 
  accept a single argument: a pointer to the variable's type. For 
  example, if your variable is char *ptr, func must take char **.
• Storage Duration. It only works on automatic (stack-allocated) 
  local variables. You cannot apply it to function parameters or 
  static/global variables.
• Execution Order. If multiple variables in the same scope have 
  cleanup attributes, their cleanup functions run in reverse order 
  of declaration (LIFO—last declared, first cleaned up).

# Common Pitfalls & Best Practices

• Always initialize your variables. If a function exits early 
  before an uninitialized __attribute__((cleanup)) pointer is 
  assigned a valid address, the cleanup function will still run 
  on the garbage stack value and crash your program. Always 
  initialize pointers to NULL.
• Returning ownership. Cleanup runs unconditionally on every 
  scope exit, including successful returns. If you need to return 
  an allocated pointer to the caller, assign it to a temporary 
  variable and set the cleanup-tracked pointer to NULL before 
  returning.
• Avoid void ** casts for generic wrappers. While projects like 
  systemd use a single void * helper (free(*(void **)p)), one 
  commenter on Stack Overflow notes that casting T ** to void ** 
  violates strict aliasing rules and is technically undefined 
  behavior in standard C. Type-specific wrappers (or _Generic 
  macros) are safer.
• Portability. This is a GNU extension supported by GCC, Clang, 
  and Intel's ICC, as detailed in the GCC Function Attributes 
  documentation. It is not part of the ISO C standard and will 
  not compile on MSVC.
*/

#include <stdio.h>
#include <stdlib.h>

// Cleanup function receives a pointer to the variable (char **)
void free_str(char **ptr) {
  if (ptr && *ptr) {
    printf("Cleaning up: %s\n", *ptr);
    free(*ptr);
    *ptr = NULL;
  }
}

// Helper macro to make declarations cleaner
#define autofree __attribute__((cleanup(free_str)))

void example(int fail_early) {
  // Always initialize variables to avoid freeing garbage pointers on early return
  autofree char *msg = malloc(32);
  if (!msg) return;

  snprintf(msg, 32, "Hello, automatic cleanup!");

  if (fail_early) {
    return; // free_str(&msg) is automatically called here
  }

  printf("%s\n", msg);
  // free_str(&msg) is also automatically called here at the end of scope
}

int main(void) {
  example(0);

  example(1);

  return 0;
}
