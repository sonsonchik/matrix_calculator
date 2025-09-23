#include "matrix.h"
#include <iostream>

int main() {
    std::cout << "=== Matrix Calculator ===" << std::endl;
    
    try {
        // Пример использования библиотеки
        std::cout << "\n1. Creating matrices A and B:" << std::endl;
        Matrix A = create_matrix(2, 2);
        Matrix B = create_matrix(2, 2);
        
        // Заполнение данными
        A.data[0][0] = 1; A.data[0][1] = 2;
        A.data[1][0] = 3; A.data[1][1] = 4;
        
        B.data[0][0] = 5; B.data[0][1] = 6;
        B.data[1][0] = 7; B.data[1][1] = 8;
        
        std::cout << "Matrix A:" << std::endl;
        print_matrix(A);
        std::cout << "Matrix B:" << std::endl;
        print_matrix(B);
        
        // Сложение
        std::cout << "\n2. Matrix addition A + B:" << std::endl;
        Matrix sum = matrix_add(A, B);
        print_matrix(sum);
        
        // Умножение
        std::cout << "\n3. Matrix multiplication A × B:" << std::endl;
        Matrix product = matrix_multiply(A, B);
        print_matrix(product);
        
        // Транспонирование
        std::cout << "\n4. Transpose of A:" << std::endl;
        Matrix transpose_A = matrix_transpose(A);
        print_matrix(transpose_A);
        
        // Создание из массива
        std::cout << "\n5. Matrix from array:" << std::endl;
        double arr[] = {1, 2, 3, 4, 5, 6};
        Matrix C = matrix_from_array(arr, 2, 3);
        print_matrix(C);
        
        // Демонстрация нормализации (ПЕРЕМЕЩЕНО ВНУТРЬ MAIN)
        std::cout << "\n6. Testing matrix normalization:" << std::endl;
        Matrix E = create_matrix(3, 2);
        E.data[0][0] = 10; E.data[0][1] = 20;
        E.data[1][0] = 30; E.data[1][1] = 40;
        E.data[2][0] = 50; E.data[2][1] = 60;

        std::cout << "Original matrix:" << std::endl;
        print_matrix(E);

        Matrix normalized = matrix_normalize(E);
        std::cout << "Normalized matrix (0-1 range):" << std::endl;
        print_matrix(normalized);

        // Освобождение памяти (ВСЕ free_matrix ДОЛЖНЫ БЫТЬ ЗДЕСЬ)
        free_matrix(A);
        free_matrix(B);
        free_matrix(sum);
        free_matrix(product);
        free_matrix(transpose_A);
        free_matrix(C);
        free_matrix(E);
        free_matrix(normalized);
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "\nProgram completed successfully!" << std::endl;
    return 0;
}
// НИЧЕГО ЗА ЭТИМ КОММЕНТАРИЕМ БЫТЬ НЕ ДОЛЖНО!