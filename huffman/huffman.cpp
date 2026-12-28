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

	return 0;
}

int decode() {

}

int main() {
	int code = encode((char *)"example.txt", (char*)"example.encoded");
	printf("%d", code);
}