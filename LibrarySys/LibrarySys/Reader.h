#pragma once
#include <string>
#include <vector>
#include "Resource.h"
using namespace std;

// 一条借阅记录
struct BorrowRecord
{
    string resId;        // 资源编号
    string borrowDate;   // 借阅日期 YYYY-MM-DD
    string dueDate;      // 应还日期 YYYY-MM-DD
};

// 日期工具
string todayString();
string addDays(const string& date, int days);
int daysBetween(const string& from, const string& to);

// 借阅人基类（抽象类）：学生、教师派生
class Reader
{
protected:
    string m_id;          // 学号 / 工号
    string m_name;        // 姓名
    string m_dept;        // 院系
    string m_password;    // 登录密码
    int m_maxBorrow;      // 最大借阅数量
    int m_borrowDays;     // 借阅期限（天）
    vector<BorrowRecord> m_records;

public:
    Reader(string id, string name, string dept, string password,
           int maxBorrow, int borrowDays);
    virtual ~Reader() {}

    virtual string getRole() const = 0;     // 身份（显示用）
    virtual string getType() const = 0;     // 类型标识（存盘用）
    virtual double fineRate() const = 0;    // 逾期罚款：元/天

    bool checkPassword(const string& password) const { return m_password == password; }

    // 借阅 / 归还：依赖关系，参数传资源指针，对象的借还状态随之改变
    bool borrowResource(Resource* res, const string& today, string& msg);
    bool returnResource(Resource* res, const string& today, string& msg);

    bool hasBorrowedResource(const string& resId) const;
    void showInfo() const;
    void showBorrowed() const;
    void restoreRecord(const string& resId, const string& borrowDate, const string& dueDate);

    string serialize() const;
    static Reader* createFromLine(const string& line);

    string getId() const { return m_id; }
    string getName() const { return m_name; }
    string getDept() const { return m_dept; }
    int getMaxBorrow() const { return m_maxBorrow; }
    int getBorrowDays() const { return m_borrowDays; }
    int getBorrowCount() const { return static_cast<int>(m_records.size()); }

    void setName(const string& name) { m_name = name; }
    void setDept(const string& dept) { m_dept = dept; }
    void setPassword(const string& pwd) { m_password = pwd; }
    void setMaxBorrow(int n) { m_maxBorrow = n > 0 ? n : 1; }
    void setBorrowDays(int n) { m_borrowDays = n > 0 ? n : 1; }
};