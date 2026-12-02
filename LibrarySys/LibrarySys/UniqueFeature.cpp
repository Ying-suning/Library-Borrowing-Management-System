#include "UniqueFeature.h"
#include <iostream>

UniqueFeature::~UniqueFeature() {}

void UniqueFeature::addBook(Resource* b)
{
    bookList.push_back(b);
}

void UniqueFeature::execute()
{
    cout << "\n==== 特色功能：当前可借阅资源 ====" << endl;
    int count = 0;
    for (Resource* r : bookList)
    {
        if (r->getBorrowState())
        {
            r->showInfo();
            ++count;
        }
    }
    if (count == 0) cout << "当前没有可借阅的资源。" << endl;
}