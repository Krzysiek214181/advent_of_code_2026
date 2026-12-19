#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

typedef struct {
	int size;
	int capacity;
	int* values;
}data;

typedef struct {
	int value;
	int count;
}Freq;

int cmp(const void* a, const void* b);
void check_against_top(Freq* top, int count, int value);

int main() {
	FILE* f = fopen("day1_input.txt", "r");
	if (!f) return 1;

	data input;
	input.size = 0;
	input.capacity = 64;
	input.values = malloc(64 * sizeof(int));
	if (input.values == NULL) {
		printf(stderr, "error while allocating memory\n");
		fclose(f);
		return 1;
	};

	char line[64];
	while (fgets(line, sizeof(line), f) != NULL) {
		errno = 0;
		char* end = NULL;
		int val = strtol(line, &end, 10);

		if (end == line) continue; // blank or not number
		if (errno == ERANGE) {
			printf(stderr, "Out of range: %s\n", line);
			continue;
		}
		if (input.size == input.capacity) {
			input.capacity *= 2;
			int* tmp = realloc(input.values, input.capacity * sizeof(int));
			if (tmp == NULL) {
				printf(stderr, "error while reallocating memory");
				fclose(f);
				free(input.values);
				return 1;
			}
			input.values = tmp;
		}

		input.values[input.size] = val;
		++(input.size);
	}
	fclose(f);
	printf("loaded %d values\n\n", input.size);
	if (input.size == 0) return 0;

	qsort(input.values, input.size, sizeof(int), cmp);

	//uncomment line 66 for part 1, 67 for part 2
	//Freq top[3] = { 0}
	Freq top[3] = { { 0, INT_MAX },{ 0, INT_MAX },{ 0, INT_MAX } };

	int i = 0;
	while (i < input.size) {
		int cur_val = input.values[i];
		int cur_count = 0;
		while (cur_val == input.values[i] && i < input.size) {
			++cur_count;
			++i;
		}
		check_against_top(&top, cur_count, cur_val);
	}

	int result = 1;
	for (int i = 2; i >= 0; --i) {
		printf("top %d freq: %d with %d occurences\n", 3-i, top[i].value, top[i].count);
		result *= top[i].value;
	}
	printf("THE RESULT IS %d", result);

	free(input.values);
	return 0;
}

int cmp(const void* a, const void* b) {
	int va = *(const int*)a;
	int vb = *(const int*)b;
	if (va < vb) return -1;
	if (va > vb) return 1;
	return 0;
}

void check_against_top(Freq* top, int count, int value) {
	int id = -1;
	for (int i = 0; i < 3; ++i) {
		//uncomment line 103 for part 1, 104 for part 2
		//if (top[i].count < count) id = i;
		if (top[i].count > count) id = i;
	}
	if (id == -1) return;
	for (int i = 1; i <= id; ++i) top[i - 1] = top[i];
	top[id].count = count;
	top[id].value = value;
};