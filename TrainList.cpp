#include "TrainList.h"
#include <iostream>
#include <stdexcept>

// ============================================================
// Конструктор — создаём пустой список
// ============================================================
TrainList::TrainList() : trains(nullptr), size(0), capacity(0) {
    // trains = nullptr — массив ещё не создан
    // size = 0 — элементов нет
    // capacity = 0 — память не выделена
    std::cout << "[TrainList] Создан пустой список" << std::endl;
}

// ============================================================
// Деструктор — освобождаем всю динамическую память
// ============================================================
TrainList::~TrainList() {
    std::cout << "[TrainList] Вызван деструктор, освобождаем память..." << std::endl;
    // Удаляем каждый объект в массиве
    for (int i = 0; i < size; i++) {
        delete trains[i];  // delete вызывает деструктор объекта и освобождает память
        trains[i] = nullptr; // обнуляем указатель (хорошая практика)
    }
    // Удаляем сам массив указателей
    delete[] trains;  // delete[] — для массивов, созданных через new[]
    trains = nullptr;
}

// ============================================================
// Конструктор копирования — глубокое копирование
// ============================================================
TrainList::TrainList(const TrainList& other) : trains(nullptr), size(0), capacity(0) {
    // Создаём новый массив нужного размера
    if (other.size > 0) {
        capacity = other.size;
        trains = new Train * [capacity];  // выделяем память под массив указателей
        for (int i = 0; i < other.size; i++) {
            // Копируем каждый объект через конструктор копирования
            // (предполагаем, что объекты одного типа — упрощение)
            trains[i] = new Train(*other.trains[i]);
        }
        size = other.size;
    }
    std::cout << "[TrainList] Вызван конструктор копирования" << std::endl;
}

// ============================================================
// Оператор присваивания
// ============================================================
TrainList& TrainList::operator=(const TrainList& other) {
    if (this != &other) {
        // Сначала очищаем текущий список
        for (int i = 0; i < size; i++) {
            delete trains[i];
        }
        delete[] trains;

        // Копируем из other
        size = 0;
        capacity = 0;
        trains = nullptr;

        if (other.size > 0) {
            capacity = other.size;
            trains = new Train * [capacity];
            for (int i = 0; i < other.size; i++) {
                trains[i] = new Train(*other.trains[i]);
            }
            size = other.size;
        }
    }
    return *this;
}

// ============================================================
// resize — увеличиваем массив в 2 раза, когда он заполнен
// ============================================================
void TrainList::resize() {
    int newCapacity = (capacity == 0) ? 2 : capacity * 2;
    // Если?? была 0 — берём 2, иначе удваиваем

    Train** newTrains = new Train * [newCapacity];  // создаём новый массив

    // Копируем старые указатели в новый массив
    for (int i = 0; i < size; i++) {
        newTrains[i] = trains[i];
    }

    // Удаляем старый массив (но не объекты, на которые он указывает!)
    delete[] trains;

    trains = newTrains;    // переключаемся на новый массив
    capacity = newCapacity; // обновляем ёмкость
}

// ============================================================
// add — добавить объект в конец списка
// ============================================================
void TrainList::add(Train* train) {
    if (size >= capacity) {
        resize();  // если места нет — увеличиваем массив
    }
    trains[size] = train;  // кладём указатель на объект в массив
    size++;                // увеличиваем счётчик
    std::cout << "[TrainList] Объект добавлен в конец списка (позиция " << size - 1 << ")" << std::endl;
}

// ============================================================
// addAt — добавить объект на конкретную позицию
// ============================================================
void TrainList::addAt(int position, Train* train) {
    // Проверяем корректность позиции
    if (position < 0 || position > size) {
        throw std::out_of_range("Ошибка: позиция вне диапазона (0.." + std::to_string(size) + ")");
    }

    if (size >= capacity) {
        resize();
    }

    // Сдвигаем все элементы справа от позиции на 1 вправо
    // Идём с конца, чтобы не затереть данные
    for (int i = size; i > position; i--) {
        trains[i] = trains[i - 1];
    }

    trains[position] = train;  // вставляем новый объект
    size++;
    std::cout << "[TrainList] Объект добавлен на позицию " << position << std::endl;
}

// ============================================================
// remove — удалить объект по индексу
// ============================================================
void TrainList::remove(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Ошибка: индекс вне диапазона (0.." + std::to_string(size - 1) + ")");
    }

    delete trains[index];  // удаляем объект (вызывается деструктор)

    // Сдвигаем все элементы слева от удалённого на 1 влево
    for (int i = index; i < size - 1; i++) {
        trains[i] = trains[i + 1];
    }

    size--;  // уменьшаем счётчик
    std::cout << "[TrainList] Объект удалён с позиции " << index << std::endl;
}

// ============================================================
// get — получить указатель на объект по индексу
// ============================================================
Train* TrainList::get(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Ошибка: индекс вне диапазона!");
    }
    return trains[index];
}

int TrainList::getSize() const {
    return size;
}

// ============================================================
// sortByTime — сортировка пузырьком по времени отправления
// ============================================================
void TrainList::sortByTime() {
    if (size <= 1) return;  // если 0 или 1 элемент — сортировать нечего

    // Сортировка пузырьком (bubble sort) — простая, но работает
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (*trains[j] < *trains[j + 1]) {
                // *trains[j] — разыменовываем указатель, получаем объект
                // operator< сравнивает по времени отправления
                // Меняем указатели местами (не сами объекты!)
                Train* temp = trains[j];
                trains[j] = trains[j + 1];
                trains[j + 1] = temp;
            }
        }
    }
    std::cout << "[TrainList] Список отсортирован по времени отправления" << std::endl;
}

// ============================================================
// printByDestination — найти и вывести поезда по пункту назначения
// ============================================================
void TrainList::printByDestination(const std::string& dest) const {
    bool found = false;  // флаг: нашли ли хоть один поезд

    for (int i = 0; i < size; i++) {
        // Сравниваем пункт назначения (регистрозависимо)
        if (trains[i]->getDestination() == dest) {
            std::cout << *trains[i] << std::endl;
            // trains[i] — указатель, но operator<< принимает ссылку,
            // поэтому происходит автоматическое разыменование
            found = true;
        }
    }

    if (!found) {
        std::cout << "Поездов в пункт \"" << dest << "\" не найдено." << std::endl;
    }
}

// ============================================================
// printAll — вывести все объекты списка
// ============================================================
void TrainList::printAll() const {
    if (size == 0) {
        std::cout << "Список пуст." << std::endl;
        return;
    }
    for (int i = 0; i < size; i++) {
        std::cout << "[" << i << "] " << *trains[i] << std::endl;
    }
}

// ============================================================
// edit — заменить объект по индексу
// ============================================================
void TrainList::edit(int index, Train* newTrain) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Ошибка: индекс вне диапазона!");
    }
    delete trains[index];      // удаляем старый объект
    trains[index] = newTrain;  // ставим новый
    std::cout << "[TrainList] Объект на позиции " << index << " отредактирован" << std::endl;
}
