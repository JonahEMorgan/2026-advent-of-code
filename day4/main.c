#include <common.h>
#include <stdio.h>

int main() {
  myfile_result result = open_file("input.txt");
  if (!result.successful) {
    perror(result.error);
    return -1;
  }

  int start = 0;
  int end = 0;
  int total = 0;
  while (start < result.file.length) {
    while (end < result.file.length && result.file.data[end] != '\n') {
      end++;
    }
    int instructions = 1;
    while (1) {
      for (int i = 0; i < instructions; i++) {
        char found = 0;
        for (int j = start + i; j < end; j += instructions) {
          char c = result.file.data[j];
          if (c != '?') {
            if (!found) {
              found = c;
            } else if (c != found) {
              goto check_next_1;
            }
          }
        }
      }
      break;
    check_next_1:
      instructions++;
    }
    start = end + 1;
    end = start;
    total += instructions;
  }
  printf("Individual total: %d\n", total);

  char data[result.file.length];
  int size = 0;

  for (int i = 0; i < result.file.length; i++) {
    char c = result.file.data[i];
    if (c != '\n') {
      data[size] = c;
      size++;
    }
  }

  int instructions = 1;
  while (1) {
    for (int i = 0; i < instructions; i++) {
      char found = 0;
      for (int j = i; j < size; j += instructions) {
        char c = data[j];
        if (c != '?') {
          if (!found) {
            found = c;
          } else if (c != found) {
            goto check_next_2;
          }
        }
      }
    }
    break;
  check_next_2:
    instructions++;
  }
  printf("Merged total: %d\n", instructions);

  result.file.close();
}