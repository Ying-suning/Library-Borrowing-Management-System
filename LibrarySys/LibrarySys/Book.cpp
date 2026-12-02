#include "Book.h"
#include <cctype>
#include <sstream>
#include <iomanip>

Book::Book()
    : Resource("1495584", "C++程序设计", 2)
{
    m_author = "晓晓";
    m_isbn = "978-7-111-24212-3";
    m_publisher = "人民邮电出版社";
    m_price = 59.0;
    m_pages = 420;
}

Book::Book(string name, string author, string isbn, string id,
           string publisher, double price, int stock, int pages)
    : Resource(id, name, stock), m_author(author),
      m_publisher(publisher), m_price(price), m_pages(pages)
{
    setIsbn(isbn);
    setPrice(price);
    setPages(pages);
}

bool Book::isValidIsbn(const string& isbn)
{
    string digits;
    for (char c : isbn)
    {
        if (c == '-' || c == ' ') continue;
        if (isdigit(static_cast<unsigned char>(c))) digits += c;
        else if ((c == 'X' || c == 'x') && digits.size() == 9) digits += 'X';
        else return false;
    }

    if (digits.size() == 10)
    {
        int sum = 0;
        for (int i = 0; i < 10; ++i)
        {
            int v;
            if (digits[i] == 'X' || digits[i] == 'x')
            {
                if (i != 9) return false;
                v = 10;
            }
            else v = digits[i] - '0';
            sum += (10 - i) * v;
        }
        return sum % 11 == 0;
    }

    if (digits.size() == 13)
    {
        int sum = 0;
        for (int i = 0; i < 13; ++i)
        {
            int v = digits[i] - '0';
            sum += v * (i % 2 == 0 ? 1 : 3);
        }
        return sum % 10 == 0;
    }

    return false;
}

bool Book::setIsbn(const string& isbn)
{
    m_isbn = isbn;
    if (!isValidIsbn(isbn))
    {
        cout << "警告：ISBN \"" << isbn
             << "\" 不合法（应为10位或13位数字，可含连字符，且校验位正确）。" << endl;
        return false;
    }
    return true;
}

void Book::setPrice(double price)
{
    if (price < 0)
    {
        cout << "价格不能为负，已按 0 处理。" << endl;
        price = 0;
    }
    m_price = price;
}

void Book::setPages(int pages)
{
    if (pages <= 0)
    {
        cout << "页数必须大于 0，已按 1 处理。" << endl;
        pages = 1;
    }
    m_pages = pages;
}

void Book::showInfo() const
{
    ostringstream price;
    price << fixed << setprecision(2) << m_price;

    cout << "----图书信息----" << endl;
    cout << "条码号：" << m_id << "  书名：" << m_name << endl;
    cout << "作者：" << m_author << "  ISBN：" << m_isbn << endl;
    cout << "出版社：" << m_publisher << endl;
    cout << "价格：" << price.str() << " 元  页数：" << m_pages << " 页" << endl;
    cout << "库存：" << m_stock << " 本  状态：" << (getBorrowState() ? "可借" : "已借完") << endl;
}

string Book::serialize() const
{
    ostringstream oss;
    oss << getType() << '|' << m_id << '|' << m_name << '|' << m_stock << '|'
        << m_isbn << '|' << m_author << '|' << m_publisher << '|'
        << m_price << '|' << m_pages;
    return oss.str();
}

void Book::modify()
{
    Resource::modify();

    string isbn = readLine("新ISBN（输入 -1 保持不变）：");
    while (isbn != "-1" && !setIsbn(isbn))
    {
        isbn = readLine("请重新输入ISBN（输入 -1 保持不变）：");
    }

    string author = readLine("新作者（直接回车保持不变）：");
    if (!author.empty()) m_author = author;

    string publisher = readLine("新出版社（直接回车保持不变）：");
    if (!publisher.empty()) m_publisher = publisher;

    double price = readDouble("新价格（输入 -1 保持不变）：");
    if (price >= 0) setPrice(price);

    int pages = readInt("新页数（输入 -1 保持不变）：");
    if (pages > 0) setPages(pages);
}