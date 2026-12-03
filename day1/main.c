#include <common.h>
#include <stdio.h>
#include <stdlib.h>

#define NUMBER_SIZE 3
#define TOP_K 3

typedef struct {
  int value;
  int count;
} counter;

int compare_int(const void *a, const void *b) {
  return (*(int *)a - *(int *)b);
}

int compare_counter(const void *a, const void *b) {
  return ((const counter *)b)->count - ((const counter *)a)->count;
}

int main() {
  myfile_result result = open_file("input.txt");
  if (!result.successful) {
    perror(result.error);
    return -1;
  }

  int n = result.file.length / (NUMBER_SIZE + 1);
  int numbers[n];

  for (int i = 0; i < n; i++) {
    int number = 0;
    int offset = i * (NUMBER_SIZE + 1);
    for (int j = 0; j < NUMBER_SIZE; j++) {
      number = number * 10 + result.file.data[offset + j] - '0';
    }
    numbers[i] = number;
  }

  qsort(numbers, n, sizeof(int), compare_int);

  counter frequencies[n];
  int unique = 1;

  frequencies[0].value = numbers[0];
  frequencies[0].count = 1;

  for (int i = 1; i < n; i++) {
    int number = numbers[i];
    if (number == numbers[i - 1]) {
      frequencies[unique - 1].count++;
    } else {
      frequencies[unique].value = number;
      frequencies[unique].count = 1;
      unique++;
    }
  }

  qsort(frequencies, unique, sizeof(counter), compare_counter);

  int output = 1;
  for (int i = 0; i < TOP_K; i++) {
    output *= frequencies[i].value;
  }
  printf("Most common: %d\n", output);

  output = 1;
  for (int i = 0; i < TOP_K; i++) {
    output *= frequencies[unique - i - 1].value;
  }
  printf("Least common: %d\n", output);

  result.file.close();
}