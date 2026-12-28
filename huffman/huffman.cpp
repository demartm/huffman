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

	unsigned int* T = (unsigned int*)calloc(256, sizeof(unsigned int));

	if (!T) {
		fclose(in);
		fclose(out);
		return -2;
	}

	unsigned char *list = (unsigned char*)calloc(sz, sizeof(unsigned char));

	if (!list) {

		fclose(in);
		fclose(out);
		free(T);
		return -2;
	}



	free(T);
	free(list);
	return 0;
}

int decode() {

}

int main() {
	int code = encode((char *)"example.txt", (char*)"example.encoded");
	printf("%d", code);
}