#include <curses.h>
#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "read_file.h"

#define ESC       '\033'
#define ESC_DELAY  25
#define WORDS_TXT "words.txt"
#define COLOR_ERR  1
#define COLOR_DEF -1

int main(void)
{
	setlocale(LC_ALL, "");

	char *words = read_file(WORDS_TXT);
	if (words == NULL) {
		fprintf(stderr, "failed to read "WORDS_TXT"\n");
		return EXIT_FAILURE;
	}

	size_t cap = strlen(words);
	if (cap == 0) {
		fprintf(stderr, "no words to test\n");
		free(words);
		return EXIT_FAILURE;
	}

	char *input = malloc(cap);
	if (input == NULL) {
		fprintf(stderr, "failed to allocate input buffer\n");
		free(words);
		return EXIT_FAILURE;
	}

	WINDOW *win = initscr();
	cbreak();
	noecho();
	keypad(win, TRUE);
	set_escdelay(ESC_DELAY);

	int h, w;
	getmaxyx(win, h, w);
	int y = h / 2;
	int x = (w - cap) / 2;
	wattron(win, A_DIM);
	mvwprintw(win, y, x, "%s", words);
	wattroff(win, A_DIM);
	wmove(win, y, x);

	start_color();
	use_default_colors();
	init_pair(COLOR_ERR, COLOR_RED, COLOR_DEF);

	int ch;
	size_t i = 0;
	time_t time_start = 0;

	while (i < cap) {
		ch = wgetch(win);
		switch (ch) {
			case ERR:
			case ESC:
				endwin();
				fprintf(stderr, "exited\n");
				free(input);
				free(words);
				return EXIT_FAILURE;
			case KEY_BACKSPACE:
				if (i > 0) {
					i--;
					wmove(win, y, x + i);
					wattron(win, A_DIM);
					waddch(win, words[i]);
					wattroff(win, A_DIM);
					wmove(win, y, x + i);
				}
				continue;
			default:
				if (ch != words[i])
					wattron(win, COLOR_PAIR(COLOR_ERR));
				waddch(win, ch);
				if (ch != words[i])
					wattroff(win, COLOR_PAIR(COLOR_ERR));
				break;
		}

		if (!time_start)
			time_start = time(NULL);

		input[i++] = ch;
	}

	time_t time_end = time(NULL);
	int words_typed = 0;
	int word_errors = 0;
	bool word_error = false;

	for (i = 0; i < cap; i++) {
		if (!word_error && input[i] != words[i]) {
			word_errors++;
			word_error = true;
		}
		if (words[i] == ' ') {
			words_typed++;
			word_error = false;
		}
	}
	words_typed++;

	int time_spent  = (int)(time_end - time_start);
	double raw_wpm  = 0;
	double net_wpm  = 0;
	double accuracy = 0;

	if (time_spent > 0) {
		// word-based formula:
		// https://www.indiatyping.com/index.php/typing-tips/typing-speed-calculation-formula
		raw_wpm  = words_typed / (time_spent / 60.0);
		net_wpm  = (words_typed - word_errors) / (time_spent / 60.0);
		accuracy = (net_wpm / raw_wpm) * 100;
	}

	endwin();

	printf("words:    %d\n",      words_typed);
	printf("time:     %ds\n",     time_spent);
	printf("raw wpm:  %.2f\n",    raw_wpm);
	printf("net wpm:  %.2f\n",    net_wpm);
	printf("accuracy: %.2lf%%\n", accuracy);

	free(input);
	free(words);

	return EXIT_SUCCESS;
}
