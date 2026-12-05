#define _CRT_SECURE_NO_WARNINGS
#include "Note.h"
#include <cstring>
#include <stdexcept>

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

Note::Note()
{
    lastName = new char[1]{0};
    firstName = new char[1]{0};
    phoneNumber = new char[1]{0};
    birthday[0] = birthday[1] = birthday[2] = 0;
    std::cout << "[Лог] Конструктор без параметров. Адрес: " << this << "\n";
}

Note::Note(const char *lName, const char *fName, const char *phone, int d, int m, int y)
{
    lastName = nullptr;
    firstName = nullptr;
    phoneNumber = nullptr;
    setLastName(lName);
    setFirstName(fName);
    setPhone(phone);
    setBirthday(d, m, y);
    std::cout << "[Лог] Конструктор с параметрами. Адрес: " << this << "\n";
}

Note::~Note()
{
    delete[] lastName;
    delete[] firstName;
    delete[] phoneNumber;
    std::cout << "[Лог] Деструктор. Адрес: " << this << "\n";
}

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

std::ostream &operator<<(std::ostream &os, const Note &note)
{
    os << note.lastName << " " << note.firstName
       << ", тел: " << note.phoneNumber
       << ", ДР: " << note.birthday[0] << "." << note.birthday[1] << "." << note.birthday[2];
    return os;
}