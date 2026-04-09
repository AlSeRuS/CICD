SHELL := /bin/bash
FLAG =-c -Wall -Werror -Wextra -std=c11
FILE=text.txt

all: s21_cat test clean_part

s21_cat: s21_cat.o
	gcc s21_cat.o -o s21_cat

s21_cat.o: s21_cat.c
	gcc $(FLAG) s21_cat.c

test:
	-diff <(./s21_cat $(FILE)) <(cat $(FILE))
	-diff <(./s21_cat -b $(FILE)) <(cat -b $(FILE))
	-diff <(./s21_cat -e $(FILE)) <(cat -e $(FILE))
	-diff <(./s21_cat -n $(FILE)) <(cat -n $(FILE))
	-diff <(./s21_cat -s $(FILE)) <(cat -s $(FILE))
	-diff <(./s21_cat -t $(FILE)) <(cat -t $(FILE))
	-diff <(./s21_cat -v $(FILE)) <(cat -v $(FILE))
	-diff <(./s21_cat -T $(FILE)) <(cat -t $(FILE))
	-diff <(./s21_cat -E $(FILE)) <(cat -e $(FILE))
	-diff <(./s21_cat --squeeze-blank $(FILE)) <(cat -s $(FILE))
	-diff <(./s21_cat --number $(FILE)) <(cat -n $(FILE))
	-diff <(./s21_cat --number-nonblank $(FILE)) <(cat -b $(FILE))
	# -diff <(./s21_cat -tsnbe $(FILE)) <(cat -tsnbe $(FILE))

clean:
	rm -rf *.o *.out s21_cat

clean_part:
	rm -rf *.o