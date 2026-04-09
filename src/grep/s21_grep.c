#define _GNU_SOURCE
#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct options {
  int i;
  int e;
  int n;
  int c;
  int l;
  int v;
  int s;
  int h;
  int f;
  int o;
  int files;
  char pattern[10000];
  int len_pat;
} opt;

int parser(int argc, char *argv[], opt *opts);
int reader(char *argv[], opt opts);
void str_pattern(opt *opts, char *pattern);
int read_pat(opt *opts, char *fil);
void search_match(regex_t *reg, char *str, char *argv[], opt opts);
void print_str(char *str, int len);

int main(int argc, char *argv[]) {
  opt opts = {0};
  int error = parser(argc, argv, &opts);
  for (; optind < argc && !error; optind++) {
    error = reader(argv, opts);
  }
  return 0;
}

int parser(int argc, char *argv[], opt *opts) {
  int op;
  int error = 0;
  while ((op = getopt(argc, argv, "e:ivclnhsf:o")) != -1 && !error) {
    switch (op) {
      case 'i':
        opts->i = REG_ICASE;
        continue;
      case 'e':
        opts->e = 1;
        str_pattern(opts, optarg);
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
      case 'c':
        opts->c = 1;
        continue;
      case 'h':
        opts->h = 1;
        continue;
      case 'f':
        opts->f = 1;
        error = read_pat(opts, optarg);
        if (error) op = 0;
        continue;
      case 'o':
        opts->o = 1;
        continue;
      case 'l':
        opts->l = 1;
    }
  }
  if (opts->len_pat == 0 && !error) {
    str_pattern(opts, argv[optind]);
    optind++;
  }
  if (optind < (argc - 1) && !error) opts->files = 1;
  return error;
}

int reader(char *argv[], opt opts) {
  char *str = 0;
  regex_t reg;
  int error = regcomp(&reg, opts.pattern, REG_EXTENDED | opts.i);
  if (error) printf("Error %d\n", error);
  FILE *f = fopen(argv[optind], "r");
  if (!opts.s && !f) printf("No such file or directory\n");
  if (f && error) fclose(f);
  if (!f) error++;
  if (f && !error) {
    size_t mstr = 0;
    int len, res;
    int str_counter = 0;
    int match_count = 0;
    while ((len = getline(&str, &mstr, f)) != -1) {
      res = regexec(&reg, str, 0, NULL, 0);
      str_counter++;
      if ((!res && opts.v) || (!opts.v && res)) continue;
      match_count++;
      if (opts.c || opts.l) continue;
      if (opts.files && !opts.h) printf("%s:", argv[optind]);
      if (opts.n) printf("%d:", str_counter);
      if (opts.o) search_match(&reg, str, argv, opts);
      if (!opts.o) print_str(str, len);
    }
    if (opts.files && opts.c) printf("%s:", argv[optind]);
    if (opts.c && !opts.l) printf("%d\n", match_count);
    if (opts.l && opts.c) match_count ? printf("1\n") : printf("0\n");
    if (opts.l && match_count) printf("%s\n", argv[optind]);
    fclose(f);
    regfree(&reg);
    free(str);
  }
  return error;
}

void print_str(char *str, int len) {
  for (int i = 0; i < len; i++) {
    putchar(str[i]);
  }
  if (str[len - 1] != '\n') putchar('\n');
}

void str_pattern(opt *opts, char *pattern) {
  if (opts->len_pat != 0) {
    strcat(opts->pattern + opts->len_pat, "|");
    opts->len_pat++;
  }
  opts->len_pat += sprintf(opts->pattern + opts->len_pat, "(%s)", pattern);
}

int read_pat(opt *opts, char *fil) {
  int error = 0;
  FILE *f = fopen(fil, "r");
  if (!f) {
    if (!opts->s) printf("No such file or directory\n");
    error++;
  }
  if (!error) {
    char *str = 0;
    size_t mstr = 0;
    int read = 0;
    while ((read = getline(&str, &mstr, f)) != -1) {
      if (str[read - 1] == '\n') {
        str[read - 1] = '\0';
      }
      str_pattern(opts, str);
    }
    fclose(f);
    free(str);
  }
  return error;
}

void search_match(regex_t *reg, char *str, char *argv[], opt opts) {
  regmatch_t match;
  int count = 0;
  int sovp = 0;
  while (1) {
    int result = regexec(reg, str + count, 1, &match, 0);
    if (result != 0) break;
    if (sovp && opts.files) printf("%s:", argv[optind]);
    for (int i = match.rm_so; i < match.rm_eo; i++) {
      putchar(str[i + count]);
    }
    putchar('\n');
    count += match.rm_eo;
    sovp++;
  }
}