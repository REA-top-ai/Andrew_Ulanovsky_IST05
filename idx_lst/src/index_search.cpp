#include "Index.h"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[])
{
    if (argc != 4)
    {
        std::cerr << "Использование: index_search <список> <индекс> <число>\n";
        return 1;
    }

    try
    {
        std::string text = argv[3];
        std::size_t used = 0;
        int number = std::stoi(text, &used);

        if (used != text.size())
            throw std::invalid_argument("Некорректное число: " + text);

        List list(argv[1]);
        Index index(argv[2], &list);
        SearchResult* found = index.search(number);

        if (found->exact)
            std::cout << "Точное совпадение: " << found->exact->value << '\n';
        else if (found->second)
            std::cout << "Ближайшие: " << found->first->value
                      << " и " << found->second->value << '\n';
        else if (found->first)
            std::cout << "Ближайшее: " << found->first->value << '\n';
        else
            std::cout << "Список пуст\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}