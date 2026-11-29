#include "head.h"

int main() {
	KeyType a[] = { 17,8,21,19,31,33,22,25,42,37,40,52,61,78,73,55,94,88,79,85 };
	IndexTable T;
	CreateIndexTable(T, a);
	Search(T, a, 55);
	Search(T, a, 20);
	Search(T, a, 78);

	return 0;
}