#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>


#define BUFFER 1024
#define INSTRUCTION_SIZE 2


/**
 * struct stack_s - doubly linked list representation of a stack (or queue)
 * @n: integer
 * @prev: points to the previous element of the stack (or queue)
 * @next: points to the next element of the stack (or queue)
 *
 * Description: doubly linked list node structure
 * for stack, queues, LIFO, FIFO
 */
typedef struct stack_s {
  int n;
  struct stack_s *prev;
  struct stack_s *next;
} stack_t;

/**
 * struct instruction_s - opcode and its function
 * @opcode: the opcode
 * @f: function to handle the opcode
 *
 * Description: opcode and its function
 * for stack, queues, LIFO, FIFO
 */
typedef struct instruction_s {
  char *opcode;
  void (*f)(stack_t **stack, unsigned int line_number);
} instruction_t;

/**
 * struct data_s - lines buffer and its counts
 * @lines: the lines of .m monty instructions file
 * @lines_counts - count of the line in the file
 *
 * Description: a structure for lines in a file
 *	and the total count of it
 */

typedef struct data_s {
	char **lines;
	int lines_count;
} data_t;

typedef struct info {
	char *opcode;
	char *value;
	unsigned int line_number;


} info_t;


void _error(char *msg, char *arg);
data_t _extract_lines(char *buffer);
info_t *_extract_instructions(data_t *d);

void _pall(stack_t **stack, unsigned int line_number);
void _push(stack_t **stack, unsigned int line_number);

#endif 
