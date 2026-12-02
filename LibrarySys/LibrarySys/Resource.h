#pragma once
#include <string>
#include <iostream>
using namespace std;

// 控制台输入工具（供各交互函数复用）
string readLine(const string& prompt);
int readInt(const string& prompt);
double readDouble(const string& prompt);

// 资源基类（抽象类）：统一接口，具体资源由派生类实现
class Resource
{
protected:
    string m_id;      // 条码号 / 资源编号
    string m_name;    // 资源名称
    int m_stock;      // 库存数量

public:
    Resource(string id, string name, int stock = 1);

    virtual ~Resource() {}

    // 纯虚函数：统一接口，派生类必须实现
    virtual void showInfo() const = 0;
    virtual string getType() const = 0;          // 存盘用的类型标识
    virtual string serialize() const = 0;        // 序列化为一行文本

    // 借还操作：库存充足即可借，归还后库存加一
    virtual bool borrowResource();
    virtual void returnResource();
    virtual void addStock(int n);

    // 交互式修改：基类负责名称与库存，派生类扩展自己的字段
    virtual void modify();

    virtual bool getBorrowState() const { return m_stock > 0; }

    string getId() const { return m_id; }
    string getName() const { return m_name; }
    int getStock() const { return m_stock; }

    void setName(const string& name) { m_name = name; }
    void setStock(int stock);
};