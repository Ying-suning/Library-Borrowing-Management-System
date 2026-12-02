#pragma once
#include "Resource.h"

class Book : public Resource
{
private:
    string m_isbn;        // 图书号 ISBN
    string m_author;      // 作者
    string m_publisher;   // 出版社
    double m_price;       // 价格
    int m_pages;          // 页数

public:
    Book();
    Book(string name, string author, string isbn, string id,
        string publisher, double price, int stock, int pages = 300);

    // ISBN 合法性验证：10 位或 13 位（可含连字符），并校验校验位
    static bool isValidIsbn(const string& isbn);
    bool setIsbn(const string& isbn);

    string getIsbn() const { return m_isbn; }
    string getAuthor() const { return m_author; }
    string getPublisher() const { return m_publisher; }
    double getPrice() const { return m_price; }
    int getPages() const { return m_pages; }

    void setPrice(double price);
    void setPages(int pages);

    void showInfo() const override;
    string getType() const override { return "BOOK"; }
    string serialize() const override;
    void modify() override;
};