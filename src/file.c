#include "file.h"

struct FileReader read_file(const char *filename) {
	long filesize;
	char *buffer;
	FILE *file = fopen(filename, "r");

	fseek(file, 0, SEEK_END);
	filesize = ftell(file);
	fseek(file, 0, SEEK_SET);

	buffer = malloc(filesize + 1);

	fread(buffer, 1, filesize, file);
	buffer[filesize] = '\0';

	fclose(file);

	struct FileReader reader = {
		.content = buffer,
		.current_line = NULL,
	};

	return reader;
}


char *read_next_line(struct FileReader *reader) {
	if(reader->current_line == NULL) {
		reader->current_line = strtok(reader->content, "\n");
	} else {
		reader->current_line = strtok(NULL, "\n");
	}

	return reader->current_line;
}

void close_file_reader(struct FileReader *reader) {
	free(reader->content);
}
