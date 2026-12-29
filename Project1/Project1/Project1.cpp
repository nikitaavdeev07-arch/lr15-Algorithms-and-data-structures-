// Project1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

// 1. Вычисление префикс-функции строки s.
vector<int> computePrefixFunction(const string& s) {
    int n = static_cast<int>(s.length());
    vector<int> pi(n, 0);

    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];                     // текущая длина совпавшего префикса
        while (j > 0 && s[i] != s[j]) {        // откат по префикс-функции
            j = pi[j - 1];
        }
        if (s[i] == s[j]) {
            j++;                               // символы совпали — расширяем префикс
        }
        pi[i] = j;
    }
    return pi;
}

// 2. Алгоритм КМП: поиск всех вхождений образца pattern в текст text.
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> positions;
    int n = static_cast<int>(text.length());
    int m = static_cast<int>(pattern.length());

    if (m == 0 || m > n) return positions;     // пустой образец или он длиннее текста

    vector<int> pi = computePrefixFunction(pattern);

    int j = 0;                                 // число совпавших символов образца
    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];                     // сдвиг образца по префикс-функции
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {                          // найдено полное вхождение
            positions.push_back(i - m + 1);
            j = pi[j - 1];                     // продолжаем поиск (перекрытия допустимы)
        }
    }
    return positions;
}

// ----------------------------------------------------------------------------
// 3. STL-часть: подсчёт частоты слов в тексте.
map<string, int> countWordFrequency(const string& text) {
    map<string, int> freq;
    istringstream iss(text);
    string word;

    while (iss >> word) {
        // Нормализация: оставляем только буквы/цифры, приводим к нижнему регистру
        string cleaned;
        for (char c : word) {
            unsigned char uc = static_cast<unsigned char>(c);
            if (isalnum(uc)) {
                cleaned += static_cast<char>(tolower(uc));
            }
        }
        if (!cleaned.empty()) {
            freq[cleaned]++;                   // инкремент счётчика в map
        }
    }
    return freq;
}

// Вспомогательная функция: вывод позиций вхождений и визуализация.
void printOccurrences(const string& text, const string& pattern,
    const vector<int>& positions) {
    cout << "\n--- Результаты поиска КМП ---\n";
    cout << "Текст  : " << text << "\n";
    cout << "Образец: " << pattern << "\n";

    if (positions.empty()) {
        cout << "Вхождений не найдено.\n";
        return;
    }

    cout << "Найдено вхождений: " << positions.size() << "\n";
    cout << "Позиции: ";
    for (int pos : positions) cout << pos << " ";
    cout << "\n\nВизуализация:\n" << text << "\n";
    for (int pos : positions) {
        cout << string(pos, ' ') << pattern << "\n";
    }
}

int main() {
    // ----- Ввод данных -----
    cout << "=== Лабораторная работа №15. Вариант 1 ===\n\n";

    string text, pattern;

    cout << "Введите текст:\n";
    getline(cin, text);

    cout << "\nВведите образец для поиска:\n";
    getline(cin, pattern);

    // Демонстрация префикс-функции образца
    vector<int> pi = computePrefixFunction(pattern);
    cout << "\nПрефикс-функция образца: ";
    for (int x : pi) cout << x << " ";
    cout << "\n";

    // Поиск всех вхождений
    vector<int> positions = kmpSearch(text, pattern);
    printOccurrences(text, pattern, positions);

    // ----- Часть 2: STL -----
    cout << "\n--- Частота слов в тексте (STL: map + istringstream) ---\n";
    map<string, int> freq = countWordFrequency(text);

    // Вывод в алфавитном порядке (map уже упорядочен по ключу)
    for (const auto& [word, count] : freq) {
        cout << word << ": " << count << "\n";
    }

    // Дополнительно: самое частое слово (алгоритм STL max_element)
    if (!freq.empty()) {
        auto mostFrequent = max_element(
            freq.begin(), freq.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; }
        );
        cout << "\nСамое частое слово: \"" << mostFrequent->first
            << "\" (встречается " << mostFrequent->second << " раз)\n";
    }

    // ---------------------- Часть 3: применение ----------------------------
    // Слово с максимальной частотой ищем также как образец? (опционально)
    // Здесь просто показываем, что КМП и STL работают вместе.

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
