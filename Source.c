#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

double* full_elements(double* ptr_array, int size);
double* full_elements2(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
int delete_k(double* ptr_arr, int size, double A);
double* insert(double* ptr_arr, int* size, int index, double num);
double* insert2(double* ptr_arr, int* size);
int task1(void);
int task2(void);

int main(void) {
	setlocale(LC_CTYPE, "RUS");
	srand((unsigned int)time(NULL));
	task1();
	task2();
	return 0;
}

int task1(void) {
	double *ptr_array, *ptr_array2;
	int size;
	puts("Введите размер массива:");
	scanf("%d", &size);
	ptr_array = (double*)malloc(size * sizeof(double));
	if (ptr_array == NULL) {
		puts("error");
		return -1;
	}
	full_elements(ptr_array, size);
	printf("Изначальный массив:\n");
	put_elements(ptr_array, size);

	ptr_array2 = (double*)malloc(size * sizeof(double));
	if (ptr_array2 == NULL) {
		free(ptr_array);
		puts("error");
		return -1;
	}

	for (int i = 0; i < size; i++) {
		ptr_array2[i] = ptr_array[i];
	}

	calc_elements(ptr_array2, size);
	printf("Массив после возведения элементов в квадрат:\n");
	put_elements(ptr_array2, size);

	free(ptr_array);
	free(ptr_array2);
	ptr_array = ptr_array2 = NULL;
	puts("\n\nЗадание 2\n");
	return 0;
}

int task2(void) {
	double a, * ptr_array, * ptr_array2;
	int size;
	puts("Введите размер массива:");
	if (scanf("%d", &size) != 1 || size <= 0) return -1;

	ptr_array = (double*)malloc(size * sizeof(double));
	if (ptr_array == NULL) return -1;

	full_elements2(ptr_array, size);
	puts("введите a:");
	if (scanf("%lf", &a) != 1) {
		free(ptr_array);
		return -1;
	}

	int new_size = delete_k(ptr_array, size, a);
	puts("Массив после удаления элементов, больших a:");
	put_elements(ptr_array, new_size);

	ptr_array2 = (double*)malloc(new_size * sizeof(double));
	if (ptr_array2 == NULL) {
		free(ptr_array);
		return -1;
	}

	for (int i = 0; i < new_size; i++) {
		ptr_array2[i] = ptr_array[i];
	}
	ptr_array2 = insert2(ptr_array2, &new_size);
	puts("Массив после вставки -999 после последнего отрицательного элемента:");
	put_elements(ptr_array2, new_size);
	free(ptr_array);
	free(ptr_array2);
	ptr_array = ptr_array2 = NULL;
	return 0;
}

double* full_elements(double* ptr_array, int size) {
	for (int i = 0; i < size; i++) {
		ptr_array[i] = (rand() % 10001) / 100. - 50.;
	}
	return ptr_array;
}

double* full_elements2(double* ptr_array, int size) {
	for (int i = 0; i < size; i++) {
		ptr_array[i] = (rand() % 2001) / 1000. - 1.;
	}
	return ptr_array;
}

int put_elements(double* ptr_array, int size) {
	for (int i = 0; i <	size; i++) {
		printf("array[%d] = %5lf\n", i, ptr_array[i]);
	}
	return size;
}

double* calc_elements(double* ptr_array, int size) {
	for (int i = 0; i < size; i++) {
		ptr_array[i] = ptr_array[i] * ptr_array[i];
	}
	return ptr_array;
}

int delete_k(double* ptr_arr, int size, double A) {
	int n = 0;
	for (int i = 0; i < size; i++) {
		if (ptr_arr[i] <= A) {
			ptr_arr[n++] = ptr_arr[i];
		}
	}
	return n;
}

double* insert(double* ptr_arr, int* size, int index, double num) {
	if (ptr_arr == NULL) return NULL;

	int size_n = (*size) + 1;

	double* ptr_arr_n = (double*)realloc(ptr_arr, size_n * sizeof(double));

	if (ptr_arr_n == NULL) {
		printf("ошибка realloc\n");
		return ptr_arr;
	}
	ptr_arr = ptr_arr_n;

	for (int i = size_n - 1; i > index; i--) {
		ptr_arr[i] = ptr_arr[i - 1];
	}

	ptr_arr[index] = num;
	*size = size_n;

	return ptr_arr;
}

double* insert2(double* ptr_arr, int* size) {
	if (ptr_arr == NULL || *size == 0) return ptr_arr;

	int index = -1;

	for (int i = 0; i < *size; i++) {
		if (ptr_arr[i] < 0) {
			index = i;
		}
	}

	if (index == -1) {
		printf("отрицательных элементов нет\n");
		return ptr_arr;
	}

	return insert(ptr_arr, size, index + 1, -999.);
}