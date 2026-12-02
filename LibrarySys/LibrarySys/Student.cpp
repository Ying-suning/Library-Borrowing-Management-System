#include "Student.h"

Student::Student(string id, string name, string dept, string password,
                 int maxBorrow, int borrowDays)
    : Reader(id, name, dept, password, maxBorrow, borrowDays)
{
}