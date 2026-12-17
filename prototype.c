#include <curses.h>
#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "read_file.h"

#define ESC '\033'
#define WORDS_TXT "words.txt"

int main(void)
{
	setlocale(LC_ALL, "");

	char *words = read_file(WORDS_TXT);
	if (words == NULL) {
		fprintf(stderr, "failed to read "WORDS_TXT"\n");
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
	mvwprintw(win, 0, 0, "%s", words);
	wattroff(win, A_DIM);
	wmove(win, 0, 0);

	int ch;
	int cap = strlen(words);
	char input[cap];
	int i = 0;
	time_t time_start = 0;

	for (;;) {
		ch = wgetch(win);
		if (ch == ERR || ch == ESC) {
			endwin();
			fprintf(stderr, "test interrupted\n");
			return 1;
		}
		if (ch == KEY_BACKSPACE) {
			if (i > 0) {
				wmove(win, 0, --i);
				wattron(win, A_DIM);
				waddch(win, words[i]);
				wattroff(win, A_DIM);
				wmove(win, 0, i);
			}
			continue;
		}
		if (ch == words[i]) {
			waddch(win, ch);
		} else {
			wattron(win, COLOR_PAIR(1));
			waddch(win, ch);
			wattroff(win, COLOR_PAIR(1));
		}

		if (!time_start)
			time_start = time(NULL);

		input[i++] = ch;

		if (i >= cap)
			break;
	}
	
	time_t time_end = time(NULL);
	int words_typed = 0;
	int word_errors = 0;
	bool word_error = false;

	for (i = 0; i < cap; i++) {
		if (input[i] != words[i]) {
			if (!word_error) {
				word_errors++;
				word_error = true;
			}
		}
		if (words[i] == ' ') {
			words_typed++;
			word_error = false;
		}
	}
	words_typed++;

	// word-based formula:
	// https://www.indiatyping.com/index.php/typing-tips/typing-speed-calculation-formula
	int time_spent  = (int)(time_end - time_start);
	int raw_wpm     = words_typed / (time_spent / 60.0L);
	int net_wpm     = (words_typed - word_errors) / (time_spent / 60.0L);
	double accuracy = (net_wpm / (double)raw_wpm) * 100;

	endwin();

	// printf("time start:  %d\n",    (int)time_start);
	// printf("time end:    %d\n",    (int)time_end);
	// printf("time spent:  %d\n",    time_spent);
	// printf("words typed: %d\n",    words_typed);
	// printf("word errors: %d\n",    word_errors);
	printf("words:    %d\n",      words_typed);
	printf("time:     %ds\n",     time_spent);
	printf("raw wpm:  %d\n",      raw_wpm);
	printf("net wpm:  %d\n",      net_wpm);
	printf("accuracy: %.2lf%%\n", accuracy);

	return 0;
}
