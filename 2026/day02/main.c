#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static char *evil_path = "roygbv";
static short evil_trick[25];
static short evil_counter[6];

void get(char *filename, char **out_buf, long *out_size) {
  FILE *file = fopen(filename, "r");

  if (file == NULL) {
    printf("Failed to open file\n");
    abort();
  }

  fseek(file, 0, SEEK_END);
  *out_size = ftell(file);

  if (*out_size == -1) {
    fclose(file);
    printf("ftell error\n");
    abort();
  }

  fseek(file, 0, SEEK_SET);

  *out_buf = malloc(*out_size * sizeof(char));

  if (*out_buf == NULL) {
    fclose(file);
    printf("malloc fail\n");
    abort();
  }

  fread(*out_buf, sizeof(char), *out_size, file);
  fclose(file);
}

uint64_t valueof_trick(short curr, short prev) {
  if (curr <= prev) {
    return 6 + curr - prev;
  }
  return curr - prev;
}

uint64_t silver(char **input, long input_size) {
  uint64_t solve = 0;

  short previous_trick = evil_trick['r' - 'a'];

  for (long i = 0; i < input_size - 1; i++) {
    char cmd = (*input)[i];
    short current_trick = evil_trick[cmd - 'a'];
    solve += valueof_trick(current_trick, previous_trick);
    previous_trick = current_trick;
    evil_counter[evil_trick[cmd - 'a']]++; // this is irrelevant for silver btw
  }

  return solve;
}

char best_trick(char prev) {
  if (evil_counter[evil_trick[prev - 'a']] > 0) {
    evil_counter[evil_trick[prev - 'a']]--;
    return prev;
  }

  uint64_t best_value = 0;
  uint64_t best_value_index = 0;

  for (short i = 0; i < 6; i++) {
    if (evil_counter[i] == 0 || prev == evil_path[i]) {
      continue;
    }

    uint64_t value =
        valueof_trick(evil_trick[evil_path[i] - 'a'], evil_trick[prev - 'a']);
    if (value > best_value) {
      best_value = value;
      best_value_index = i;
    }
  }

  evil_counter[best_value_index]--;

  // i dont think i need to worry about running out of instructions
  return evil_path[best_value_index];
}

uint64_t gold(char **input, long input_size) {
  uint64_t solve = 0;

  char previous_trick_ltr = 'r';
  short previous_trick = evil_trick[previous_trick_ltr - 'a'];

  for (long i = 0; i < input_size - 1; i++) {
    short current_trick_ltr = best_trick(previous_trick_ltr);
    short current_trick = evil_trick[current_trick_ltr - 'a'];
    solve += valueof_trick(current_trick, previous_trick);
    previous_trick_ltr = current_trick_ltr;
    previous_trick = current_trick;
  }

  return solve;
}

int main(int argc, char **argv) {
  char *filename = NULL;

  if (argc == 1) {
    filename = "input.txt";
  } else {
    filename = argv[1];
  }

  char *buf = NULL;
  long buf_size = 0;

  get(filename, &buf, &buf_size);

  evil_trick['o' - 'a'] = 1;
  evil_trick['y' - 'a'] = 2;
  evil_trick['g' - 'a'] = 3;
  evil_trick['b' - 'a'] = 4;
  evil_trick['v' - 'a'] = 5;

  printf("Silver: %lu\n", silver(&buf, buf_size));
  printf("Gold:   %lu\n", gold(&buf, buf_size));

  free(buf);

  return 0;
}
