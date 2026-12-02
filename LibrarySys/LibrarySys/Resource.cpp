#include "Resource.h"
#include <sstream>

string readLine(const string& prompt)
{
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

int readInt(const string& prompt)
{
    while (true)
    {
        string s = readLine(prompt);
        stringstream ss(s);
        int v;
        if (ss >> v) return v;
        cout << "输入无效，请输入整数。" << endl;
    }
}

double readDouble(const string& prompt)
{
    while (true)
    {
        string s = readLine(prompt);
        stringstream ss(s);
        double v;
        if (ss >> v) return v;
        cout << "输入无效，请输入数字。" << endl;
    }
}

Resource::Resource(string id, string name, int stock)
    : m_id(id), m_name(name), m_stock(stock > 0 ? stock : 0)
{
}

void Resource::setStock(int stock)
{
    m_stock = stock > 0 ? stock : 0;
}

bool Resource::borrowResource()
{
    if (m_stock <= 0) return false;
    --m_stock;
    return true;
}

void Resource::returnResource()
{
    ++m_stock;
}

void Resource::addStock(int n)
{
    if (n > 0) m_stock += n;
}

void Resource::modify()
{
    cout << "当前名称：" << m_name << "，当前库存：" << m_stock << endl;
    string name = readLine("新名称（直接回车保持不变）：");
    if (!name.empty()) m_name = name;

    int stock = readInt("新库存数量（输入 -1 保持不变）：");
    if (stock >= 0) setStock(stock);
}