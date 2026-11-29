#ifndef TRAIN_LIST_H
#define TRAIN_LIST_H

#include "Train.h"

// Класс для управления динамическим массивом указателей на Train
// Без STL контейнеров — всё вручную!
class TrainList {
private:
    Train** trains;   // массив указателей на объекты Train (двойной указатель)
    // Train* — указатель на один объект
    // Train** — указатель на массив таких указателей
    int size;         // текущее количество элементов в списке
    int capacity;     // текущая ёмкость массива (сколько можем хранить без перераспределения)

    void resize();    // вспомогательный метод для увеличения массива

public:
    TrainList();                          // конструктор
    ~TrainList();                         // деструктор
    TrainList(const TrainList& other);    // конструктор копирования
    TrainList& operator=(const TrainList& other); // оператор присваивания

    void add(Train* train);               // добавить объект в конец
    void addAt(int position, Train* train); // добавить на конкретную позицию
    void remove(int index);               // удалить объект по индексу
    Train* get(int index) const;          // получить объект по индексу
    int getSize() const;                  // получить размер списка

    void sortByTime();                    // сортировка по времени отправления
    void printByDestination(const std::string& dest) const; // поиск по пункту назначения
    void printAll() const;                // вывести все объекты
    void edit(int index, Train* newTrain); // редактировать объект по индексу
};

#endif
