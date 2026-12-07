#ifndef NOTE_H
#define NOTE_H

#include <iostream>

class Note
{
private:
    char *lastName;
    char *firstName;
    char *phoneNumber;
    int birthday[3]; // [0] - день, [1] - месяц, [2] - год

    void copyString(char *&dest, const char *src);

public:
    Note();
    Note(const char *lName, const char *fName, const char *phone, int d, int m, int y);
    Note(const Note &other);
    ~Note();

    Note &operator=(const Note &other);

    friend std::ostream &operator<<(std::ostream &os, const Note &note);
    friend std::istream &operator>>(std::istream &is, Note &note);

    const char *getLastName() const { return lastName; }
    const char *getFirstName() const { return firstName; }
    const char *getPhone() const { return phoneNumber; }
    int getDay() const { return birthday[0]; }
    int getMonth() const { return birthday[1]; }
    int getYear() const { return birthday[2]; }

    void setLastName(const char *val);
    void setFirstName(const char *val);
    void setPhone(const char *val);
    void setBirthday(int d, int m, int y);

    bool isOlder(const Note &other) const;
};

#endif