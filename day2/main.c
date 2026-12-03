#include <common.h>
#include <stdio.h>

/* The commented out code below was because I read the problem incorrectly, but
 * I think it is still cool */

/*_Bool permute(int array[], int length) {
  int i = length - 2;
  while (i >= 0 && array[i] >= array[i + 1]) {
    i--;
  }
  if (i < 0) {
    return 0;
  }
  int j = length - 1;
  while (array[j] <= array[i]) {
    j--;
  }
  int temp = array[i];
  array[i] = array[j];
  array[j] = temp;
  int start = i + 1;
  int end = length - 1;
  while (start < end) {
    int temp = array[start];
    array[start] = array[end];
    array[end] = temp;
    start++;
    end--;
  }
  return 1;
}*/

int main() {
  myfile_result result = open_file("input.txt");
  if (!result.successful) {
    perror(result.error);
    return -1;
  }

  int lookup[256];
  lookup['r'] = 0;
  lookup['o'] = 1;
  lookup['y'] = 2;
  lookup['g'] = 3;
  lookup['b'] = 4;
  lookup['v'] = 5;

  int counts[6];
  for (int i = 0; i < 6; i++) {
    counts[i] = 0;
  }

  int position = 0;
  for (int i = 0; i < result.file.length; i++) {
    int index = lookup[(int)result.file.data[i]];
    int increment = (index - (position % 6) + 6) % 6;
    if (increment == 0) {
      increment = 6;
    }
    position += increment;
    counts[index]++;
  }
  printf("Position: %d\n", position);

  /* The commented out code below was because I read the problem incorrectly,
   * but I think it is still cool */

  /*int order[6];
  for (int i = 0; i < 6; i++) {
    order[i] = i;
  }
  int max = 0;

  do {
    position = 0;
    for (int i = 0; i < 6; i++) {
      for (int j = 0; j < counts[i]; j++) {
        int increment = (i - (position % 6) + 6) % 6;
        if (increment == 0) {
          increment = 6;
        }
        position += increment;
      }
    }
    if (position > max) {
      max = position;
    }
  } while (permute(order, 6));
  printf("Max position: %d\n", max);*/

  int max = 0;
  _Bool counts_left = 1;
  do {
    counts_left = 0;
    int max_increment = 0;
    int chosen;
    for (int i = 0; i < 6; i++) {
      int increment = (i - (max % 6) + 6) % 6;
      if (increment == 0) {
        increment = 6;
      }
      if (counts[i] > 0) {
        counts_left = 1;
        if (increment > max_increment) {
          max_increment = increment;
          chosen = i;
        }
      }
    }
    counts[chosen]--;
    max += max_increment;
  } while (counts_left);
  printf("Max position: %d\n", max);

  result.file.close();
}