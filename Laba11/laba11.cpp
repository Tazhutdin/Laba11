#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <iterator>

#include <windows.h>  // Для Windows

// Функция для установки UTF-8 кодировки в консоли
void setConsoleUTF8() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// Функция для вывода содержимого вектора
void printVector(const std::vector<int>& vec, const std::string& title) {
    std::cout << title << " [";
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        std::cout << *it;
        if (std::next(it) != vec.end()) std::cout << ", ";
    }
    std::cout << "]\n";
}

// Функция для вывода содержимого дека
void printDeque(const std::deque<int>& deq, const std::string& title) {
    std::cout << title << " [";
    for (auto it = deq.begin(); it != deq.end(); ++it) {
        std::cout << *it;
        if (std::next(it) != deq.end()) std::cout << ", ";
    }
    std::cout << "]\n";
}

// Копирование из вектора в дек с использованием итераторов
void copyVectorToDeque(const std::vector<int>& source, std::deque<int>& dest) {
    dest.clear();

    // Способ 1: циклический перебор
    // for (auto it = source.begin(); it != source.end(); ++it) {
    //     dest.push_back(*it);
    // }

    // Способ 2: с помощью std::copy (более идиоматичный)
    std::copy(source.begin(), source.end(), std::back_inserter(dest));
}

// Копирование из дека в вектор с использованием итераторов
void copyDequeToVector(const std::deque<int>& source, std::vector<int>& dest) {
    dest.clear();

    // Циклический перебор с демонстрацией разных типов итераторов
    std::cout << "  Использую константные итераторы дека: ";
    for (auto it = source.cbegin(); it != source.cend(); ++it) {
        dest.push_back(*it);
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

// Дополнительная функция: синхронизация с изменением порядка
void synchronizedCopyWithTransform(const std::vector<int>& source,
    std::deque<int>& dest,
    int multiplier) {
    dest.clear();
    std::transform(source.begin(), source.end(),
        std::back_inserter(dest),
        [multiplier](int x) { return x * multiplier; });
}

// Демонстрация обратных итераторов
void demonstrateReverseIterators(const std::deque<int>& deq, std::vector<int>& vec) {
    std::cout << "\n=== Демонстрация обратных итераторов ===\n";
    vec.clear();

    // Копирование в обратном порядке с помощью обратных итераторов
    std::copy(deq.rbegin(), deq.rend(), std::back_inserter(vec));

    printDeque(deq, "Исходный дек");
    printVector(vec, "Вектор (обратный порядок)");
}

int main() {
    setConsoleUTF8();

    std::cout << "=== Лабораторная работа: Синхронизация данных ===\n";
    std::cout << "Контейнеры: vector <-> deque\n\n";

    // Создаем исходный вектор с данными
    std::vector<int> sourceVector = { 10, 20, 30, 40, 50, 60, 70 };
    std::deque<int> targetDeque;
    std::vector<int> resultVector;

    // Демонстрация 1: Копирование из вектора в дек
    std::cout << "1. Копирование из VECTOR в DEQUE:\n";
    printVector(sourceVector, "  Исходный вектор");

    copyVectorToDeque(sourceVector, targetDeque);
    printDeque(targetDeque, "  Полученный дек");

    // Демонстрация 2: Копирование из дека обратно в вектор
    std::cout << "\n2. Копирование из DEQUE в VECTOR:\n";
    printDeque(targetDeque, "  Исходный дек");

    copyDequeToVector(targetDeque, resultVector);
    printVector(resultVector, "  Полученный вектор");

    // Демонстрация 3: Синхронизация с преобразованием
    std::cout << "\n3. Синхронизация с умножением на 2:\n";
    printVector(sourceVector, "  Исходный вектор");

    synchronizedCopyWithTransform(sourceVector, targetDeque, 2);
    printDeque(targetDeque, "  Дек (элементы * 2)");

    // Демонстрация 4: Работа с обратными итераторами
    demonstrateReverseIterators(targetDeque, resultVector);

    // Демонстрация 5: Использование вставки в начало дека
    std::cout << "\n=== Демонстрация вставки в начало дека ===\n";
    std::deque<int> anotherDeque;
    std::vector<int> numbers = { 100, 200, 300 };

    // Копируем, но добавляем в начало дека (обратный порядок)
    std::cout << "  Вектор: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    for (auto it = numbers.begin(); it != numbers.end(); ++it) {
        anotherDeque.push_front(*it);
    }

    std::cout << "  Дек (push_front): ";
    for (auto it = anotherDeque.begin(); it != anotherDeque.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    // Демонстрация 6: Проверка на равенство с помощью итераторов
    std::cout << "\n=== Проверка синхронизации ===\n";
    std::vector<int> syncVector = { 1, 2, 3, 4, 5 };
    std::deque<int> syncDeque;

    copyVectorToDeque(syncVector, syncDeque);

    bool isEqual = std::equal(syncVector.begin(), syncVector.end(),
        syncDeque.begin(), syncDeque.end());

    std::cout << "  Вектор и дек " << (isEqual ? "синхронизированы" : "не синхронизированы")
        << std::endl;

    // Добавляем элемент в дек
    syncDeque.push_back(6);
    isEqual = std::equal(syncVector.begin(), syncVector.end(),
        syncDeque.begin(), syncDeque.end());

    std::cout << "  После добавления элемента: "
        << (isEqual ? "синхронизированы" : "не синхронизированы")
        << std::endl;

    return 0;
}