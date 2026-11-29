#ifndef QUOTE_EXTRACTOR_H
#define QUOTE_EXTRACTOR_H

#include <string>
#include <fstream>   // для работы с файлами (ifstream)
#include <sstream>   // для строковых потоков (istringstream)

class QuoteExtractor {
private:
    std::string filename;  // имя файла для чтения

public:
    QuoteExtractor(std::string file);  // конструктор с именем файла
    ~QuoteExtractor();                  // деструктор

    void extractQuotes();  // метод: читает файл и выводит цитаты
};

#endif
