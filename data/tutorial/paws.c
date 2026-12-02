#include <stdio.h>

// лапы (зайцы и утки)
int main() {
	int x, y, N; // x - �����; y - ����
	x = 0;

	printf("input the number of paws:\n");
	scanf_s("%d", &N);

	while (x * 4 <= N) {
		y = (N - 4 * x) / 2;
		printf("%d hares; ", x);
		printf("%d ducks\n", y);
		// i++;
	}

}