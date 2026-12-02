#pragma once
#include "Reader.h"

// 教师借阅人：最大借阅 10 本，期限 60 天，逾期每天 0.2 元
class Teacher : public Reader
{
public:
    Teacher(string id, string name, string dept, string password,
            int maxBorrow = 10, int borrowDays = 60);

    string getRole() const override { return "教师"; }
    string getType() const override { return "TEACHER"; }
    double fineRate() const override { return 0.2; }
};