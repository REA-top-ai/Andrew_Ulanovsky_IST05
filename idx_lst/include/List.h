#pragma once

class List
{
public:
    int value = 0;

    List* head = nullptr;
    List* tail = nullptr;
    List* next = nullptr;
    List* previous = nullptr;

    List();
    explicit List(const char* path);
    ~List();

    List(const List& other);
    List& operator=(const List& other);
    List(List&& other) noexcept;
    List& operator=(List&& other) noexcept;

    void add(int number);
    void remove(List* element);
    int size() const;
    void serialize(const char* path) const;

private:
    int count = 0;

    explicit List(int number);
    void clear() noexcept;
};