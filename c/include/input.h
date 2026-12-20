#ifndef DS_INPUT_H
#define DS_INPUT_H

#define MAX_INPUT 65535

int input_number(char *description, char error[]);
/* Both return memory from malloc(); the caller frees it. */
int *input_two_numbers(char *description, char error[]);
char *input_letters(char *description);

#endif
