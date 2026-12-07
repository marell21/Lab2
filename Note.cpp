#define _CRT_SECURE_NO_WARNINGS
#include "Note.h"
#include <cstring>
#include <stdexcept>
#include <iomanip>

void Note::copyString(char *&dest, const char *src)
{
    if (src != nullptr)
    {
        int len = (int)strlen(src);
        char *newStr = new char[len + 1];
        strcpy(newStr, src);
        delete[] dest;
        dest = newStr;
    }
    else
    {
        delete[] dest;
        dest = nullptr;
    }
}

// Конструктор без параметров
Note::Note()
{
    lastName = new char[1]{0};
    firstName = new char[1]{0};
    phoneNumber = new char[1]{0};
    birthday[0] = birthday[1] = birthday[2] = 0;
    std::cout << "[Лог] КОНСТРУКТОР БЕЗ ПАРАМЕТРОВ. Адрес: " << this << "\n";
}

// Конструктор с параметрами
Note::Note(const char *lName, const char *fName, const char *phone, int d, int m, int y)
{
    lastName = nullptr;
    firstName = nullptr;
    phoneNumber = nullptr;
    setLastName(lName);
    setFirstName(fName);
    setPhone(phone);
    setBirthday(d, m, y);
    std::cout << "[Лог] КОНСТРУКТОР С ПАРАМЕТРАМИ. Адрес: " << this << "\n";
}

// Конструктор копирования
Note::Note(const Note &other)
{
    lastName = nullptr;
    firstName = nullptr;
    phoneNumber = nullptr;
    copyString(lastName, other.lastName);
    copyString(firstName, other.firstName);
    copyString(phoneNumber, other.phoneNumber);
    for (int i = 0; i < 3; i++)
        birthday[i] = other.birthday[i];
    std::cout << "[Лог] КОНСТРУКТОР КОПИРОВАНИЯ. Адрес: " << this << "\n";
}

// Деструктор
Note::~Note()
{
    delete[] lastName;
    delete[] firstName;
    delete[] phoneNumber;
    std::cout << "[Лог] ДЕСТРУКТОР. Адрес: " << this << "\n";
}

// Оператор присваивания
Note &Note::operator=(const Note &other)
{
    if (this != &other)
    {
        copyString(lastName, other.lastName);
        copyString(firstName, other.firstName);
        copyString(phoneNumber, other.phoneNumber);
        for (int i = 0; i < 3; i++)
            birthday[i] = other.birthday[i];
    }
    return *this;
}

// Сеттеры
void Note::setLastName(const char *val)
{
    if (!val || strlen(val) == 0)
        throw std::invalid_argument("Фамилия не может быть пустой!");
    copyString(lastName, val);
}
void Note::setFirstName(const char *val)
{
    if (!val || strlen(val) == 0)
        throw std::invalid_argument("Имя не может быть пустым!");
    copyString(firstName, val);
}
void Note::setPhone(const char *val)
{
    if (!val || strlen(val) < 5)
        throw std::invalid_argument("Телефон слишком короткий!");
    copyString(phoneNumber, val);
}
void Note::setBirthday(int d, int m, int y)
{
    if (d < 1 || d > 31)
        throw std::invalid_argument("Неверный день!");
    if (m < 1 || m > 12)
        throw std::invalid_argument("Неверный месяц!");
    if (y < 1900 || y > 2026)
        throw std::invalid_argument("Неверный год!");
    birthday[0] = d;
    birthday[1] = m;
    birthday[2] = y;
}

// Сравнение по дате рождения (true, если текущий старше)
bool Note::isOlder(const Note &other) const
{
    if (birthday[2] != other.birthday[2])
        return birthday[2] < other.birthday[2];
    if (birthday[1] != other.birthday[1])
        return birthday[1] < other.birthday[1];
    return birthday[0] < other.birthday[0];
}

// Перегрузка вывода
std::ostream &operator<<(std::ostream &os, const Note &note)
{
    os << note.lastName << " " << note.firstName
       << ", тел: " << note.phoneNumber
       << ", ДР: " << note.birthday[0] << "." << note.birthday[1] << "." << note.birthday[2];
    return os;
}

// Перегрузка ввода
std::istream &operator>>(std::istream &is, Note &note)
{
    char tempL[256], tempF[256], tempP[256];
    int d, m, y;
    std::cout << "Фамилия: ";
    if (!(is >> std::setw(256) >> tempL))
        throw std::runtime_error("Ошибка ввода!");
    std::cout << "Имя: ";
    if (!(is >> std::setw(256) >> tempF))
        throw std::runtime_error("Ошибка ввода!");
    std::cout << "Телефон: ";
    if (!(is >> std::setw(256) >> tempP))
        throw std::runtime_error("Ошибка ввода!");
    std::cout << "Дата рождения (дд мм гггг): ";
    if (!(is >> d >> m >> y))
        throw std::runtime_error("Ошибка ввода!");
    note.setLastName(tempL);
    note.setFirstName(tempF);
    note.setPhone(tempP);
    note.setBirthday(d, m, y);
    return is;
}