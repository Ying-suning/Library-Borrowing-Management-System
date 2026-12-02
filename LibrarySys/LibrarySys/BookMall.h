#pragma once
#include <string>
#include <vector>
#include "Resource.h"
#include "Reader.h"
using namespace std;

// 图书馆类（组合类）：用 vector 统一组织资源与借阅人
class BookMall
{
private:
    vector<Resource*> m_resources;   // 基类指针容器，统一管理各类资源
    vector<Reader*> m_readers;       // 基类指针容器，统一管理学生/教师
    string m_resFile;
    string m_readerFile;

    int findResourceIndex(const string& id) const;
    int findReaderIndex(const string& id) const;
    void initDefaultData();

public:
    BookMall(const string& resFile = "library_data.txt",
             const string& readerFile = "reader_data.txt");
    ~BookMall();

    BookMall(const BookMall&) = delete;
    BookMall& operator=(const BookMall&) = delete;

    // 资源的增删改查
    bool addResource(Resource* res);
    bool removeResource(const string& id, string& msg);
    bool increaseStock(const string& id, int n, string& msg);
    Resource* findResourceById(const string& id);
    bool hasResourceId(const string& id) const;
    void showAllResources() const;
    const vector<Resource*>& getResources() const { return m_resources; }

    // 借阅人管理
    bool addReader(Reader* r, string& msg);
    Reader* findReaderById(const string& id);
    bool hasReaderId(const string& id) const;
    Reader* login(const string& id, const string& password);
    void showAllReaders() const;

    // 借还
    bool borrowResource(const string& readerId, const string& resId, string& msg);
    bool returnResource(const string& readerId, const string& resId, string& msg);

    // 文件存取
    void load();
    void save() const;
};