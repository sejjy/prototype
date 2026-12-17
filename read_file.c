#include <stdio.h>
#include <stdlib.h>
#include "read_file.h"

char *read_file(const char *filename)
{
	FILE *file = fopen(filename, "r");
	if (file == NULL)
		return NULL;

	size_t cap = 256;
	char *str = malloc(cap);
	if (str == NULL) {
		fclose(file);
		return NULL;
	}

	int ch;
	size_t len = 0;
	while ((ch = fgetc(file)) != EOF && ch != '\n') {
		if (len + 1 >= cap) {
			cap *= 2;
			char *tmp = realloc(str, cap);
			if (tmp == NULL) {
				free(str);
				fclose(file);
				return NULL;
			}
			str = tmp;
		}
		str[len++] = (char)ch;
	}
	str[len] = '\0';

	fclose(file);

	return str;
}
