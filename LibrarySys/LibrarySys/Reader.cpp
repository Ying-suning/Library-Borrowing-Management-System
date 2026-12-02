#include "Reader.h"
#include "Student.h"
#include "Teacher.h"
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <iomanip>

namespace
{
    vector<string> split(const string& s, char delim)
    {
        vector<string> parts;
        string item;
        istringstream iss(s);
        while (getline(iss, item, delim)) parts.push_back(item);
        return parts;
    }

    time_t toTimeT(const string& date)
    {
        int y = 0, m = 0, d = 0;
        if (sscanf_s(date.c_str(), "%d-%d-%d", &y, &m, &d) != 3) return 0;
        tm t = {};
        t.tm_year = y - 1900;
        t.tm_mon = m - 1;
        t.tm_mday = d;
        t.tm_hour = 12;   // 取中午，避免夏令时/时区造成跨天误差
        return mktime(&t);
    }
}

string todayString()
{
    time_t t = time(nullptr);
    tm now;
    localtime_s(&now, &t);
    char buf[16] = {};
    strftime(buf, sizeof(buf), "%Y-%m-%d", &now);
    return buf;
}

string addDays(const string& date, int days)
{
    time_t t = toTimeT(date) + static_cast<time_t>(days) * 24 * 3600;
    tm nt;
    localtime_s(&nt, &t);
    char buf[16] = {};
    strftime(buf, sizeof(buf), "%Y-%m-%d", &nt);
    return buf;
}

int daysBetween(const string& from, const string& to)
{
    double diff = difftime(toTimeT(to), toTimeT(from));
    return static_cast<int>(diff / (24 * 3600));
}

Reader::Reader(string id, string name, string dept, string password,
               int maxBorrow, int borrowDays)
    : m_id(id), m_name(name), m_dept(dept), m_password(password),
      m_maxBorrow(maxBorrow > 0 ? maxBorrow : 1),
      m_borrowDays(borrowDays > 0 ? borrowDays : 1)
{
}

bool Reader::hasBorrowedResource(const string& resId) const
{
    for (const BorrowRecord& rec : m_records)
    {
        if (rec.resId == resId) return true;
    }
    return false;
}

bool Reader::borrowResource(Resource* res, const string& today, string& msg)
{
    if (res == nullptr)
    {
        msg = "资源不存在，借阅失败。";
        return false;
    }
    if (hasBorrowedResource(res->getId()))
    {
        msg = "你已借阅该资源，不能重复借阅。";
        return false;
    }
    if (getBorrowCount() >= m_maxBorrow)
    {
        msg = "已达到最大借阅数量（" + to_string(m_maxBorrow) + "），借阅失败。";
        return false;
    }
    if (!res->borrowResource())
    {
        msg = "该资源库存不足，借阅失败。";
        return false;
    }

    BorrowRecord rec;
    rec.resId = res->getId();
    rec.borrowDate = today;
    rec.dueDate = addDays(today, m_borrowDays);
    m_records.push_back(rec);

    msg = "借阅成功！借阅日期 " + rec.borrowDate + "，应还日期 " + rec.dueDate + "。";
    return true;
}

bool Reader::returnResource(Resource* res, const string& today, string& msg)
{
    if (res == nullptr)
    {
        msg = "资源不存在，归还失败。";
        return false;
    }

    for (size_t i = 0; i < m_records.size(); ++i)
    {
        if (m_records[i].resId != res->getId()) continue;

        BorrowRecord rec = m_records[i];
        m_records.erase(m_records.begin() + i);
        res->returnResource();

        int late = daysBetween(rec.dueDate, today);
        if (late > 0)
        {
            ostringstream oss;
            oss << "归还成功，但已逾期 " << late << " 天，应缴罚款 "
                << fixed << setprecision(2) << late * fineRate() << " 元。";
            msg = oss.str();
        }
        else
        {
            msg = "归还成功，未逾期。";
        }
        return true;
    }

    msg = "你没有借阅该资源，归还失败。";
    return false;
}

void Reader::showInfo() const
{
    cout << getRole() << "：" << m_name << "（" << m_id << "）" << endl;
    cout << "院系：" << m_dept << endl;
    cout << "最大借阅数量：" << m_maxBorrow << " 本，借阅期限：" << m_borrowDays << " 天" << endl;
    cout << "当前已借：" << getBorrowCount() << " 本" << endl;
}

void Reader::showBorrowed() const
{
    cout << "\n---- " << m_name << " 的借阅记录 ----" << endl;
    if (m_records.empty())
    {
        cout << "暂无借阅记录。" << endl;
        return;
    }

    string today = todayString();
    for (size_t i = 0; i < m_records.size(); ++i)
    {
        const BorrowRecord& rec = m_records[i];
        int late = daysBetween(rec.dueDate, today);
        cout << i + 1 << ". 资源编号：" << rec.resId
             << "  借阅日期：" << rec.borrowDate
             << "  应还日期：" << rec.dueDate;
        if (late > 0)
        {
            ostringstream oss;
            oss << fixed << setprecision(2) << late * fineRate();
            cout << "  已逾期 " << late << " 天，罚款 " << oss.str() << " 元";
        }
        else
        {
            cout << "  状态正常";
        }
        cout << endl;
    }
}

void Reader::restoreRecord(const string& resId, const string& borrowDate, const string& dueDate)
{
    BorrowRecord rec;
    rec.resId = resId;
    rec.borrowDate = borrowDate;
    rec.dueDate = dueDate;
    m_records.push_back(rec);
}

string Reader::serialize() const
{
    ostringstream oss;
    oss << getType() << '|' << m_id << '|' << m_name << '|' << m_dept << '|'
        << m_password << '|' << m_maxBorrow << '|' << m_borrowDays << '|';
    for (size_t i = 0; i < m_records.size(); ++i)
    {
        if (i) oss << ';';
        oss << m_records[i].resId << ',' << m_records[i].borrowDate
            << ',' << m_records[i].dueDate;
    }
    return oss.str();
}

Reader* Reader::createFromLine(const string& line)
{
    vector<string> f = split(line, '|');
    if (f.size() < 7) return nullptr;

    Reader* r = nullptr;
    try
    {
        if (f[0] == "STUDENT")
            r = new Student(f[1], f[2], f[3], f[4], stoi(f[5]), stoi(f[6]));
        else if (f[0] == "TEACHER")
            r = new Teacher(f[1], f[2], f[3], f[4], stoi(f[5]), stoi(f[6]));
    }
    catch (...)
    {
        delete r;
        return nullptr;
    }
    if (r == nullptr) return nullptr;

    if (f.size() >= 8 && !f[7].empty())
    {
        vector<string> recs = split(f[7], ';');
        for (const string& one : recs)
        {
            vector<string> parts = split(one, ',');
            if (parts.size() == 3) r->restoreRecord(parts[0], parts[1], parts[2]);
        }
    }
    return r;
}