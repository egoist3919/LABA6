

#include <iostream>
using namespace std;
void print(int r, int c, int** matrix) {
	for (int i = 0; i != r; ++i) {
		for (int j = 0; j != c; ++j) {
			cout << matrix[i][j] << "\t";
		}
		cout << endl;
	}

}
int* Zero(int r, int c, int** newMatrix, int* count) {
	int k = 0;
	for (int i = 0; i != r; ++i) {
		for (int j = 0; j != c; ++j) {
			if (newMatrix[i][j] == 0) {
				k += 1;
			}
		}
	}
	int* res = new int[k];
	*count = 0;
	int index = 0;
	for (int i = 0; i != r; ++i) {
		for (int j = 0; j != c; ++j) {
			if (newMatrix[i][j] == 0) {
				res[index] = j;
				++*count;
				++index;
			}
		}
	}
	return res;
}


int** removeColumns(int r, int c, int** matrix, int* colsToRemove, int removeCount, int* newCols) {
	// Создаем массив флагов для столбцов, которые нужно сохранить
	bool* keepColumn = new bool[c];
	for (int j = 0; j < c; j++) {
		keepColumn[j] = true;
	}

	// Помечаем столбцы для удаления
	for (int i = 0; i < removeCount; i++) {
		int colToRemove = colsToRemove[i];
		if (colToRemove < c) {
			keepColumn[colToRemove] = false;
		}
	}

	// Подсчитываем количество столбцов после удаления
	int remainingCols = 0;
	for (int j = 0; j < c; j++) {
		if (keepColumn[j]) {
			remainingCols++;
		}
	}

	*newCols = remainingCols;

	// Создаем новую матрицу
	int** newMatrix = new int* [r];
	for (int i = 0; i < r; i++) {
		newMatrix[i] = new int[remainingCols];
	}

	// Заполняем новую матрицу
	for (int i = 0; i < r; i++) {
		int newJ = 0;
		for (int j = 0; j < c; j++) {
			if (keepColumn[j]) {
				newMatrix[i][newJ] = matrix[i][j];
				newJ++;
			}
		}
	}

	delete[] keepColumn;
	return newMatrix;
}




int main() {
	setlocale(LC_ALL, "RUS");
	short k = 0;
	int A, B, C, D;
	int cols = 2, rows = 2;
	int** matrix = new int* [rows];
	for (int i = 0; i != rows; ++i) {
		matrix[i] = new int[cols];
	}/// выделеник памяти
	while (k != 1) {
		cout << "Введите значение A" << endl;
		cin >> A;
		cout << "Введите значение B" << endl;
		cin >> B;
		if (A >= 0 && B >= 0) {
			k = 1;
		}
		else {
			cout << "Введите значения еще раз, они должны быть больше 0!!!!" << endl;
		}
	}
	cout << "Введите значение С" << endl;
	cin >> C;
	cout << "Введите значение D" << endl;
	cin >> D;
	matrix[0][0] = A;
	matrix[0][1] = B;
	matrix[1][0] = C;
	matrix[1][1] = D;
	cout << "Матрица 2X2: " << endl;
	print(rows, cols, matrix);
	//////Заполнение матрицы 2X2
	////новая матница
	int newRows = A + 2, newCols = B + 2;
	int** newMatrix = new int* [newRows];
	for (int i = 0; i != newRows; ++i) {
		newMatrix[i] = new int[newCols];
	}
	newMatrix[0][0] = matrix[0][0];
	newMatrix[0][1] = matrix[0][1];
	newMatrix[1][0] = matrix[1][0];
	newMatrix[1][1] = matrix[1][1];
	for (int i = 0; i != newRows; i++) {
		for (int j = 0; j != newCols; j++) {
			if (!((i < 2) && (j < 2))) {
				newMatrix[i][j] = (i - 1) * C + (j - 1) * D;
			}
		}
	}
	cout << "Новая матрица: " << endl;
	print(newRows, newCols, newMatrix);
	int size;
	int* zeroCols = Zero(newRows, newCols, newMatrix, &size); // массив со списокм столбцов, в которых есть нули
	if (size != 0) {
		for (int i = 0; i != size; ++i) {
			cout << zeroCols[i] << " ";
		}


		// Удаляем столбцы с нулями
		int finalCols;
		int** finalMatrix = removeColumns(newRows, newCols, newMatrix, zeroCols, size, &finalCols);

		cout << "Матрица после удаления столбцов с нулями: " << endl;
		print(newRows, finalCols, finalMatrix); /// вывод финальной матрицы
		for (int i = 0; i < newRows; i++) {
			delete[] finalMatrix[i];
		}
		delete[] finalMatrix;
	}
	else {
		cout << "Нет столбцов с нулями для удаления" << endl;
	}
	double a, b;

	cout << "Введите значение a: ";
	cin >> a;
	cout << "Введите значение b: ";
	cin >> b;
	double* ptrA = &a;
	double* ptrB = &b;  
	*ptrA *= 3;
	// Меняем местами значения переменных через указатели
	double temp = *ptrA;
	*ptrA = *ptrB;
	*ptrB = temp;
	cout << "\nПосле обмена значений:" << endl;
	cout << "*ptrA = " << *ptrA << ", *ptrB = " << *ptrB << endl;
	return 0;
	////удаления массива из диномической памяти
	delete[] zeroCols;
	for (int i = 0; i < rows; ++i) {
		delete[] matrix[i];
	}
	delete[] matrix;
	for (int i = 0; i < newRows; ++i) {
		delete[] newMatrix[i];
	}
	delete[] newMatrix;	
}

