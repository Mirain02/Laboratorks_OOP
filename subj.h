#ifndef SUBJ_H
#define SUBJ_H

#include <string>
#include <vector>
#include "list.h"

enum ItemType
{
    itNone,
    itPlant,
    itFish,
    itBird,
    itAnimal
};

extern const std::vector<std::string> TypeName;

class Base : public Item
{
protected:
    std::string name;
    std::string area;
    float temp;
    float hum;
    float life;
    float rep_age;

public:
    Base();

    virtual ItemType GetType() const = 0;
    virtual const std::string& GetName() const;
    virtual float GetLifeYears() const;

    virtual void Input();
    virtual void Print() const;

    int operator>(const Base& other) const;
    int operator>=(float val) const;
    int operator<=(float val) const;

    static Base* Create(ItemType t);
};

class SubjList : public List
{
private:
    void PrintAddresses() const;
    ItemType SelectType() const;
    Base* CreateObj() const;

public:
    Base& operator[](int ind);
    const Base& operator[](int ind) const;

    void Print() const;
    void PrintType(ItemType t) const;
    void Sort();
    void Find(float minVal, float maxVal) const;
    void run();
};

#endif