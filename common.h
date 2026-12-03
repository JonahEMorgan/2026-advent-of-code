typedef struct {
  char *data;
  int length;
  void (^close)();
} myfile;

typedef struct {
  _Bool successful;
  union {
    myfile file;
    const char *error;
  };
} myfile_result;

myfile_result open_file(const char *path);