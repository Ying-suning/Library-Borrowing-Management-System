#include "BookMall.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"
#include "Student.h"
#include "Teacher.h"
#include <fstream>
#include <sstream>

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

    // 去掉行首的 UTF-8 BOM，避免外部编辑文件后首行解析失败
    void stripBom(string& line)
    {
        if (line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF)
        {
            line.erase(0, 3);
        }
    }

    // 按 "TYPE|字段..." 还原出具体资源对象
    Resource* parseResource(const string& line)
    {
        vector<string> f = split(line, '|');
        if (f.size() < 4) return nullptr;

        try
        {
            if (f[0] == "BOOK" && f.size() >= 9)
            {
                return new Book(f[2], f[5], f[4], f[1], f[6],
                                stod(f[7]), stoi(f[3]), stoi(f[8]));
            }
            if (f[0] == "MAGAZINE" && f.size() >= 5)
            {
                return new Magazine(f[2], f[4], f[1], stoi(f[3]));
            }
            if (f[0] == "ERESOURCE" && f.size() >= 5)
            {
                return new EResource(f[2], f[4], f[1], stoi(f[3]));
            }
        }
        catch (...)
        {
            return nullptr;
        }
        return nullptr;
    }
}

BookMall::BookMall(const string& resFile, const string& readerFile)
    : m_resFile(resFile), m_readerFile(readerFile)
{
}

BookMall::~BookMall()
{
    for (Resource* res : m_resources) delete res;
    for (Reader* r : m_readers) delete r;
    m_resources.clear();
    m_readers.clear();
}

int BookMall::findResourceIndex(const string& id) const
{
    for (size_t i = 0; i < m_resources.size(); ++i)
    {
        if (m_resources[i]->getId() == id) return static_cast<int>(i);
    }
    return -1;
}

int BookMall::findReaderIndex(const string& id) const
{
    for (size_t i = 0; i < m_readers.size(); ++i)
    {
        if (m_readers[i]->getId() == id) return static_cast<int>(i);
    }
    return -1;
}

bool BookMall::addResource(Resource* res)
{
    if (res == nullptr) return false;
    if (hasResourceId(res->getId()))
    {
        delete res;
        return false;
    }
    m_resources.push_back(res);
    return true;
}

bool BookMall::removeResource(const string& id, string& msg)
{
    int index = findResourceIndex(id);
    if (index < 0)
    {
        msg = "资源不存在，删除失败。";
        return false;
    }

    for (Reader* r : m_readers)
    {
        if (r->hasBorrowedResource(id))
        {
            msg = "该资源正被 " + r->getName() + " 借阅，不能删除。";
            return false;
        }
    }

    delete m_resources[index];
    m_resources.erase(m_resources.begin() + index);
    msg = "删除成功。";
    return true;
}

bool BookMall::increaseStock(const string& id, int n, string& msg)
{
    if (n <= 0)
    {
        msg = "增加数量必须大于 0。";
        return false;
    }
    Resource* res = findResourceById(id);
    if (res == nullptr)
    {
        msg = "资源不存在，增加数量失败。";
        return false;
    }
    res->addStock(n);
    msg = "增加成功，当前库存为 " + to_string(res->getStock()) + "。";
    return true;
}

Resource* BookMall::findResourceById(const string& id)
{
    int index = findResourceIndex(id);
    return index < 0 ? nullptr : m_resources[index];
}

bool BookMall::hasResourceId(const string& id) const
{
    return findResourceIndex(id) >= 0;
}

void BookMall::showAllResources() const
{
    cout << "\n======== 图书馆全部资源（共 " << m_resources.size() << " 种）========" << endl;
    for (size_t i = 0; i < m_resources.size(); ++i)
    {
        cout << "[" << i + 1 << "] ";
        m_resources[i]->showInfo();   // 基类指针调用虚函数，体现多态
    }
}

bool BookMall::addReader(Reader* r, string& msg)
{
    if (r == nullptr)
    {
        msg = "借阅人信息无效。";
        return false;
    }
    if (hasReaderId(r->getId()))
    {
        delete r;
        msg = "该学号/工号已存在，添加失败。";
        return false;
    }
    m_readers.push_back(r);
    msg = "添加借阅人成功。";
    return true;
}

Reader* BookMall::findReaderById(const string& id)
{
    int index = findReaderIndex(id);
    return index < 0 ? nullptr : m_readers[index];
}

bool BookMall::hasReaderId(const string& id) const
{
    return findReaderIndex(id) >= 0;
}

Reader* BookMall::login(const string& id, const string& password)
{
    Reader* r = findReaderById(id);
    if (r != nullptr && r->checkPassword(password)) return r;
    return nullptr;
}

void BookMall::showAllReaders() const
{
    cout << "\n======== 全部借阅人（共 " << m_readers.size() << " 人）========" << endl;
    for (size_t i = 0; i < m_readers.size(); ++i)
    {
        cout << "[" << i + 1 << "] ";
        m_readers[i]->showInfo();
        cout << endl;
    }
}

bool BookMall::borrowResource(const string& readerId, const string& resId, string& msg)
{
    Reader* r = findReaderById(readerId);
    if (r == nullptr)
    {
        msg = "借阅人不存在。";
        return false;
    }
    Resource* res = findResourceById(resId);
    if (res == nullptr)
    {
        msg = "资源不存在。";
        return false;
    }
    return r->borrowResource(res, todayString(), msg);
}

bool BookMall::returnResource(const string& readerId, const string& resId, string& msg)
{
    Reader* r = findReaderById(readerId);
    if (r == nullptr)
    {
        msg = "借阅人不存在。";
        return false;
    }
    Resource* res = findResourceById(resId);
    if (res == nullptr)
    {
        msg = "资源不存在。";
        return false;
    }
    return r->returnResource(res, todayString(), msg);
}

void BookMall::initDefaultData()
{
    m_resources.push_back(new Book("C++程序设计", "晓晓", "978-7-111-24212-3",
                                   "1495584", "人民邮电出版社", 59.0, 2, 420));
    m_resources.push_back(new Magazine("计算机学报", "2026年第3期", "M001", 2));
    m_resources.push_back(new EResource("C++教学视频", "https://example.com/cpp", "E001", 1));

    m_readers.push_back(new Student("5120250001", "小红", "计算机科学与技术学院", "123456"));
    m_readers.push_back(new Teacher("T001", "王老师", "计算机科学与技术学院", "123456"));
}

void BookMall::load()
{
    ifstream fin(m_resFile);
    string line;
    while (getline(fin, line))
    {
        if (line.empty()) continue;
        stripBom(line);
        Resource* res = parseResource(line);
        if (res != nullptr) m_resources.push_back(res);
    }
    fin.close();

    ifstream rin(m_readerFile);
    while (getline(rin, line))
    {
        if (line.empty()) continue;
        stripBom(line);
        Reader* r = Reader::createFromLine(line);
        if (r != nullptr) m_readers.push_back(r);
    }
    rin.close();

    // 首次运行（两个数据文件都不存在或为空）时给出示例数据，方便直接演示
    if (m_resources.empty() && m_readers.empty())
    {
        for (Resource* res : m_resources) delete res;
        for (Reader* r : m_readers) delete r;
        m_resources.clear();
        m_readers.clear();
        initDefaultData();
    }
}

void BookMall::save() const
{
    ofstream fout(m_resFile);
    if (!fout)
    {
        cout << "警告：无法写入资源文件 " << m_resFile << endl;
        return;
    }
    for (const Resource* res : m_resources) fout << res->serialize() << '\n';
    fout.close();

    ofstream rout(m_readerFile);
    if (!rout)
    {
        cout << "警告：无法写入借阅人文件 " << m_readerFile << endl;
        return;
    }
    for (const Reader* r : m_readers) rout << r->serialize() << '\n';
    rout.close();
}