#include "List.h"

#include <exception>
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Использование: deduplicate_list <файл>\n";
        return 1;
    }

    try
    {
        List list(argv[1]);
        int before = list.size();

        for (List* current = list.head; current; current = current->next)
        {
            List* checked = current->next;

            while (checked)
            {
                List* following = checked->next;

                if (checked->value == current->value)
                    list.remove(checked);

                checked = following;
            }
        }

        list.serialize(argv[1]);
        std::cout << "Было чисел: " << before
                  << ", осталось: " << list.size() << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}