#include "EResource.h"
#include <sstream>

EResource::EResource(string name, string link, string id, int stock)
    : Resource(id, name, stock), m_link(link)
{
}

void EResource::showInfo() const
{
    cout << "----电子资源信息----" << endl;
    cout << "资源编号：" << m_id << "  资源名称：" << m_name << endl;
    cout << "访问链接：" << m_link << endl;
    cout << "库存：" << m_stock << " 份  状态：" << (getBorrowState() ? "可借" : "已借完") << endl;
}

string EResource::serialize() const
{
    ostringstream oss;
    oss << getType() << '|' << m_id << '|' << m_name << '|' << m_stock << '|' << m_link;
    return oss.str();
}

void EResource::modify()
{
    Resource::modify();
    string link = readLine("新访问链接（直接回车保持不变）：");
    if (!link.empty()) m_link = link;
}