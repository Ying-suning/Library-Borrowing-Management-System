#include <iostream>
#include <string>
#include <windows.h>
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"
#include "Student.h"
#include "Teacher.h"
#include "BookMall.h"
#include "UniqueFeature.h"

using namespace std;

// ---------- 管理员功能 ----------
static void addResourceUI(BookMall& lib)
{
    cout << "\n---- 添加资源 ----" << endl;
    cout << "1. 图书  2. 杂志  3. 电子资源" << endl;
    int type = readInt("请选择资源类型：");
    if (type < 1 || type > 3)
    {
        cout << "资源类型无效，添加失败。" << endl;
        return;
    }

    string id = readLine("请输入资源编号（图书填条码号）：");
    if (id.empty())
    {
        cout << "资源编号不能为空，添加失败。" << endl;
        return;
    }
    if (lib.hasResourceId(id))
    {
        cout << "该编号已存在，添加失败。" << endl;
        return;
    }

    string name = readLine("请输入资源名称：");
    int stock = readInt("请输入库存数量：");
    if (stock < 0) stock = 0;

    if (type == 1)
    {
        string isbn;
        while (true)
        {
            isbn = readLine("请输入ISBN（10位或13位，可含连字符）：");
            if (Book::isValidIsbn(isbn)) break;
            cout << "ISBN 不合法，请重新输入。" << endl;
        }
        string author = readLine("请输入作者：");
        string publisher = readLine("请输入出版社：");
        double price = readDouble("请输入价格：");
        int pages = readInt("请输入页数：");
        lib.addResource(new Book(name, author, isbn, id, publisher, price, stock, pages));
    }
    else if (type == 2)
    {
        string period = readLine("请输入刊期：");
        lib.addResource(new Magazine(name, period, id, stock));
    }
    else
    {
        string link = readLine("请输入访问链接：");
        lib.addResource(new EResource(name, link, id, stock));
    }

    lib.save();
    cout << "添加成功！" << endl;
}

static void increaseStockUI(BookMall& lib)
{
    cout << "\n---- 增加资源数量 ----" << endl;
    string id = readLine("请输入资源编号：");
    int n = readInt("请输入要增加的数量：");

    string msg;
    if (lib.increaseStock(id, n, msg)) lib.save();
    cout << msg << endl;
}

static void modifyResourceUI(BookMall& lib)
{
    cout << "\n---- 修改资源信息 ----" << endl;
    string id = readLine("请输入资源编号：");
    Resource* res = lib.findResourceById(id);
    if (res == nullptr)
    {
        cout << "资源不存在。" << endl;
        return;
    }
    res->showInfo();
    res->modify();
    lib.save();
    cout << "修改完成。" << endl;
}

static void removeResourceUI(BookMall& lib)
{
    cout << "\n---- 删除资源 ----" << endl;
    string id = readLine("请输入要删除的资源编号：");
    Resource* res = lib.findResourceById(id);
    if (res == nullptr)
    {
        cout << "资源不存在。" << endl;
        return;
    }
    res->showInfo();

    int confirm = readInt("确认删除吗？（1 确认 / 0 取消）：");
    if (confirm != 1)
    {
        cout << "已取消删除。" << endl;
        return;
    }

    string msg;
    if (lib.removeResource(id, msg)) lib.save();
    cout << msg << endl;
}

static void queryResourceUI(BookMall& lib)
{
    cout << "\n---- 查询资源 ----" << endl;
    string id = readLine("请输入资源编号：");
    Resource* res = lib.findResourceById(id);
    if (res == nullptr)
    {
        cout << "未找到该资源。" << endl;
        return;
    }
    res->showInfo();
}

static void addReaderUI(BookMall& lib)
{
    cout << "\n---- 添加借阅人 ----" << endl;
    int type = readInt("1. 学生  2. 教师：");
    if (type != 1 && type != 2)
    {
        cout << "类型无效。" << endl;
        return;
    }

    string id = readLine("请输入学号/工号：");
    if (id.empty())
    {
        cout << "学号/工号不能为空。" << endl;
        return;
    }
    if (lib.hasReaderId(id))
    {
        cout << "该学号/工号已存在。" << endl;
        return;
    }

    string name = readLine("请输入姓名：");
    string dept = readLine("请输入院系：");
    string pwd = readLine("请设置登录密码：");

    Reader* r = (type == 1)
        ? static_cast<Reader*>(new Student(id, name, dept, pwd))
        : static_cast<Reader*>(new Teacher(id, name, dept, pwd));

    string msg;
    if (lib.addReader(r, msg)) lib.save();
    cout << msg << endl;
}

static void modifyReaderUI(BookMall& lib)
{
    cout << "\n---- 修改借阅人信息 ----" << endl;
    string id = readLine("请输入学号/工号：");
    Reader* r = lib.findReaderById(id);
    if (r == nullptr)
    {
        cout << "借阅人不存在。" << endl;
        return;
    }
    r->showInfo();

    string name = readLine("新姓名（直接回车保持不变）：");
    if (!name.empty()) r->setName(name);

    string dept = readLine("新院系（直接回车保持不变）：");
    if (!dept.empty()) r->setDept(dept);

    int maxBorrow = readInt("新最大借阅数量（输入 -1 保持不变）：");
    if (maxBorrow > 0) r->setMaxBorrow(maxBorrow);

    int days = readInt("新借阅期限天数（输入 -1 保持不变）：");
    if (days > 0) r->setBorrowDays(days);

    string pwd = readLine("新密码（直接回车保持不变）：");
    if (!pwd.empty()) r->setPassword(pwd);

    lib.save();
    cout << "修改完成。" << endl;
}

static void showReaderBorrowsUI(BookMall& lib)
{
    cout << "\n---- 查看借阅人的借阅情况 ----" << endl;
    string id = readLine("请输入学号/工号：");
    Reader* r = lib.findReaderById(id);
    if (r == nullptr)
    {
        cout << "借阅人不存在。" << endl;
        return;
    }
    r->showInfo();
    r->showBorrowed();
}

// ---------- 借阅人功能 ----------
static void readerMenu(BookMall& lib, Reader* reader)
{
    while (true)
    {
        Reader* r = lib.findReaderById(reader->getId());
        if (r == nullptr)
        {
            cout << "账号已失效，返回主菜单。" << endl;
            return;
        }

        cout << "\n===== 借阅人：" << r->getName() << "（" << r->getRole() << "）=====" << endl;
        cout << "1. 查看全部资源" << endl;
        cout << "2. 查看可借资源" << endl;
        cout << "3. 借阅资源" << endl;
        cout << "4. 归还资源" << endl;
        cout << "5. 查看我的借阅（含逾期与罚款）" << endl;
        cout << "0. 注销并返回主菜单" << endl;

        int choice = readInt("请选择：");
        switch (choice)
        {
        case 1:
            lib.showAllResources();
            break;
        case 2:
        {
            UniqueFeature feat;
            for (Resource* res : lib.getResources()) feat.addBook(res);
            feat.execute();
            break;
        }
        case 3:
        {
            string resId = readLine("请输入要借阅的资源编号：");
            string msg;
            if (lib.borrowResource(r->getId(), resId, msg)) lib.save();
            cout << msg << endl;
            break;
        }
        case 4:
        {
            string resId = readLine("请输入要归还的资源编号：");
            string msg;
            if (lib.returnResource(r->getId(), resId, msg)) lib.save();
            cout << msg << endl;
            break;
        }
        case 5:
            r->showInfo();
            r->showBorrowed();
            break;
        case 0:
            return;
        default:
            cout << "无效选择，请重新输入。" << endl;
            break;
        }
    }
}

static void readerLoginUI(BookMall& lib)
{
    cout << "\n---- 借阅人登录 ----" << endl;
    string id = readLine("请输入学号/工号：");
    string pwd = readLine("请输入密码：");

    Reader* r = lib.login(id, pwd);
    if (r == nullptr)
    {
        cout << "登录失败：账号不存在或密码错误。" << endl;
        return;
    }
    cout << "登录成功！" << endl;
    r->showInfo();
    readerMenu(lib, r);
}

static void registerUI(BookMall& lib)
{
    cout << "\n---- 注册借阅人 ----" << endl;
    int type = readInt("1. 学生  2. 教师：");
    if (type != 1 && type != 2)
    {
        cout << "类型无效。" << endl;
        return;
    }

    string id = readLine("请输入学号/工号：");
    if (id.empty())
    {
        cout << "学号/工号不能为空。" << endl;
        return;
    }
    if (lib.hasReaderId(id))
    {
        cout << "该学号/工号已注册。" << endl;
        return;
    }

    string name = readLine("请输入姓名：");
    string dept = readLine("请输入院系：");
    string pwd = readLine("请设置登录密码：");
    string pwd2 = readLine("请再次输入密码：");
    if (pwd.empty() || pwd != pwd2)
    {
        cout << "两次密码不一致，注册失败。" << endl;
        return;
    }

    Reader* r = (type == 1)
        ? static_cast<Reader*>(new Student(id, name, dept, pwd))
        : static_cast<Reader*>(new Teacher(id, name, dept, pwd));

    string msg;
    if (lib.addReader(r, msg))
    {
        lib.save();
        cout << msg << "请使用学号/工号和密码登录。" << endl;
    }
    else
    {
        cout << msg << endl;
    }
}

// ---------- 管理员菜单 ----------
static void adminMenu(BookMall& lib)
{
    while (true)
    {
        cout << "\n===== 管理员菜单 =====" << endl;
        cout << "1. 添加资源" << endl;
        cout << "2. 增加已有资源数量" << endl;
        cout << "3. 修改资源信息" << endl;
        cout << "4. 删除资源" << endl;
        cout << "5. 查看全部资源" << endl;
        cout << "6. 查询资源" << endl;
        cout << "7. 添加借阅人" << endl;
        cout << "8. 修改借阅人信息" << endl;
        cout << "9. 查看全部借阅人" << endl;
        cout << "10. 查看某借阅人的借阅情况" << endl;
        cout << "0. 退出管理员模式" << endl;

        int choice = readInt("请选择：");
        switch (choice)
        {
        case 1: addResourceUI(lib); break;
        case 2: increaseStockUI(lib); break;
        case 3: modifyResourceUI(lib); break;
        case 4: removeResourceUI(lib); break;
        case 5: lib.showAllResources(); break;
        case 6: queryResourceUI(lib); break;
        case 7: addReaderUI(lib); break;
        case 8: modifyReaderUI(lib); break;
        case 9: lib.showAllReaders(); break;
        case 10: showReaderBorrowsUI(lib); break;
        case 0: return;
        default: cout << "无效选择，请重新输入。" << endl; break;
        }
    }
}

static void adminLoginUI(BookMall& lib)
{
    cout << "\n---- 管理员登录 ----" << endl;
    string id = readLine("请输入管理员账号（默认 admin）：");
    string pwd = readLine("请输入管理员密码（默认 123456）：");

    if (id == "admin" && pwd == "123456")
    {
        cout << "登录成功！" << endl;
        adminMenu(lib);
    }
    else
    {
        cout << "账号或密码错误！" << endl;
    }
}

int main()
{
    // 源码与可执行文件均使用 UTF-8，这里把控制台代码页同步为 UTF-8，避免中文乱码
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    BookMall lib;
    lib.load();

    cout << "==============================================" << endl;
    cout << "            图书馆借阅管理系统" << endl;
    cout << "==============================================" << endl;
    cout << "提示：管理员账号 admin / 123456" << endl;
    cout << "演示借阅人：5120250001（学生）、T001（教师），密码均为 123456" << endl;

    bool running = true;
    while (running)
    {
        cout << "\n========== 主菜单 ==========" << endl;
        cout << "1. 管理员登录" << endl;
        cout << "2. 借阅人登录" << endl;
        cout << "3. 注册借阅人" << endl;
        cout << "0. 退出系统" << endl;

        int choice = readInt("请选择：");
        switch (choice)
        {
        case 1: adminLoginUI(lib); break;
        case 2: readerLoginUI(lib); break;
        case 3: registerUI(lib); break;
        case 0: running = false; break;
        default: cout << "无效选择，请重新输入。" << endl; break;
        }
    }

    lib.save();
    cout << "\n数据已保存，感谢使用，再见！" << endl;
    return 0;
}