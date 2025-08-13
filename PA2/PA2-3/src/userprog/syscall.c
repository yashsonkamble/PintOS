#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/vaddr.h"

// pa2-2 changes involves changes in this file
static void syscall_handler (struct intr_frame *);
int write (int fd, const void *buffer, unsigned size);
void exit (int status);

void
syscall_init (void) 
{
  intr_register_int (0x30, 3, INTR_ON, syscall_handler, "syscall");
}

static void
syscall_handler (struct intr_frame *f) 
{
  unsigned int *arg_0, *arg_1, *arg_2;
  unsigned int *stack_pointer = f->esp;
  is_valid_pointer(stack_pointer);
  int syscall_id = *stack_pointer;
  switch (syscall_id)
  {
    case SYS_WRITE:
      arg_0 = stack_pointer + 1;
      is_valid_pointer(arg_0);
      arg_1 = stack_pointer + 2;
      is_valid_pointer(arg_1);
      arg_2 = stack_pointer + 3;
      is_valid_pointer(arg_2);
      f->eax = write(*arg_0, (void *)*arg_1, *arg_2);
      break;
    case SYS_EXIT:
      arg_0 = stack_pointer + 1;
      is_valid_pointer(arg_0);
      exit(*arg_0);
      break;
  }
}

int write (int fd, const void *buffer, unsigned size) 
{
  putbuf(buffer, size);
  return size;
}

void exit (int status)
{
  struct thread *cur = thread_current ();
  if (cur->parent != NULL)
    cur->parent->exit_status = status;
  printf("%s: exit(%d)\n", thread_current ()->name, status);
  thread_exit();
}

void is_valid_pointer(void *ptr) {
  if (ptr == NULL || !is_user_vaddr (ptr) || pagedir_get_page(thread_current ()->pagedir, ptr) == NULL)
    exit(-1);
}