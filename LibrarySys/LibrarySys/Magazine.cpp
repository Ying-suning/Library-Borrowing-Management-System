#include "Magazine.h"
#include <sstream>

Magazine::Magazine(string name, string period, string id, int stock)
    : Resource(id, name, stock), m_period(period)
{
}

void Magazine::showInfo() const
{
    cout << "----杂志信息----" << endl;
    cout << "资源编号：" << m_id << "  杂志名称：" << m_name << endl;
    cout << "刊期：" << m_period << endl;
    cout << "库存：" << m_stock << " 本  状态：" << (getBorrowState() ? "可借" : "已借完") << endl;
}

string Magazine::serialize() const
{
    ostringstream oss;
    oss << getType() << '|' << m_id << '|' << m_name << '|' << m_stock << '|' << m_period;
    return oss.str();
}

void Magazine::modify()
{
    Resource::modify();
    string period = readLine("新刊期（直接回车保持不变）：");
    if (!period.empty()) m_period = period;
}