#include "List.h"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cerr << "Использование: list_builder <файл> <числа...>\n";
        return 1;
    }

    try
    {
        List list;

        for (int i = 2; i < argc; ++i)
        {
            std::string text = argv[i];
            std::size_t used = 0;
            int number = std::stoi(text, &used);

            if (used != text.size())
                throw std::invalid_argument("Некорректное число: " + text);

            list.add(number);
        }

        list.serialize(argv[1]);
        std::cout << "Сохранено чисел: " << list.size() << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}