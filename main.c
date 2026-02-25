#include "main.h"
#include <unistd.h>

void _handler(data_t *data);

/**
 * main - Entry point for the Monty bytecode interpreter
 * @ac: number of arguments passed to the program
 * @av: array of command-line argument strings
 * Return: 0 on successful, exits with failure code on error
 */

int main(int ac, char **av)
{
	char	buffer[BUFFER];
	int		fd;
	data_t	data;

	if (ac == 1)
		_error("USAGE: monty file", NULL);

	fd = open(av[1], O_RDONLY);
	if (fd == -1)
		_error("Error: Can't open file", av[1]);

	read(fd, &buffer, BUFFER - 1);

	data = _extract_lines(buffer);

	_handler(&data);

	close(fd);
	free(data.lines);

	return (0);
}

/**
 * _handler - processes and executes all bytecode instructions on the stack
 * @data: pointer to data_t structure containing parsed bytecode lines
 */

void _handler(data_t *data)
{
	instruction_t instruction[INSTRUCTION_SIZE] = {

		{"push", _push},
		{"pall", _pall}
	};

	info_t *instruct;
	stack_t *stack;
	int x, y;

	stack = malloc(sizeof(stack_t *));
	if (!stack)
		_error("Error: malloc failed", NULL);


	instruct = _extract_instructions(data);

	for (x = 0; x < data->lines_count; x++)
		for (y = 0; y < INSTRUCTION_SIZE; y++)
			if (strcmp(instruct[x].opcode, instruction[y].opcode) == 0)
			{
				instruction[y].f(&stack, instruct[x].line_number);
			}

}
