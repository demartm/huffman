#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct point {
	bool leaf;
	unsigned char val;

	struct point* zero;
	struct point* one;

	int T;

};

struct pair {
	unsigned int len;
	unsigned int code;
};


void deleteTree(struct point* tree) {
	if (!tree) {
		return;
	}

	deleteTree(tree->one);
	deleteTree(tree->zero);

	free(tree);
}

struct point* buildTree(unsigned char* list, unsigned int* T, int ix) {

	if (!list || !T || ix == 0) { return NULL; }

	struct point** arr = (struct point**)calloc(sizeof(struct point*), ix);
	if (!arr) { return NULL; }

	for (int i = 0; i < ix; i++) {
		arr[i] = (struct point*)calloc(sizeof(struct point), 1);
		if (!arr[i]) {
			for (int j = 0; j < i; j++) {
				free(arr[j]);
			}
			free(arr);
			return NULL;
		}

		arr[i]->leaf = true;
		arr[i]->val = list[i];
		arr[i]->T = T[list[i]];
	}

	int size = ix;

	for (int i = 0; i < ix - 1; i++) {

		int m1 = 0;
		int m2 = 1;

		for (int j = 2; j < size; j++) {
			if (arr[m1]->T > arr[j]->T) {
				m2 = m1;
				m1 = j;
			}
			else {
				if (arr[m2]->T > arr[j]->T) {
					m2 = j;
				}
			}
		}

		struct point* tmp = (struct point*)calloc(sizeof(struct point), 1);
		if (!tmp) {
			for (int j = 0; j < ix; j++) {
				free(arr[j]);
			}
			free(arr);
			return NULL;
		}
		tmp->leaf = false;
		tmp->zero = arr[m1];
		tmp->one = arr[m2];
		tmp->T = arr[m1]->T + arr[m2]->T;

		arr[m1] = tmp;
		arr[m2] = arr[size - 1];

		size--;

	}

	struct point* arr0 = arr[0];
	free(arr);
	return arr0;
}

void buildTable(struct point* ptr, int ctr, int code, bool f, struct pair* table, int* len) {
	if (!table || !len) { return; }
	if (ptr) {
		code <<= 1;
		if (f) {
			code = code | 1;
		}

		if (!ptr->leaf) {

			if (ptr->zero) {
				buildTable(ptr->zero, ctr + 1, code, 0, table, len);
			}

			if (ptr->one) {
				buildTable(ptr->one, ctr + 1, code, 1, table, len);
			}
		}
		else {
			table[ptr->val].code = code;
			table[ptr->val].len = ctr;
			*len += ctr * ptr->T;
		}
	}
}

int encode(char *input_file, char *output_file,unsigned int** T_, unsigned char** list_, unsigned int* length, unsigned int* uniq) {
	if (!input_file || !output_file || !T_ || !list_ || !length || !uniq) {
		return -4;
	}
	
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

	*T_ = (unsigned int*)calloc(256, sizeof(unsigned int));
	unsigned int* T = *T_;

	if (!T) {
		fclose(in);
		fclose(out);
		return -2;
	}

	*list_ = (unsigned char*)calloc(sz, sizeof(unsigned char));
	unsigned char* list = *list_;

	if (!list) {
		free(T);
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

	//printf("%s", list);

	struct point* tree = buildTree(list, T, ix);

	if (!tree) {
		free(T);
		free(list);
		return -3;
	}

	struct pair* table = (struct pair*)calloc(256, sizeof(struct pair));
	if (!table) {
		free(list);
		deleteTree(tree);
		return -3;
	}
	int len = 0;
	buildTable(tree, 0, 0, 0, table, &len);

	deleteTree(tree);

	unsigned char enc = 0;

	int idx = 0;
	fseek(in, 0, SEEK_SET);
	for (int i = 0; i < sz; i++) {
		unsigned char c = 0;
		if (fscanf(in, "%c", &c) == -1) {
			return -4;
		}
		for (int j = table[c].len - 1; j >= 0; j--) {
			enc |= (table[c].code >> j & 1u) << (idx % 8);
			//putchar(table[c].code >> j & 1u ? '1' : '0');
			idx++;
			if (!(idx % 8)) {
				fprintf(out, "%c", enc);
				enc = 0;
			}
		}
	}

	if ((idx % 8)) {
		fprintf(out, "%c", enc);
	}

	*length = idx;//bits
	*uniq = ix;//chars

	//free(list);
	free(table);

	fclose(in);
	fclose(out);

	return 0;
}

int decode(char* input, char* output, char* config) {
	if (!input || !output || !config) {
		return -5;
	}
	FILE* in = fopen(input, "rb");
	if (!in) {
		return -1;
	}
	FILE* out = fopen(output, "wb");
	if (!out) {
		fclose(in);
		return -1;
	}
	FILE* cfg = fopen(config, "r");
	if (!cfg) {
		fclose(in);
		fclose(out);
		return -1;
	}


	unsigned int T[256] = { 0 };
	unsigned int uniq_len = 0;
	unsigned int len = 0;
	if (fscanf(cfg, "%d\n%d", &uniq_len, &len) != 2) {//chars // bits
		fclose(in);
		fclose(out);
		fclose(cfg);

		return -3;
	}
	unsigned char* list = (unsigned char*)calloc(uniq_len, sizeof(unsigned char));
	if (!list) {
		fclose(in);
		fclose(out);
		fclose(cfg);

		return -2;
	}

	unsigned int c = 0;
	unsigned int val = 0;

	int ix = 0;
	while (fscanf(cfg, "%d %d", &c, &val) != -1) {
		T[c] = val;
		list[ix] = c;
		ix++;
	}

	struct point* tree = buildTree(list, T, ix);
	if (!tree) {
		fclose(in);
		fclose(out);
		fclose(cfg);

		free(list);
		return -2;
	}

	struct point* curr = tree;

	unsigned char enc = 0;
	for (int i = 0; i < len; i++) {
		if (!(i % 8)) {
			if (fscanf(in, "%c", &enc) == -1) {

				fclose(in);
				fclose(out);
				fclose(cfg);

				free(list);
				deleteTree(tree);
				return -3;
			}
		}

		if (enc >> (i % 8) & 1u) {
			curr = curr->one;
		}
		else {
			curr = curr->zero;
		}
		if (curr->leaf) {
			fprintf(out, "%c", curr->val);
			curr = tree;
		}
	}

	fclose(in);
	fclose(out);
	fclose(cfg);


	deleteTree(tree);
	free(list);
	return 0;
}

bool cmp_files(char* file1, char* file2) {
	if (!file1 || !file2) {
		return false;
	}

	FILE* f1 = fopen(file1, "rb");
	if (!f1) { return false; }

	FILE* f2 = fopen(file2, "rb");
	if (!f2) {
		fclose(f1);
		return false;
	}

	fseek(f1, 0, SEEK_END);
	unsigned int size1 = ftell(f1);
	fseek(f1, 0, SEEK_SET);


	fseek(f2, 0, SEEK_END);
	unsigned int size2 = ftell(f2);
	fseek(f2, 0, SEEK_SET);

	if (size1 != size2) {
		fclose(f1);
		fclose(f2);
		return false;
	}

	unsigned char tmp1 = 0;
	unsigned char tmp2 = 0;

	while (fscanf(f1, "%c", &tmp1) != -1 && fscanf(f2, "%c", &tmp2) != -1) {
		if (tmp1 != tmp2) { return false; }
	}


	fclose(f1);
	fclose(f2);
	return true;
}

int main(int argc, char* argv[]) {
	if (argc != 5) {
		printf("Usage: %s <input_ file> <output_file> <config_file> mode (0 = encode, 1 = decode)", argv[0]);
		return -1;
	}

	char* input = argv[1];
	char* output = argv[2];
	char* conf = argv[3];
	bool mode = bool(argv[4][0] - '0');

	unsigned int uniq = 0;
	unsigned int len = 0;


	unsigned int* T = NULL;
	unsigned char* list = NULL;
	int code = 0;

	if (!mode) {
		code = encode(input, output, &T, &list, &len, &uniq);
		//printf("%d %d %d\n", code, uniq, len);
		//printf("%s\n", list);

		if (code) {
			printf("\nencode error code = %d", code);
			return code;
		}
		printf("unique symbols in file = %d\nlength in bits = %d\n", uniq, len);

		FILE* cfg = fopen(conf, "w");
		if (!cfg) {
			printf("unable to create config file");
		}
		else {
			fprintf(cfg, "%d\n%d\n", uniq, len);
			//fprintf(cfg, "%d\n", len);
			for (int i = 0; i < uniq; i++) {
				fprintf(cfg, "%d %d\n", (unsigned int)list[i], T[list[i]]);
			}
			fclose(cfg);
		}

	}
	else {
		code = decode(input, output, conf);

		if (code) {
			printf("\ndecode err code = %d", code);
		}
		//printf("%d\n", code);

		free(T);
		free(list);
	}
	//if (cmp_files((char*)"example.txt", (char*)"example.decoded.txt")) {
	//	printf("\noriginal file equal with decoded");
	//}
	//else {
	//	printf("\nNOT equal");
	//}
}