#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct FileReader {
	char *content;
	char *current_line;
};

struct FileReader read_file(const char *filename);
char *read_next_line(struct FileReader *reader);
void close_file_reader(struct FileReader *reader);
