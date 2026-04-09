#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct options {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
} opt;

void parser(int argc, char *argv[], opt *opts);
int reader(char *argv[], opt options);

int main(int argc, char *argv[]) {
  opt opts = {0};
  int error = 0;
  parser(argc, argv, &opts);
  for (; optind < argc && !error; optind++) {
    error = reader(argv, opts);
  }
  return 0;
}

void parser(int argc, char *argv[], opt *opts) {
  static struct option long_options[] = {{"number-nonblank", 0, 0, 'b'},
                                         {"number", 0, 0, 'n'},
                                         {"squeeze-blank", 0, 0, 's'},
                                         {0, 0, 0, 0}};
  int op;
  int option_index;
  while ((op = getopt_long(argc, argv, "+benstvET", long_options,
                           &option_index)) != -1) {
    switch (op) {
      case 'b':
        opts->b = 1;
        continue;
      case 'e':
        opts->e = 1;
        opts->v = 1;
        continue;
      case 'n':
        opts->n = 1;
        continue;
      case 's':
        opts->s = 1;
        continue;
      case 'v':
        opts->v = 1;
        continue;
      case 't':
        opts->t = 1;
        opts->v = 1;
        continue;
      case 'E':
        opts->e = 1;
        continue;
      case 'T':
        opts->t = 1;
        continue;
      default:
        printf("usage: cat [-benstvET] [file ...]\n");
    }
  }
}

int reader(char *argv[], opt opts) {
  FILE *f = fopen(argv[optind], "r");
  int error = 0;
  if (!f) {
    printf("%s: %s: No such file or directory\n", argv[0], argv[optind]);
    error++;
  }
  char cur;
  char prev = '0';
  char preprev = '0';
  int count_str = 1;
  int counter = 0;
  int print;
  while ((cur = fgetc(f)) != EOF && !error) {
    print = 1;
    if (opts.s && (cur == prev) && (cur == '\n') && (preprev == prev)) {
      print = 0;
    }
    if (opts.b && !counter && (cur != '\n') && print)
      printf("%6d\t", count_str++);
    if (opts.n && !counter && !opts.b && print) printf("%6d\t", count_str++);
    if (opts.e && (cur == '\n') && print) {
      if (!counter && opts.b) printf("%6c\t", ' ');
      printf("$");
    }
    if (opts.v && (cur != '\n') && (cur != '\t')) {
      if (cur > 0 && cur <= 31) {
        putchar('^');
        cur += 64;
      } else if (cur == 127) {
        putchar('^');
        cur = '?';
      }
    }
    if (opts.t && (cur == '\t')) {
      putchar('^');
      cur = 'I';
    }
    if (print) printf("%c", cur);
    counter++;
    preprev = prev;
    prev = cur;
    if (cur == '\n') counter = 0;
  }
  if (f) fclose(f);
  return error;
}
