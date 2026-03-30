#pragma once

class Object {
    static int count; // Лічильник об'єктів
public:
    Object();
    Object(const Object&);
    virtual ~Object(); // Віртуальний деструктор для правильного видалення нащадків

    static int GetCount();
};