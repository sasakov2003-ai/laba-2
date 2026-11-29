#include <iostream>   // стандартный ввод-вывод
#include <fstream>    // файловые потоки (ofstream для создания файла)
#include <string>     // строки
#include <stdexcept>  // исключения
#include <limits>     // numeric_limits для cin.ignore
#include <windows.h>  // ? НУЖЕН для SetConsoleCP / SetConsoleOutputCP

#include "Train.h"
#include "ExpressTrain.h"
#include "LocalTrain.h"
#include "TrainList.h"
#include "QuoteExtractor.h"

using namespace std;

// ============================================================
// Создаёт тестовый файл HELLO.txt в рабочей папке
// ============================================================
void createTestFile() {
    ofstream out("HELLO.txt");
    out << "Меня зовут Саша. Я студент ГУАП.\n";
    out << "\"Технологии программирования\" - интересный курс.\n";
    out << "Преподаватель сказал: \"Сдавайте лабу до пятницы\".\n";
    out << "Здесь нет цитат, просто обычный текст.\n";
    out << "Еще одна \"знаменитая фраза\" из учебника.\n";
    out.close();
    cout << "[INFO] Тестовый файл HELLO.txt создан" << endl;
}

// ============================================================
// Вспомогательная функция: создать объект по выбору пользователя
// ============================================================
Train* createTrainFromInput() {
    int type;
    cout << "\nВыберите тип поезда:" << endl;
    cout << "  1 - Обычный поезд (Train)" << endl;
    cout << "  2 - Скорый поезд (ExpressTrain)" << endl;
    cout << "  3 - Пригородный поезд (LocalTrain)" << endl;
    cout << "Ваш выбор: ";
    cin >> type;

    try {
        if (type == 1) {
            Train* t = new Train();
            cin >> *t;
            return t;
        }
        else if (type == 2) {
            ExpressTrain* t = new ExpressTrain();
            cin >> *t;
            return t;
        }
        else if (type == 3) {
            LocalTrain* t = new LocalTrain();
            cin >> *t;
            return t;
        }
        else {
            throw invalid_argument("Неверный тип поезда!");
        }
    }
    catch (const exception& e) {
        cerr << "Ошибка при создании поезда: " << e.what() << endl;
        return nullptr;
    }
}

// ============================================================
// Меню задания 1: Работа со списком поездов
// ============================================================
void menuTask1() {
    TrainList list;
    int choice;

    do {
        cout << "\n========== МЕНЮ: Список поездов ==========" << endl;
        cout << "1. Добавить поезд в конец списка" << endl;
        cout << "2. Добавить поезд на конкретную позицию" << endl;
        cout << "3. Удалить поезд по индексу" << endl;
        cout << "4. Редактировать поезд по индексу" << endl;
        cout << "5. Вывести все поезда" << endl;
        cout << "6. Сортировать по времени отправления" << endl;
        cout << "7. Найти поезда по пункту назначения" << endl;
        cout << "8. Вернуться в главное меню" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        try {
            switch (choice) {
            case 1: {
                Train* t = createTrainFromInput();
                if (t != nullptr) list.add(t);
                break;
            }
            case 2: {
                int pos;
                cout << "Введите позицию (0.." << list.getSize() << "): ";
                cin >> pos;
                Train* t = createTrainFromInput();
                if (t != nullptr) list.addAt(pos, t);
                break;
            }
            case 3: {
                int idx;
                cout << "Введите индекс для удаления (0.." << list.getSize() - 1 << "): ";
                cin >> idx;
                list.remove(idx);
                break;
            }
            case 4: {
                int idx;
                cout << "Введите индекс для редактирования (0.." << list.getSize() - 1 << "): ";
                cin >> idx;
                Train* t = createTrainFromInput();
                if (t != nullptr) list.edit(idx, t);
                break;
            }
            case 5:
                cout << "\n--- Все поезда ---" << endl;
                list.printAll();
                break;
            case 6:
                list.sortByTime();
                cout << "\n--- После сортировки ---" << endl;
                list.printAll();
                break;
            case 7: {
                string dest;
                cout << "Введите пункт назначения: ";
                cin >> dest;
                cout << "\n--- Поезда в \"" << dest << "\" ---" << endl;
                list.printByDestination(dest);
                break;
            }
            case 8:
                cout << "Выход из меню задания 1." << endl;
                break;
            default:
                cout << "Неверный выбор! Попробуйте снова." << endl;
            }
        }
        catch (const exception& e) {
            cerr << "\n[ИСКЛЮЧЕНИЕ] " << e.what() << endl;
        }
    } while (choice != 8);
}

// ============================================================
// Меню задания 2: Цитаты из файла
// ============================================================
void menuTask2() {
    string filename;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nВведите имя файла (например HELLO.txt): ";
    getline(cin, filename);

    try {
        QuoteExtractor extractor(filename);
        extractor.extractQuotes();
    }
    catch (const exception& e) {
        cerr << "\n[ИСКЛЮЧЕНИЕ] " << e.what() << endl;
    }
}

// ============================================================
// Главная функция
// ============================================================
int main() {
    SetConsoleCP(1251);        // кодовая страница ВВОДА консоли = Windows-1251
    SetConsoleOutputCP(1251);  // кодовая страница ВЫВОДА консоли = Windows-1251
    //setlocale(LC_ALL, "Russian");

    //createTestFile();

    int mainChoice;
    do {
        cout << "\n========================================" << endl;
        cout << "   ГЛАВНОЕ МЕНЮ" << endl;
        cout << "========================================" << endl;
        cout << "1. Задание 1: Список поездов (стандартные потоки)" << endl;
        cout << "2. Задание 2: Цитаты из файла (файловые потоки)" << endl;
        cout << "0. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> mainChoice;

        switch (mainChoice) {
        case 1: menuTask1(); break;
        case 2: menuTask2(); break;
        case 0: cout << "До свидания!" << endl; break;
        default: cout << "Неверный выбор!" << endl;
        }
    } while (mainChoice != 0);

    return 0;
}
