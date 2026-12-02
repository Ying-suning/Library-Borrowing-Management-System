#pragma once
#include "Resource.h"

class EResource : public Resource
{
private:
    string m_link;   // 访问链接

public:
    EResource(string name, string link, string id, int stock = 1);

    string getLink() const { return m_link; }

    void showInfo() const override;
    string getType() const override { return "ERESOURCE"; }
    string serialize() const override;
    void modify() override;
};