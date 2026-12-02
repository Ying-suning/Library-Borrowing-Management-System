#pragma once
#include "Reader.h"

// 学生借阅人：最大借阅 5 本，期限 30 天，逾期每天 0.5 元
class Student : public Reader
{
public:
    Student(string id, string name, string dept, string password,
            int maxBorrow = 5, int borrowDays = 30);

    string getRole() const override { return "学生"; }
    string getType() const override { return "STUDENT"; }
    double fineRate() const override { return 0.5; }
};