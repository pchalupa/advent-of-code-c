#include "day_01.h"
#include "file.h"

struct Lock {
	int current;
	int password;
};


void move_right(struct Lock *lock, int value) {
	lock->current = (lock->current + value % 100 + 100) % 100;
}

void move_left(struct Lock *lock, int value) {
	lock->current = (lock->current - value % 100 + 100) % 100;
}


// Result: 1100
int solve_day_01_part_1(void) {
	struct FileReader reader = read_file("./inputs/day_01/data.txt");

	struct Lock safe = {
		.current = 50,
		.password= 0
	};

	while (read_next_line(&reader) != NULL)
	{
		char *line = reader.current_line;

		if(line[0] == 'R') {
			int value = atoi(&line[1]);

			move_right(&safe, value);
		} else if(line[0] == 'L') {
			int value = atoi(&line[1]);

			move_left(&safe, value);
		}

		if (safe.current == 0) {
			safe.password++;
		}
	}

	close_file_reader(&reader);

	printf("Number of times safe was at position 0: %d\n", safe.password);

	return safe.password;
}



// Part 2
void move_right_count_zeros(struct Lock *lock, int value) {
	int old = lock->current;
	int count = (old + value) / 100 - old / 100;

	lock->current = (old + value) % 100;
	lock->password += count;
}

void move_left_count_zeros(struct Lock *lock, int value) {
	int old = lock->current;
	int count = 0;

	if (old == 0) {
		count = value / 100;
	} else if (value >= old) {
		count = 1 + (value - old) / 100;
	}

	lock->current = ((old - value) % 100 + 100) % 100;
	lock->password += count;
}

// Result: 6358
int solve_day_01_part_2(void) {
	FILE *file = fopen("./inputs/day_01/data.txt", "r");
	char line[256];
	struct Lock safe = {
		.current = 50,
		.password= 0
	};
	int result = 0;

	while (fgets(line, sizeof(line), file))
	{
		if(line[0] == 'R') {
			int value = atoi(&line[1]);
			move_right_count_zeros(&safe, value);
		} else if(line[0] == 'L') {
			int value = atoi(&line[1]);
			move_left_count_zeros(&safe, value);
		}
	}

	printf("Safe current position: %d\n", safe.current);
	printf("Number of times safe pointed at 0 (including during rotations): %d\n", safe.password);

	return result;
}
