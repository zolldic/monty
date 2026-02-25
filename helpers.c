#include "main.h"
#include <stdio.h>
#include <unistd.h>

/**
 * _error - prints an error message to stderr and exit the program
 * @msg: the main error message to display
 * @arg: optional argument to append to the message
 */

void _error(char *msg, char *arg)
{
	if (arg)
		fprintf(stderr, "%s %s\n", msg, arg);
	else
		fprintf(stderr, "%s\n", msg);

	exit(EXIT_FAILURE);
}

/**
 * _extract_lines - parses bytecode buffer and splits it into lines
 * @buffer: the complete bytecode read from file
 * Return: data_t structure containing:
 *	lines: array of line string pointers
 *	lines_count: total number of lines extracted
 */

data_t _extract_lines(char *buffer)
{
	data_t	d;
	char	*tokens;
	int		idx = 0;

	d.lines_count = 0;
	d.lines = (char **) malloc(sizeof(char *) * BUFFER);
	if (!d.lines)
		_error("Error: malloc failed", NULL);

	tokens = strtok(buffer, "\n");
	while (tokens != NULL)
	{
		d.lines[idx++] = tokens;
		d.lines_count++;
		tokens = strtok(NULL, "\n");
	}
	return (d);
}

/**
 * _extract_instructions - parses bytecode lines and extracts opcode details
 * @d: pointer to data_t structure containing the bytecode lines
 * Return: pointer to info_t structures array containing:
 *	opcode: the instruction name
 *	value: the instruction argument (for push) or NULL
 *	line_number: the line number in the original bytecode file
 */
info_t *_extract_instructions(data_t *d)
{
	info_t *codes;
	char *tokens;
	int idx = 0;

	codes = malloc(sizeof(info_t) * BUFFER);
	if (!codes)
		_error("Error: malloc failed", NULL);

	while (idx < d->lines_count)
	{
		tokens = strtok(d->lines[idx], " ");
		codes[idx].opcode = tokens;
		if (strcmp(codes[idx].opcode, "push") == 0)
			codes[idx].value = strtok(NULL, " ");
		else
			codes[idx].value = NULL;

		codes[idx].line_number = idx;
		idx++;
	}

	return (codes);
}
