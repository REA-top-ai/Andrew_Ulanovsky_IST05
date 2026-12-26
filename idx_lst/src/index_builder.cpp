#include "Index.h"

#include <exception>
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        std::cerr << "Использование: index_builder <список> <индекс>\n";
        return 1;
    }

    try
    {
        List list(argv[1]);
        Index index(&list);

        index.serialize(argv[2]);
        std::cout << "Индекс сохранён для " << list.size() << " чисел\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}