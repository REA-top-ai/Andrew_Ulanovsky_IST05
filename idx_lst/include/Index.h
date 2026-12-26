#pragma once

#include "List.h"

struct SearchResult
{
    List* exact = nullptr;
    List* first = nullptr;
    List* second = nullptr;
};

class Index
{
public:
    Index* left = nullptr;
    Index* right = nullptr;

    explicit Index(List* list);
    Index(const char* path, List* list);
    ~Index();

    Index(const Index&) = delete;
    Index& operator=(const Index&) = delete;
    Index(Index&&) = delete;
    Index& operator=(Index&&) = delete;

    void add(List* element);
    SearchResult* search(int number);
    void rebalance();
    void serialize(const char* path) const;

private:
    List* list = nullptr;
    List* element = nullptr;
    SearchResult result;

    Index(List* list, List* element);
};