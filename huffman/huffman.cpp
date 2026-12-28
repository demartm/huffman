#include <stdio.h>
#include <stdlib.h>

struct point {
	bool leaf;
	unsigned char val;

	struct point* zero;
	struct point* one;

	int T;

};
int encode(char *input_file, char *output_file) {
	FILE* in = fopen(input_file, "rb");
	if (!in) { return NULL; }

	FILE* out = fopen(output_file, "wb");
	if (!out) { fclose(in); return NULL; }

	fseek(in, 0, SEEK_END);
	int sz = ftell(in);
	fseek(in, 0, SEEK_SET);

	if (sz == 0) {
		fclose(in);
		fclose(out);
		return -2;
	}

	unsigned int T[256] = { 0 };

	unsigned char *list = (unsigned char*)calloc(sz, sizeof(unsigned char));

	if (!list) {

		fclose(in);
		fclose(out);
		return -2;
	}

	int ix = 0;
	for (int i = 0; i < sz; i++) {
		unsigned char c = 0;
		if (fscanf(in, "%c", &c) == -1) {
			fclose(in);
			fclose(out);
			free(list);
			return -1;
		}
		if (!T[c]) {
			list[ix] = c;
			ix++;
		}
		T[c]++;
	}

	for (int i = 0; i < ix; i++) {

		unsigned char temp = list[i];
		int j = i - 1;
		while (j >= 0 && T[list[j]] > T[temp]) {
			list[j + 1] = list[j];
			j--;
		}
		list[j + 1] = temp;
	}

	printf("%s", list);

	free(list);
	return 0;
}

int decode() {

}

int main() {
	int code = encode((char *)"example.txt", (char*)"example.encoded");
	printf("%d", code);
}