
#include "Index.h"

#include <fstream>
#include <stdexcept>
#include <utility>
#include <vector>

Index::Index(List* source, List* item) : list(source), element(item) {}

Index::Index(List* source) : list(source)
{
    if (!list)
        throw std::invalid_argument("Список не задан");

    try
    {
        for (List* item = list->head; item; item = item->next)
            add(item);

        rebalance();
    }
    catch (...)
    {
        delete left;
        delete right;
        left = right = nullptr;
        throw;
    }
}

Index::~Index()
{
    delete left;
    delete right;
}

void Index::add(List* item)
{
    if (!item)
        throw std::invalid_argument("Элемент списка не задан");

    if (!element)
    {
        element = item;
        return;
    }

    if (item->value < element->value)
    {
        if (left)
            left->add(item);
        else
            left = new Index(list, item);
    }
    else
    {
        if (right)
            right->add(item);
        else
            right = new Index(list, item);
    }
}

void Index::serialize(const char* path) const
{
    std::vector<int> positions;
    std::vector<const Index*> pending;

    if (element)
        pending.push_back(this);

    while (!pending.empty())
    {
        const Index* current = pending.back();
        pending.pop_back();

        int position = 0;
        List* item = list->head;

        while (item && item != current->element)
        {
            ++position;
            item = item->next;
        }

        if (!item)
            throw std::runtime_error("Элемент индекса отсутствует в списке");

        positions.push_back(position);

        if (current->right)
            pending.push_back(current->right);
        if (current->left)
            pending.push_back(current->left);
    }

    std::ofstream file(path, std::ios::binary);
    if (!file)
        throw std::runtime_error("Не удалось создать файл индекса");

    int count = static_cast<int>(positions.size());
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (int position : positions)
        file.write(reinterpret_cast<const char*>(&position), sizeof(position));

    file.close();
    if (!file)
        throw std::runtime_error("Ошибка записи индекса");
}

Index::Index(const char* path, List* source) : list(source)
{
    if (!list)
        throw std::invalid_argument("Список не задан");

    std::ifstream file(path, std::ios::binary);
    if (!file)
        throw std::runtime_error("Не удалось открыть индекс");

    int count = 0;
    file.read(reinterpret_cast<char*>(&count), sizeof(count));

    if (!file || count != list->size())
        throw std::runtime_error("Индекс не соответствует списку");

    std::vector<List*> items;
    for (List* item = list->head; item; item = item->next)
        items.push_back(item);

    std::vector<char> used(count, 0);

    try
    {
        for (int i = 0; i < count; ++i)
        {
            int position = 0;
            file.read(reinterpret_cast<char*>(&position), sizeof(position));

            if (!file || position < 0 || position >= count || used[position])
                throw std::runtime_error("Повреждён файл индекса");

            used[position] = 1;
            add(items[position]);
        }

        char extra;
        file.read(&extra, 1);

        if (file.gcount() != 0 || !file.eof())
            throw std::runtime_error("Повреждён файл индекса");

        rebalance();
    }
    catch (...)
    {
        delete left;
        delete right;
        left = right = nullptr;
        element = nullptr;
        throw;
    }
}

SearchResult* Index::search(int number)
{
    result = {};

    Index* current = this;

    while (current && current->element)
    {
        int value = current->element->value;

        if (value == number)
        {
            result.exact = current->element;
            return &result;
        }

        current = number < value ? current->left : current->right;
    }

    std::vector<const Index*> pending;

    if (element)
        pending.push_back(this);

    long long firstDistance = 0;
    long long secondDistance = 0;

    while (!pending.empty())
    {
        const Index* node = pending.back();
        pending.pop_back();

        List* candidate = node->element;
        long long distance = static_cast<long long>(candidate->value) - number;

        if (distance < 0)
            distance = -distance;

        if (!result.first || distance < firstDistance ||
            (distance == firstDistance &&
             candidate->value < result.first->value))
        {
            result.second = result.first;
            secondDistance = firstDistance;
            result.first = candidate;
            firstDistance = distance;
        }
        else if (!result.second || distance < secondDistance ||
                 (distance == secondDistance &&
                  candidate->value < result.second->value))
        {
            result.second = candidate;
            secondDistance = distance;
        }

        if (node->right)
            pending.push_back(node->right);

        if (node->left)
            pending.push_back(node->left);
    }

    return &result;
}

void Index::rebalance()
{
    std::vector<List*> ordered;
    std::vector<const Index*> pending;
    const Index* current = this;

    while (current || !pending.empty())
    {
        while (current)
        {
            pending.push_back(current);
            current = current->left;
        }

        current = pending.back();
        pending.pop_back();

        if (current->element)
            ordered.push_back(current->element);

        current = current->right;
    }

    if (ordered.empty())
        return;

    int middle = static_cast<int>(ordered.size()) / 2;
    Index balanced(list, ordered[middle]);

    struct Part
    {
        int begin;
        int end;
        Index* parent;
        bool leftSide;
    };

    std::vector<Part> parts;
    parts.push_back({0, middle, &balanced, true});
    parts.push_back({
        middle + 1,
        static_cast<int>(ordered.size()),
        &balanced,
        false
    });

    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        Part part = parts[i];

        if (part.begin >= part.end)
            continue;

        int center = part.begin + (part.end - part.begin) / 2;
        Index* child = new Index(list, ordered[center]);

        if (part.leftSide)
            part.parent->left = child;
        else
            part.parent->right = child;

        parts.push_back({part.begin, center, child, true});
        parts.push_back({center + 1, part.end, child, false});
    }

    std::swap(element, balanced.element);
    std::swap(left, balanced.left);
    std::swap(right, balanced.right);
}
