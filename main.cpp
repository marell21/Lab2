#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <cctype>
#include <stdexcept>
#include <iomanip>
#include "Note.h"

using namespace std;

// Проверка на тире в начале (с учётом пробелов)
bool startsWithDash(const char *str)
{
    while (*str && isspace((unsigned char)*str))
        str++;
    if (*str == '-')
        return true;
    if (strlen(str) >= 3 && (unsigned char)str[0] == 0xE2 && (unsigned char)str[1] == 0x80 && (unsigned char)str[2] == 0x94)
        return true;
    if ((unsigned char)str[0] == 0x97)
        return true;
    return false;
}

// Добавление на любую позицию
void addNoteAt(Note **&arr, int &count, int pos, const Note &newNote)
{
    if (pos < 0 || pos > count)
        throw out_of_range("Неверная позиция для вставки!");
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

// Удаление любого объекта
void deleteNoteAt(Note **&arr, int &count, int pos)
{
    if (pos < 0 || pos >= count)
        throw out_of_range("Неверная позиция для удаления!");
    delete arr[pos];
    Note **newArr = nullptr;
    if (count - 1 > 0)
    {
        newArr = new Note *[count - 1];
        for (int i = 0, j = 0; i < count; i++)
        {
            if (i != pos)
            {
                newArr[j] = arr[i];
                j++;
            }
        }
    }
    delete[] arr;
    arr = newArr;
    count--;
}

// Сортировка по дате рождения
void sortNotes(Note **arr, int count)
{
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (!arr[j]->isOlder(*arr[j + 1]))
            {
                Note *temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
}

// Поиск по телефону
void searchByPhone(Note **arr, int count, const char *phone)
{
    bool found = false;
    for (int i = 0; i < count; i++)
        if (strcmp(arr[i]->getPhone(), phone) == 0)
        {
            cout << "Найдено: " << *arr[i] << "\n";
            found = true;
        }
    if (!found)
        cout << "Человек с таким номером телефона не найден.\n";
}

// Задание 2: файловые и строковые потоки
void task2_FileProcessing()
{
    cout << "\n--- Задание 2: Обработка файла ---\n";
    ifstream file("input.txt");
    if (!file.is_open())
    {
        cout << "Ошибка: Не удалось открыть файл input.txt!\n";
        return;
    }
    stringstream ss;
    ss << file.rdbuf();
    file.close();
    ss.seekg(0, ios::end);
    int textSize = (int)ss.tellg();
    ss.seekg(0, ios::beg);
    char *sentence = new char[textSize + 1];
    int idx = 0;
    char ch;
    cout << "Предложения, начинающиеся с тире:\n";
    while (ss.get(ch))
    {
        sentence[idx++] = ch;
        if (ch == '.' || ch == '!' || ch == '?')
        {
            sentence[idx] = '\0';
            if (startsWithDash(sentence))
                cout << sentence << "\n";
            idx = 0;
        }
    }
    if (idx > 0)
    {
        sentence[idx] = '\0';
        if (startsWithDash(sentence))
            cout << sentence << "\n";
    }
    delete[] sentence;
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
        cout << "2. Удалить любой объект\n";
        cout << "3. Редактировать любую запись\n";
        cout << "4. Вывести все записи\n";
        cout << "5. Отсортировать по дате рождения\n";
        cout << "6. Поиск по номеру телефона\n";
        cout << "7. Задание 2 (Файлы и строки)\n";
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
                Note newNote;
                cin >> newNote;
                addNoteAt(database, count, pos, newNote);
                cout << "Добавлено.\n";
            }
            else if (choice == 2)
            {
                if (count == 0)
                {
                    cout << "База пуста.\n";
                    continue;
                }
                int pos;
                cout << "Индекс (0.." << count - 1 << "): ";
                cin >> pos;
                deleteNoteAt(database, count, pos);
                cout << "Удалено.\n";
            }
            else if (choice == 3)
            {
                if (count == 0)
                {
                    cout << "База пуста.\n";
                    continue;
                }
                int pos;
                cout << "Индекс (0.." << count - 1 << "): ";
                cin >> pos;
                if (pos < 0 || pos >= count)
                    throw out_of_range("Неверный индекс!");
                cin >> *database[pos];
                cout << "Обновлено.\n";
            }
            else if (choice == 4)
            {
                if (count == 0)
                    cout << "База пуста.\n";
                for (int i = 0; i < count; i++)
                    cout << i << ": " << *database[i] << "\n";
            }
            else if (choice == 5)
            {
                sortNotes(database, count);
                cout << "Отсортировано.\n";
            }
            else if (choice == 6)
            {
                char searchPhone[50];
                cout << "Телефон: ";
                cin >> setw(50) >> searchPhone;
                searchByPhone(database, count, searchPhone);
            }
            else if (choice == 7)
            {
                task2_FileProcessing();
            }
            else if (choice == 0)
                break;
            else
                cout << "Нет такого пункта.\n";
        }
        catch (const exception &e)
        {
            cout << "ИСКЛЮЧЕНИЕ: " << e.what() << "\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
    if (database)
    {
        for (int i = 0; i < count; i++)
            delete database[i];
        delete[] database;
    }
    cout << "Программа завершена.\n";
    return 0;
}