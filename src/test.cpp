#include "matrix.h"
#include <cassert>
#include <iostream>

void test_create_and_free() {
    std::cout << "Testing create_matrix and free_matrix..." << std::endl;
    
    // Тест создания нормальной матрицы
    Matrix m = create_matrix(3, 4);
    assert(m.rows == 3);
    assert(m.cols == 4);
    assert(m.data != nullptr);
    
    // Проверка инициализации нулями
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            assert(m.data[i][j] == 0.0);
        }
    }
    
    free_matrix(m);
    std::cout << "✓ create_matrix and free_matrix: PASSED" << std::endl;
}

void test_invalid_create() {
    std::cout << "Testing invalid matrix creation..." << std::endl;
    
    bool exception_thrown = false;
    try {
        Matrix m = create_matrix(-1, 5);
        // Если исключение не брошено, освобождаем память
        free_matrix(m);
    } catch (const std::invalid_argument&) {
        exception_thrown = true;
    }
    assert(exception_thrown);
    
    std::cout << "✓ Invalid creation: PASSED" << std::endl;
}

void test_matrix_addition() {
    std::cout << "Testing matrix addition..." << std::endl;
    
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(2, 2);
    
    A.data[0][0] = 1; A.data[0][1] = 2;
    A.data[1][0] = 3; A.data[1][1] = 4;
    
    B.data[0][0] = 5; B.data[0][1] = 6;
    B.data[1][0] = 7; B.data[1][1] = 8;
    
    Matrix result = matrix_add(A, B);
    
    assert(result.data[0][0] == 6);   // 1+5
    assert(result.data[0][1] == 8);   // 2+6
    assert(result.data[1][0] == 10);  // 3+7
    assert(result.data[1][1] == 12);  // 4+8
    
    free_matrix(A);
    free_matrix(B);
    free_matrix(result);
    
    std::cout << "✓ Matrix addition: PASSED" << std::endl;
}

void test_invalid_addition() {
    std::cout << "Testing invalid addition..." << std::endl;
    
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(3, 3);
    
    bool exception_thrown = false;
    try {
        Matrix result = matrix_add(A, B);
        // Если исключение не брошено, освобождаем память
        free_matrix(result);
    } catch (const std::invalid_argument&) {
        exception_thrown = true;
    }
    assert(exception_thrown);
    
    free_matrix(A);
    free_matrix(B);
    
    std::cout << "✓ Invalid addition: PASSED" << std::endl;
}

void test_matrix_multiplication() {
    std::cout << "Testing matrix multiplication..." << std::endl;
    
    Matrix A = create_matrix(2, 3);
    Matrix B = create_matrix(3, 2);
    
    // Заполнение матриц
    double values_A[] = {1, 2, 3, 4, 5, 6};
    double values_B[] = {7, 8, 9, 10, 11, 12};
    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            A.data[i][j] = values_A[i * 3 + j];
            B.data[j][i] = values_B[j * 2 + i]; // Транспонируем для удобства
        }
    }
    
    Matrix result = matrix_multiply(A, B);
    
    // Проверка результата: A×B
    // [1,2,3] × [7,9,11] = [1*7+2*9+3*11, 1*8+2*10+3*12] = [58, 64]
    // [4,5,6]   [8,10,12]   [4*7+5*9+6*11, 4*8+5*10+6*12]   [139,154]
    assert(result.data[0][0] == 58);
    assert(result.data[0][1] == 64);
    assert(result.data[1][0] == 139);
    assert(result.data[1][1] == 154);
    
    free_matrix(A);
    free_matrix(B);
    free_matrix(result);
    
    std::cout << "✓ Matrix multiplication: PASSED" << std::endl;
}

void test_matrix_transpose() {
    std::cout << "Testing matrix transpose..." << std::endl;
    
    Matrix A = create_matrix(2, 3);
    
    A.data[0][0] = 1; A.data[0][1] = 2; A.data[0][2] = 3;
    A.data[1][0] = 4; A.data[1][1] = 5; A.data[1][2] = 6;
    
    Matrix result = matrix_transpose(A);
    
    assert(result.rows == 3);
    assert(result.cols == 2);
    assert(result.data[0][0] == 1);
    assert(result.data[0][1] == 4);
    assert(result.data[1][0] == 2);
    assert(result.data[1][1] == 5);
    assert(result.data[2][0] == 3);
    assert(result.data[2][1] == 6);
    
    free_matrix(A);
    free_matrix(result);
    
    std::cout << "✓ Matrix transpose: PASSED" << std::endl;
}

void test_matrix_from_array() {
    std::cout << "Testing matrix from array..." << std::endl;
    
    double arr[] = {1, 2, 3, 4, 5, 6};
    Matrix m = matrix_from_array(arr, 2, 3);
    
    assert(m.rows == 2);
    assert(m.cols == 3);
    assert(m.data[0][0] == 1);
    assert(m.data[0][1] == 2);
    assert(m.data[0][2] == 3);
    assert(m.data[1][0] == 4);
    assert(m.data[1][1] == 5);
    assert(m.data[1][2] == 6);
    
    free_matrix(m);
    
    std::cout << "✓ Matrix from array: PASSED" << std::endl;
}

int main() {
    std::cout << "=== Running Matrix Calculator Tests ===" << std::endl;
    
    test_create_and_free();
    test_invalid_create();
    test_matrix_addition();
    test_invalid_addition();
    test_matrix_multiplication();
    test_matrix_transpose();
    test_matrix_from_array();
    
    std::cout << "\n=== All tests PASSED! ===" << std::endl;
    return 0;
}
void test_normalization() {
    std::cout << "Testing matrix normalization..." << std::endl;
    
    Matrix A = create_matrix(2, 2);
    A.data[0][0] = 0; A.data[0][1] = 5;
    A.data[1][0] = 10; A.data[1][1] = 15;
    
    Matrix normalized = matrix_normalize(A);
    
    // Проверяем, что значения в диапазоне [0, 1]
    assert(normalized.data[0][0] >= 0 && normalized.data[0][0] <= 1);
    assert(normalized.data[0][1] >= 0 && normalized.data[0][1] <= 1);
    assert(normalized.data[1][0] >= 0 && normalized.data[1][0] <= 1);
    assert(normalized.data[1][1] >= 0 && normalized.data[1][1] <= 1);
    
    // Проверяем конкретные значения (0 → 0, 15 → 1)
    assert(std::abs(normalized.data[0][0] - 0.0) < 1e-10);
    assert(std::abs(normalized.data[1][1] - 1.0) < 1e-10);
    
    free_matrix(A);
    free_matrix(normalized);
    
    std::cout << "✓ Matrix normalization: PASSED" << std::endl;
}