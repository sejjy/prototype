#include <curses.h>
#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ESC '\033'

char *read_words(const char *fp);

int main(void)
{
	setlocale(LC_ALL, "");

	char *str = read_words("words.txt");
	if (str == NULL) {
		fprintf(stderr, "failed to read words.txt\n");
		return 1;
	}

	WINDOW *win = initscr();
	cbreak();
	noecho();
	keypad(win, TRUE);
	set_escdelay(25);

	start_color();
	use_default_colors();
	init_pair(1, COLOR_RED, -1);

	wattron(win, A_DIM);
	mvwprintw(win, 0, 0, "%s", str);
	wattroff(win, A_DIM);
	wmove(win, 0, 0);

	int ch;
	int chars_typed = 0;
	int words_typed = 0;
	int word_errors = 0;
	bool word_error = false;
	time_t time_start;
	int i = 0;

	for (;;) {
		if (chars_typed == 0)
			time_start = time(NULL);

		if ((ch = wgetch(win)) == ERR || ch == ESC) {
			endwin();
			fprintf(stderr, "interrupted\n");
			return 1;
		}

		if (ch == KEY_BACKSPACE) {
			if (chars_typed > 0) {
				wmove(win, 0, --chars_typed);
				i--;
			}
			continue;
		}

		wmove(win, 0, chars_typed++);

		if (ch != str[i]) {
			wattron(win, COLOR_PAIR(1));
			waddch(win, ch);
			wattroff(win, COLOR_PAIR(1));

			if (!word_error) {
				word_errors++;
				word_error = true;
			}
		} else {
			waddch(win, ch);
		}

		if (str[i++] == ' ') {
			words_typed++;
			word_error = false;
		}

		if (chars_typed >= strlen(str))
			break;
	}

	words_typed++;
	time_t time_end = time(NULL);

	// word-based formula:
	// https://www.indiatyping.com/index.php/typing-tips/typing-speed-calculation-formula
	int time_spent  = time_end - time_start;
	int raw_wpm     = words_typed / (time_spent / 60.0L);
	int net_wpm     = (words_typed - word_errors) / (time_spent / 60.0L);
	double accuracy = (net_wpm / (double)raw_wpm) * 100;

	endwin();

	printf("words:    %d\n",      words_typed);
	printf("time:     %ds\n",     time_spent);
	printf("raw wpm:  %d\n",      raw_wpm);
	printf("net wpm:  %d\n",      net_wpm);
	printf("accuracy: %.2lf%%\n", accuracy);

	return 0;
}

char *read_words(const char *fp)
{
	FILE *file = fopen(fp, "r");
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
