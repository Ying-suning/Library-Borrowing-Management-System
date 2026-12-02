#pragma once
#include "Resource.h"

class Magazine : public Resource
{
private:
    string m_period;   // 刊期

public:
    Magazine(string name, string period, string id, int stock = 1);

    string getPeriod() const { return m_period; }

    void showInfo() const override;
    string getType() const override { return "MAGAZINE"; }
    string serialize() const override;
    void modify() override;
};