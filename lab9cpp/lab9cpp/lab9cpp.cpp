// lab9cpp.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <map>
#include <vector>
#include <random>
#include <algorithm>

const int V_SIZE = 5;
const int KEY_COUNT = 5;
const int KEY_FOUND = 3;

/**
 * @brief Выводит одно значение.
 * @tparam T Тип значения, поддерживающий вывод через <<.
 * @param value Значение для вывода.
 * @return Ничего.
 */
template <typename T>
void printValue(const T& value) {
    std::cout << value;
}

/**
 * @brief Выводит элементы вектора в квадратных скобках.
 * @tparam T Тип элементов вектора, поддерживающий вывод через <<.
 * @param values Вектор для вывода.
 * @return Ничего.
 */
template <typename T>
void printValue(const std::vector<T>& values) {
    std::cout << "[";
    std::for_each(values.begin(), values.end(), [](const auto& value) {
        std::cout << value << " ";
        });
    std::cout << "]";
}

/**
 * @brief Выводит пары мапы в формате «ключ: значение».
 * @tparam T Тип мапы с ключами и значениями, доступными для вывода.
 * @param m Мапа для вывода.
 * @return Ничего.
 */
template <typename T>
void printMap(const T& m) {
    std::for_each(m.begin(), m.end(), [](const auto& pair) {
        std::cout << pair.first << ": ";
        printValue(pair.second);
        std::cout << "\n";
        });
    std::cout << "\n";
}

int main()
{
    std::random_device dr;
    std::mt19937 engine(dr());
    std::uniform_int_distribution<int> ind(1, 100);

    std::map<int, std::vector<int>> myMap;

    std::map<int, std::vector<int>> myMap1{
        {1, {12, 30}},
        {2, {7, 88, 15}},
    };

    for (int i = 1; i <= KEY_COUNT; i++) {
        std::vector<int> v;
        for (int j = 0; j < V_SIZE; j++) {
            v.push_back(ind(engine));
        }
        myMap[i] = v;
    }

    printMap(myMap);
    printMap(myMap1);

    std::for_each(myMap.begin(), myMap.end(), [](auto& pair) {
        std::sort(pair.second.begin(), pair.second.end(), [](int a, int b) {
            return a < b;
            });
        });

    printMap(myMap);
    
    auto itKeyFind = myMap.find(KEY_FOUND);
    if (itKeyFind != myMap.end()) {
        auto numFind = std::find_if(itKeyFind->second.begin(), itKeyFind->second.end(), [](int num) {
            return num % 7 == 0; 
            });

        if (numFind != itKeyFind->second.end()) {
            std::cout << *numFind << "\n";
        }
        else {
            std::cout << "no number divisible by 7 found" << "\n";
        }
    }
    else {
        std::cout << "key not found" << "\n";
    }


    std::vector<int> unusialNumders;

    auto collectSpecial = [&unusialNumders](const auto& pair) {
        std::for_each(pair.second.begin(), pair.second.end(), [&unusialNumders](int number) {
            if (number >= 80 && number <= 100) {
                unusialNumders.push_back(number);
            }
            });
        };

    std::for_each(myMap.begin(), myMap.end(), collectSpecial);

    if (unusialNumders.empty()) {
        std::cout << "no numbers from 80 to 100 found";
    }
    else {
        std::for_each(unusialNumders.begin(), unusialNumders.end(), [](int number) {
            std::cout << number << " ";
            });
    }
    std::cout << "\n";

    return 0;
}