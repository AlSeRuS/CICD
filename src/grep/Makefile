SHELL := /bin/bash
FLAG =-c -Wall -Werror -Wextra -std=c11
FILE=./tests/cat.txt
FILES=./tests/*.txt
PATTERN=print
FPAT=./tests/pattern.txt

all: s21_grep test clean_part

s21_grep: s21_grep.o
	gcc s21_grep.o -o s21_grep

s21_grep.o: s21_grep.c
	gcc $(FLAG) s21_grep.c

test:
	-diff <(./s21_grep $(PATTERN) $(FILE)) <(grep $(PATTERN) $(FILE))
	-diff <(./s21_grep -e $(PATTERN) $(FILE)) <(grep -e $(PATTERN) $(FILE))
	-diff <(./s21_grep -i $(PATTERN) $(FILE)) <(grep -i $(PATTERN) $(FILE))
	-diff <(./s21_grep -v $(PATTERN) $(FILE)) <(grep -v $(PATTERN) $(FILE))
	-diff <(./s21_grep -s $(PATTERN) $(FILE)) <(grep -s $(PATTERN) $(FILE))
	-diff <(./s21_grep -n $(PATTERN) $(FILE)) <(grep -n $(PATTERN) $(FILE))
	-diff <(./s21_grep -c $(PATTERN) $(FILE)) <(grep -c $(PATTERN) $(FILE))
	-diff <(./s21_grep -l $(PATTERN) $(FILE)) <(grep -l $(PATTERN) $(FILE))
	-diff <(./s21_grep -h $(PATTERN) $(FILE)) <(grep -h $(PATTERN) $(FILE))
	-diff <(./s21_grep -f $(FPAT) $(FILE)) <(grep -f $(FPAT) $(FILE))
	-diff <(./s21_grep -o $(PATTERN) $(FILE)) <(grep -o $(PATTERN) $(FILE))
	-diff <(./s21_grep $(PATTERN) $(FILES)) <(grep $(PATTERN) $(FILES))
	-diff <(./s21_grep -e $(PATTERN) $(FILES)) <(grep -e $(PATTERN) $(FILES))
	-diff <(./s21_grep -i $(PATTERN) $(FILES)) <(grep -i $(PATTERN) $(FILES))
	-diff <(./s21_grep -v $(PATTERN) $(FILES)) <(grep -v $(PATTERN) $(FILES))
	-diff <(./s21_grep -s $(PATTERN) $(FILES)) <(grep -s $(PATTERN) $(FILES))
	-diff <(./s21_grep -n $(PATTERN) $(FILES)) <(grep -n $(PATTERN) $(FILES))
	-diff <(./s21_grep -c $(PATTERN) $(FILES)) <(grep -c $(PATTERN) $(FILES))
	-diff <(./s21_grep -l $(PATTERN) $(FILES)) <(grep -l $(PATTERN) $(FILES))
	-diff <(./s21_grep -h $(PATTERN) $(FILES)) <(grep -h $(PATTERN) $(FILES))
	-diff <(./s21_grep -f $(FPAT) $(FILES)) <(grep -f $(FPAT) $(FILES))
	-diff <(./s21_grep -o $(PATTERN) $(FILES)) <(grep -o $(PATTERN) $(FILES))
	
	-diff <(./s21_grep -e $(PATTERN) -i $(FILE)) <(grep -e $(PATTERN) -i $(FILE))
	-diff <(./s21_grep -ie $(PATTERN) $(FILE)) <(grep -ie $(PATTERN) $(FILE))
	-diff <(./s21_grep -vi $(PATTERN) $(FILE)) <(grep -vi $(PATTERN) $(FILE))
	-diff <(./s21_grep -sv $(PATTERN) $(FILE)) <(grep -sv $(PATTERN) $(FILE))
	-diff <(./s21_grep -ns $(PATTERN) $(FILE)) <(grep -ns $(PATTERN) $(FILE))
	-diff <(./s21_grep -cn $(PATTERN) $(FILE)) <(grep -cn $(PATTERN) $(FILE))
	# -diff <(./s21_grep -lc $(PATTERN) $(FILE)) <(grep -lc $(PATTERN) $(FILE))
	-diff <(./s21_grep -hl $(PATTERN) $(FILE)) <(grep -hl $(PATTERN) $(FILE))
	-diff <(./s21_grep -if $(FPAT) $(FILE)) <(grep -if $(FPAT) $(FILE))
	-diff <(./s21_grep -oh $(PATTERN) $(FILE)) <(grep -oh $(PATTERN) $(FILE))
	-diff <(./s21_grep -e $(PATTERN) -i $(FILES)) <(grep -e $(PATTERN) -i $(FILES))
	-diff <(./s21_grep -ie $(PATTERN) $(FILES)) <(grep -ie $(PATTERN) $(FILES))
	-diff <(./s21_grep -vi $(PATTERN) $(FILES)) <(grep -vi $(PATTERN) $(FILES))
	-diff <(./s21_grep -sv $(PATTERN) $(FILES)) <(grep -sv $(PATTERN) $(FILES))
	-diff <(./s21_grep -ns $(PATTERN) $(FILES)) <(grep -ns $(PATTERN) $(FILES))
	-diff <(./s21_grep -cn $(PATTERN) $(FILES)) <(grep -cn $(PATTERN) $(FILES))
	# -diff <(./s21_grep -lc $(PATTERN) $(FILES)) <(grep -lc $(PATTERN) $(FILES))
	-diff <(./s21_grep -hl $(PATTERN) $(FILES)) <(grep -hl $(PATTERN) $(FILES))
	-diff <(./s21_grep -hf $(FPAT) $(FILES)) <(grep -hf $(FPAT) $(FILES))
	-diff <(./s21_grep -ol $(PATTERN) $(FILES)) <(grep -ol $(PATTERN) $(FILES))

clean:
	rm -rf *.o *.out s21_grep

clean_part:
	rm -rf *.o
