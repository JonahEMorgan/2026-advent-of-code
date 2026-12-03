#include "common.h"
#include <Block.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

myfile_result open_file(const char *path) {
  myfile_result result = {0};

  int fd = open(path, O_RDONLY);
  if (fd == -1) {
    result.error = "Couldn't open file";
    close(fd);
    return result;
  }

  struct stat sb;
  if (fstat(fd, &sb) == -1) {
    result.error = "Couldn't check file metadata";
    close(fd);
    return result;
  }

  if (sb.st_size == 0) {
    result.error = "File is empty";
    close(fd);
    return result;
  }

  char *data = mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
  if (data == MAP_FAILED) {
    result.error = "Couldn't map file";
    close(fd);
    return result;
  }

  result.successful = 1;
  // clang-format off
  result.file = (myfile){data, sb.st_size, Block_copy(^(){
    munmap(data, sb.st_size);
  })};
  // clang-format on
  close(fd);
  return result;
}