#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <stdexcept>
#include "Note.h"

using namespace std;

// Добавить запись на любую позицию (со сдвигом)
void addNoteAt(Note **&arr, int &count, int pos, const Note &newNote)
{
    if (pos < 0 || pos > count)
        throw out_of_range("Неверная позиция!");
    Note **newArr = new Note *[count + 1];
    for (int i = 0; i < pos; i++)
        newArr[i] = arr[i];
    newArr[pos] = new Note(newNote);
    for (int i = pos; i < count; i++)
        newArr[i + 1] = arr[i];
    delete[] arr;
    arr = newArr;
    count++;
}

// Удалить запись по индексу
void deleteNoteAt(Note **&arr, int &count, int pos)
{
    if (pos < 0 || pos >= count)
        throw out_of_range("Неверная позиция!");
    delete arr[pos];
    Note **newArr = nullptr;
    if (count - 1 > 0)
    {
        newArr = new Note *[count - 1];
        for (int i = 0, j = 0; i < count; i++)
            if (i != pos)
            {
                newArr[j] = arr[i];
                j++;
            }
    }
    delete[] arr;
    arr = newArr;
    count--;
}

// Сортировка по дате рождения (пузырёк)
void sortNotes(Note **arr, int count)
{
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (!arr[j]->isOlder(*arr[j + 1]))
            {
                Note *t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    Note **database = nullptr;
    int count = 0, choice;

    while (true)
    {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Добавить запись на любую позицию\n";
        cout << "2. Удалить запись\n";
        cout << "3. Редактировать запись\n";
        cout << "4. Вывести все записи\n";
        cout << "5. Отсортировать по дате рождения\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка ввода!\n";
            continue;
        }

        try
        {
            if (choice == 1)
            {
                int pos;
                cout << "Позиция (0.." << count << "): ";
                cin >> pos;
                Note n;
                cin >> n;
                addNoteAt(database, count, pos, n);
                cout << "Добавлено.\n";
            }
            else if (choice == 2)
            {
                if (count == 0)
                {
                    cout << "Пусто.\n";
                    continue;
                }
                int pos;
                cout << "Индекс: ";
                cin >> pos;
                deleteNoteAt(database, count, pos);
                cout << "Удалено.\n";
            }
            else if (choice == 3)
            {
                if (count == 0)
                {
                    cout << "Пусто.\n";
                    continue;
                }
                int pos;
                cout << "Индекс: ";
                cin >> pos;
                if (pos < 0 || pos >= count)
                    throw out_of_range("Неверный индекс!");
                cin >> *database[pos];
                cout << "Обновлено.\n";
            }
            else if (choice == 4)
            {
                if (count == 0)
                    cout << "Пусто.\n";
                for (int i = 0; i < count; i++)
                    cout << i << ": " << *database[i] << "\n";
            }
            else if (choice == 5)
            {
                sortNotes(database, count);
                cout << "Отсортировано.\n";
            }
            else if (choice == 0)
            {
                break;
            }
            else
            {
                cout << "Нет такого пункта.\n";
            }
        }
        catch (const exception &e)
        {
            cout << "Исключение: " << e.what() << "\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    // Очистка памяти
    if (database)
    {
        for (int i = 0; i < count; i++)
            delete database[i];
        delete[] database;
    }
    return 0;
}