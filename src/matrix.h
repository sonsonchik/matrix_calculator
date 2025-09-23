#ifndef MATRIX_H
#define MATRIX_H

typedef struct {
    double** data;    // Указатель на двумерный массив данных
    int rows;         // Количество строк в матрице
    int cols;         // Количество столбцов в матрице
} Matrix;

// С выделением памяти
Matrix create_matrix(int rows, int cols);

// Без утечек памяти!
void free_matrix(Matrix m);

// Базовые операции
Matrix matrix_add(Matrix a, Matrix b);      // Сложение
Matrix matrix_multiply(Matrix a, Matrix b); // Умножение
Matrix matrix_transpose(Matrix m);          // Транспонирование

// Вспомогательные
void print_matrix(Matrix m);                // Красивый вывод
Matrix matrix_from_array(double* data, int rows, int cols); // Инициализация из массива
// Нормализация матрицы (приведение к диапазону 0-1)
Matrix matrix_normalize(Matrix m);
#endif