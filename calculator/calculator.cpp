#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <stdexcept>

using namespace std;

// Вычисление среднего арифметического
double calculate_average(const vector<double>& numbers) {
    if (numbers.empty()) {
        throw invalid_argument("Массив чисел пуст");
    }
    
    double sum = 0.0;
    for (double num : numbers) {
        sum += num;
    }
    return sum / numbers.size();
}

// Вычисление медианы
double calculate_median(vector<double> numbers) {
    if (numbers.empty()) {
        throw invalid_argument("Массив чисел пуст");
    }
    
    // Сортируем копию массива
    sort(numbers.begin(), numbers.end());
    
    size_t size = numbers.size();
    
    // Если нечетное количество элементов
    if (size % 2 == 1) {
        return numbers[size / 2];
    }
    // Если четное количество элементов
    else {
        return (numbers[size / 2 - 1] + numbers[size / 2]) / 2.0;
    }
}

// Функция для вывода справки
void print_help() {
    cout << "Использование: calculator [ОПЕРАЦИЯ] [ЧИСЛА...]\n\n";
    cout << "СТАТИСТИЧЕСКИЙ КАЛЬКУЛЯТОР (Вариант 5)\n";
    cout << "Количество операндов: от 5 до 7\n\n";
    
    cout << "Доступные операции:\n";
    cout << "  average - среднее арифметическое\n";
    cout << "  median  - медиана\n\n";
    
    cout << "Примеры:\n";
    cout << "  calculator average 10 20 30 40 50\n";
    cout << "  calculator median 5 2 8 4 6 7\n";
    cout << "  calculator help\n";
}

int main(int argc, char* argv[]) {
    // Если нет аргументов или запрошена справка
    if (argc == 1 || string(argv[1]) == "help") {
        print_help();
        return 0;
    }
    
    // Проверяем, есть ли операция
    if (argc < 3) {
        cerr << "Ошибка: слишком мало аргументов\n";
        print_help();
        return 1;
    }
    
    string operation = argv[1];
    
    // Проверяем количество операндов (5-7 для варианта 5)
    int operand_count = argc - 2;
    
    if (operand_count < 5 || operand_count > 7) {
        cerr << "Ошибка: требуется от 5 до 7 операндов\n";
        cerr << "Передано операндов: " << operand_count << "\n";
        return 1;
    }
    
    // Преобразуем аргументы в числа
    vector<double> numbers;
    
    for (int i = 2; i < argc; i++) {
        try {
            double num = stod(argv[i]);
            numbers.push_back(num);
        } catch (...) {
            cerr << "Ошибка: некорректное число: " << argv[i] << "\n";
            return 1;
        }
    }
    
    // Выполняем операцию
    try {
        double result;
        
        if (operation == "average") {
            result = calculate_average(numbers);
            cout << "Среднее арифметическое: " << result << "\n";
        }
        else if (operation == "median") {
            result = calculate_median(numbers);
            cout << "Медиана: " << result << "\n";
        }
        else {
            cerr << "Ошибка: неизвестная операция: " << operation << "\n";
            cerr << "Доступные операции: average, median\n";
            return 1;
        }
    } catch (const exception& e) {
        cerr << "Ошибка при вычислении: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
