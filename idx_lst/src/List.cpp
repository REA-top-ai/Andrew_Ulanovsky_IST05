#include "List.h"

#include <fstream>
#include <stdexcept>
#include <utility>

List::List() = default;

List::List(int number) : value(number) {}

List::List(const char* path) : List()
{
    std::ifstream file(path, std::ios::binary);
    if (!file)
        throw std::runtime_error("Не удалось открыть список");

    try
    {
        int number;
        while (file.read(reinterpret_cast<char*>(&number), sizeof(number)))
            add(number);

        if (!file.eof() || file.gcount() != 0)
            throw std::runtime_error("Ошибка чтения списка");
    }
    catch (...)
    {
        clear();
        throw;
    }
}

List::~List()
{
    clear();
}

void List::clear() noexcept
{
    if (head == this)
    {
        List* current = next;
        while (current)
        {
            List* following = current->next;
            current->next = nullptr;
            delete current;
            current = following;
        }
    }

    value = 0;
    count = 0;
    head = tail = next = previous = nullptr;
}

List::List(const List& other) : List()
{
    try
    {
        for (List* current = other.head; current; current = current->next)
            add(current->value);
    }
    catch (...)
    {
        clear();
        throw;
    }
}

List& List::operator=(const List& other)
{
    if (this != &other)
    {
        List copy(other);
        *this = std::move(copy);
    }
    return *this;
}

List::List(List&& other) noexcept : List()
{
    *this = std::move(other);
}

List& List::operator=(List&& other) noexcept
{
    if (this == &other)
        return *this;

    clear();
    if (other.count == 0)
        return *this;

    value = other.value;
    count = other.count;
    head = this;
    next = other.next;
    tail = (other.tail == &other) ? this : other.tail;

    if (next)
        next->previous = this;

    other.value = 0;
    other.count = 0;
    other.head = other.tail = other.next = nullptr;
    return *this;
}

void List::add(int number)
{
    if (count == 0)
    {
        value = number;
        head = tail = this;
    }
    else
    {
        List* item = new List(number);
        item->previous = tail;
        tail->next = item;
        tail = item;
    }
    ++count;
}

void List::remove(List* element)
{
    List* current = head;
    while (current && current != element)
        current = current->next;

    if (!current)
        throw std::invalid_argument("Элемента нет в списке");

    if (current == this)
    {
        if (!next)
        {
            clear();
            return;
        }

        List* removed = next;
        value = removed->value;
        next = removed->next;

        if (next)
            next->previous = this;
        else
            tail = this;

        removed->next = nullptr;
        delete removed;
    }
    else
    {
        current->previous->next = current->next;

        if (current->next)
            current->next->previous = current->previous;
        else
            tail = current->previous;

        current->next = nullptr;
        delete current;
    }
    --count;
}

int List::size() const
{
    return count;
}

void List::serialize(const char* path) const
{
    std::ofstream file(path, std::ios::binary);
    if (!file)
        throw std::runtime_error("Не удалось создать файл списка");

    for (List* current = head; current; current = current->next)
    {
        file.write(reinterpret_cast<const char*>(&current->value),
                   sizeof(current->value));

        if (!file)
            throw std::runtime_error("Ошибка записи списка");
    }

    file.close();
    if (!file)
        throw std::runtime_error("Ошибка закрытия файла списка");
}