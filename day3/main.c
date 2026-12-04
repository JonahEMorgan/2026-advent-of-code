#include <common.h>
#include <stdio.h>

#define SQUARE_SIZE 141

typedef _Bool (^GridCheck)(int, int);

int main() {
  myfile_result result = open_file("input.txt");
  if (!result.successful) {
    perror(result.error);
    return -1;
  }

  GridCheck grid_check = ^(int x, int y) {
    return (_Bool)(result.file.data[x + y * (SQUARE_SIZE + 1)] == '#');
  };

  int squares = 0;
  for (int size = 2; size <= SQUARE_SIZE; size++) {
    for (int x = 0; x <= SQUARE_SIZE - size; x++) {
      for (int y = 0; y <= SQUARE_SIZE - size; y++) {
        _Bool square = grid_check(x, y);
        if (square) {
          square &= grid_check(x + size - 1, y);
        }
        if (square) {
          square &= grid_check(x + size - 1, y + size - 1);
        }
        if (square) {
          square &= grid_check(x, y + size - 1);
        }
        if (square) {
          squares++;
        }
      }
    }
  }
  printf("Squares: %d\n", squares);

  squares = 0;
  for (int size = 2; size <= SQUARE_SIZE; size++) {
    for (int x = 0; x <= SQUARE_SIZE - size; x++) {
      for (int y = 0; y <= SQUARE_SIZE - size; y++) {
        for (int rotation = 0; rotation < size - 1; rotation++) {
          _Bool square = grid_check(x + rotation, y);
          if (square) {
            square &= grid_check(x + size - 1, y + rotation);
          }
          if (square) {
            square &= grid_check(x + size - 1 - rotation, y + size - 1);
          }
          if (square) {
            square &= grid_check(x, y + size - 1 - rotation);
          }
          if (square) {
            squares++;
          }
        }
      }
    }
  }
  printf("Rotated squares: %d\n", squares);

  result.file.close();
}