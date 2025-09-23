#include "matrix.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>  // для std::invalid_argument
#include <new>        // для std::bad_alloc

Matrix create_matrix(int rows, int cols) {
    // 1 Проверка корректности размеров
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive integers");
    }
    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    // 2 Выделение памяти для массива указателей
    mat.data = new double*[rows];
    if (mat.data == nullptr) {
        throw std::bad_alloc();
    }
    // 3 Выделение памяти для каждой строки
    for (int i = 0; i < rows; i++) {
        mat.data[i] = new double[cols];
        if (mat.data[i] == nullptr) {
            // Освобождаем уже выделенную память при ошибке
            for (int j = 0; j < i; j++) {
                delete[] mat.data[j];
            }
            delete[] mat.data;
            throw std::bad_alloc();
        }
        // 4 Инициализация нулями
        for (int j = 0; j < cols; j++) {
            mat.data[i][j] = 0.0;
        }
    }
    return mat;
}

void free_matrix(Matrix m) {
    // 1 Проверка на nullptr - защита от двойного освобождения
    if (m.data == nullptr) {
        return;
    }
    // 2 Освобождение памяти каждой строки
    for (int i = 0; i < m.rows; i++) {
        if (m.data[i] != nullptr) {
            delete[] m.data[i]; // Освобождаем строку
            m.data[i] = nullptr; // Обнуляем указатель
        }
    }
    // 3 Освобождение массива указателей
    delete[] m.data;
    // 4 Обнуление структуры (защита от use-after-free)
    m.data = nullptr;
    m.rows = 0;
    m.cols = 0;
}
/**
 * @brief Сложение двух матриц
 * @param a Первая матрица
 * @param b Вторая матрица
 * @return Новая матрица - результат сложения
 * @exception std::invalid_argument Если размеры матриц не совпадают
 */
Matrix matrix_add(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }
    
    Matrix result = create_matrix(a.rows, a.cols);
    
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    
    return result;
}

/**
 * @brief Умножение двух матриц
 * @param a Первая матрица (размер M×N)
 * @param b Вторая матрица (размер N×K)
 * @return Результирующая матрица (размер M×K)
 * @exception std::invalid_argument Если матрицы несовместимы по размерам
 */
Matrix matrix_multiply(Matrix a, Matrix b) {
    if (a.cols != b.rows) {
        throw std::invalid_argument("Number of columns in A must equal number of rows in B");
    }
    
    Matrix result = create_matrix(a.rows, b.cols);
    
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < a.cols; k++) {
                sum += a.data[i][k] * b.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }
    
    return result;
}

/**
 * @brief Транспонирование матрицы
 * @param m Исходная матрица
 * @return Новая матрица - транспонированная версия
 */
Matrix matrix_transpose(Matrix m) {
    Matrix result = create_matrix(m.cols, m.rows);
    
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            result.data[j][i] = m.data[i][j];
        }
    }
    
    return result;
}

/**
 * @brief Вывод матрицы в консоль в форматированном виде
 * @param m Матрица для вывода
 */
void print_matrix(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        std::cout << "[Empty matrix]" << std::endl;
        return;
    }
    
    std::cout << std::fixed << std::setprecision(2);
    
    const int MAX_ROWS_TO_SHOW = 10;
    const int MAX_COLS_TO_SHOW = 8;
    bool show_summary = (m.rows > MAX_ROWS_TO_SHOW || m.cols > MAX_COLS_TO_SHOW);
    int rows_to_show = show_summary ? MAX_ROWS_TO_SHOW : m.rows;
    int cols_to_show = show_summary ? MAX_COLS_TO_SHOW : m.cols;
    
    for (int i = 0; i < rows_to_show; i++) {
        if (show_summary && i == MAX_ROWS_TO_SHOW / 2 && m.rows > MAX_ROWS_TO_SHOW) {
            std::cout << "[...";
            for (int j = 0; j < cols_to_show - 2; j++) {
                std::cout << "      ";
            }
            std::cout << "...]" << std::endl;
            continue;
        }
        
        std::cout << "[";
        for (int j = 0; j < cols_to_show; j++) {
            if (show_summary && j == MAX_COLS_TO_SHOW / 2 && m.cols > MAX_COLS_TO_SHOW) {
                std::cout << " ... ";
                continue;
            }
            
            std::cout << std::setw(6) << m.data[i][j];
            if (j < cols_to_show - 1) {
                std::cout << " ";
            }
        }
        std::cout << "]";
        
        if (show_summary && m.cols > MAX_COLS_TO_SHOW) {
            std::cout << " ...";
        }
        
        std::cout << std::endl;
    }
    
    if (show_summary && m.rows > MAX_ROWS_TO_SHOW) {
        std::cout << "[...";
        for (int j = 0; j < std::min(cols_to_show, m.cols); j++) {
            std::cout << " ... ";
        }
        std::cout << "...]" << std::endl;
    }
    
    if (show_summary) {
        std::cout << "Matrix " << m.rows << "×" << m.cols 
                  << " (showing first " << rows_to_show << "×" << cols_to_show << ")" 
                  << std::endl;
    }
}

/**
 * @brief Создание матрицы из одномерного массива
 * @param data Указатель на одномерный массив данных
 * @param rows Количество строк
 * @param cols Количество столбцов
 * @return Новая матрица с данными из массива
 */
Matrix matrix_from_array(double* data, int rows, int cols) {
    Matrix result = create_matrix(rows, cols);
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] = data[i * cols + j];
        }
    }
    
    return result;
}
Matrix matrix_normalize(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Cannot normalize empty matrix");
    }
    
    // Находим минимальное и максимальное значения в матрице
    double min_val = m.data[0][0];
    double max_val = m.data[0][0];
    
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            if (m.data[i][j] < min_val) {
                min_val = m.data[i][j];
            }
            if (m.data[i][j] > max_val) {
                max_val = m.data[i][j];
            }
        }
    }
    
    // Если все элементы одинаковые (min == max), возвращаем матрицу из 0.5 или 0
    if (min_val == max_val) {
        Matrix result = create_matrix(m.rows, m.cols);
        double normalized_value = (min_val == 0) ? 0.0 : 0.5;
        for (int i = 0; i < m.rows; i++) {
            for (int j = 0; j < m.cols; j++) {
                result.data[i][j] = normalized_value;
            }
        }
        return result;
    }
    
    // Нормализуем к диапазону [0, 1]
    Matrix result = create_matrix(m.rows, m.cols);
    double range = max_val - min_val;
    
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            result.data[i][j] = (m.data[i][j] - min_val) / range;
        }
    }
    
    return result;
}