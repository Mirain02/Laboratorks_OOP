#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include "subj.h"

using namespace std;

const vector<string> TypeName =
{
    "(неизвестно)",
    "Растение",
    "Рыба",
    "Птица",
    "Животное"
};

namespace
{
    int inputInt(const string& prompt)
    {
        int value;
        while (true)
        {
            cout << prompt;
            if (cin >> value)
            {
                return value;
            }
            if (cin.eof()) return 0;
            cout << "Ошибка ввода! Введите целое число.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    float inputFloat(const string& prompt)
    {
        float value;
        while (true)
        {
            cout << prompt;
            if (cin >> value)
            {
                return value;
            }
            if (cin.eof()) return 0.0f;
            cout << "Ошибка ввода! Введите число.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    bool input01(const string& prompt)
    {
        while (true)
        {
            int val = inputInt(prompt);
            if (val == 0 || val == 1) return val == 1;
            cout << "Ошибка ввода! Введите 1 или 0.\n";
        }
    }

    string inputString(const string& prompt)
    {
        string value;
        cout << prompt;
        getline(cin >> ws, value);
        return value;
    }

    class Plant : public Base
    {
    private:
        string kind;
        string reprod;
        bool fruits;

    public:
        Plant();
        ItemType GetType() const override;
        void Input() override;
        void Print() const override;
    };

    class Fish : public Base
    {
    private:
        bool in_days;
        bool salt;

    public:
        Fish();
        ItemType GetType() const override;
        void Input() override;
        void Print() const override;

        float GetLifeYears() const override
        {
            if (in_days)
            {
                return life / 365.0f;
            }
            return Base::GetLifeYears();
        }
    };

    class Bird : public Base
    {
    private:
        int eggs;
        bool fly;
        bool swim_top;
        bool swim_sub;

    public:
        Bird();
        ItemType GetType() const override;
        void Input() override;
        void Print() const override;
    };

    class Animal : public Base
    {
    private:
        string food;

    public:
        Animal();
        ItemType GetType() const override;
        void Input() override;
        void Print() const override;
    };

    Plant::Plant() : fruits(false)
    {
    }

    ItemType Plant::GetType() const
    {
        return itPlant;
    }

    void Plant::Input()
    {
        Base::Input();
        life = inputFloat("Время жизни (в годах): ");
        kind = inputString("Тип растения (трава, кустарник и т.п.): ");
        reprod = inputString("Способ размножения: ");
        fruits = input01("Наличие плодов (1 - да, 0 - нет): ");
    }

    void Plant::Print() const
    {
        Base::Print();
        cout << "\tВремя жизни: " << life << " лет\n";
        cout << "\tТип растения: " << kind << "\n";
        cout << "\tСпособ размножения: " << reprod << "\n";
        cout << "\tПлоды: " << (fruits ? "да" : "нет") << "\n\n";
    }

    Fish::Fish() : in_days(false), salt(false)
    {
    }

    ItemType Fish::GetType() const
    {
        return itFish;
    }

    void Fish::Input()
    {
        Base::Input();
        in_days = input01("Единица времени жизни (1 - дни, 0 - годы): ");
        if (in_days) life = inputFloat("Время жизни (в днях): ");
        else life = inputFloat("Время жизни (в годах): ");
        salt = input01("Тип воды (1 - соленая, 0 - пресная): ");
    }

    void Fish::Print() const
    {
        Base::Print();
        cout << "\tВремя жизни: " << life << " " << (in_days ? "дн." : "лет") << "\n";
        cout << "\tВода: " << (salt ? "соленая" : "пресная") << "\n\n";
    }

    Bird::Bird() : eggs(0), fly(false), swim_top(false), swim_sub(false)
    {
    }

    ItemType Bird::GetType() const
    {
        return itBird;
    }

    void Bird::Input()
    {
        Base::Input();
        life = inputFloat("Время жизни (в годах): ");
        eggs = inputInt("Среднее количество яиц в кладке: ");
        fly = input01("Умение летать (1 - да, 0 - нет): ");
        swim_top = input01("Плавание на воде (1 - да, 0 - нет): ");
        swim_sub = input01("Плавание под водой (1 - да, 0 - нет): ");
    }

    void Bird::Print() const
    {
        Base::Print();
        cout << "\tВремя жизни: " << life << " лет\n";
        cout << "\tЯиц в кладке: " << eggs << "\n";
        cout << "\tЛетает: " << (fly ? "да" : "нет")
             << " | На воде: " << (swim_top ? "да" : "нет")
             << " | Под водой: " << (swim_sub ? "да" : "нет") << "\n\n";
    }

    Animal::Animal()
    {
    }

    ItemType Animal::GetType() const
    {
        return itAnimal;
    }

    void Animal::Input()
    {
        Base::Input();
        life = inputFloat("Время жизни (в годах): ");
        food = inputString("Тип корма: ");
    }

    void Animal::Print() const
    {
        Base::Print();
        cout << "\tВремя жизни: " << life << " лет\n";
        cout << "\tТип корма: " << food << "\n\n";
    }
}

Base::Base() : temp(0.0f), hum(0.0f), life(0.0f), rep_age(0.0f)
{
}

const string& Base::GetName() const
{
    return name;
}

float Base::GetLifeYears() const
{
    return life;
}

void Base::Input()
{
    name = inputString("Наименование: ");
    area = inputString("Ареал обитания: ");
    temp = inputFloat("Температура содержания: ");
    hum = inputFloat("Влажность: ");
    rep_age = inputFloat("Репродуктивный возраст: ");
}

void Base::Print() const
{
    cout << TypeName[GetType()] << ":\n";
    cout << "\tНаименование: " << name << "\n";
    cout << "\tАреал обитания: " << area << "\n";
    cout << "\tТемпература: " << temp << " | Влажность: " << hum << "\n";
    cout << "\tРепродуктивный возраст: " << rep_age << "\n";
}

int Base::operator>(const Base& other) const
{
    return GetName() > other.GetName();
}

int Base::operator>=(float val) const
{
    return GetLifeYears() >= val;
}

int Base::operator<=(float val) const
{
    return GetLifeYears() <= val;
}

Base* Base::Create(ItemType t)
{
    switch (t)
    {
        case itPlant:
            return new Plant();
        case itFish:
            return new Fish();
        case itBird:
            return new Bird();
        case itAnimal:
            return new Animal();
        default:
            return nullptr;
    }
}

Base& SubjList::operator[](int ind)
{
    Item* item = GetItem(ind);
    if (item == nullptr)
    {
        throw out_of_range("Индекс выходит за пределы списка");
    }
    return *static_cast<Base*>(item);
}

const Base& SubjList::operator[](int ind) const
{
    Item* item = GetItem(ind);
    if (item == nullptr)
    {
        throw out_of_range("Индекс выходит за пределы списка");
    }
    return *static_cast<const Base*>(item);
}

void SubjList::PrintAddresses() const
{
    cout << "\n-----------------------------------------------\n";
    cout << "СОСТОЯНИЕ СПИСКА\n";
    cout << "Количество элементов: " << Count() << "\n";
    cout << "-----------------------------------------------\n";

    if (Head() == nullptr)
    {
        cout << "Список пуст.\n";
        cout << "-----------------------------------------------\n\n";
        return;
    }

    Item* cur = Head();
    int ind = 0;
    while (cur != nullptr)
    {
        cout << "[" << ind << "] Address: " << cur
             << " | Prev: " << cur->Prev()
             << " | Next: " << cur->Next() << "\n";
        cur = cur->Next();
        ind++;
    }

    cout << "-----------------------------------------------\n";
    cout << "HEAD: " << Head() << "\n";
    cout << "TAIL: " << Tail() << "\n";
    cout << "-----------------------------------------------\n\n";
}

ItemType SubjList::SelectType() const
{
    while (true)
    {
        cout << "Выберите тип:\n";
        for (size_t i = 1; i < TypeName.size(); i++)
        {
            cout << i << ". " << TypeName[i] << "\n";
        }
        int t = inputInt("Ваш выбор: ");
        if (cin.eof()) return itNone;
        if (t >= 1 && t < static_cast<int>(TypeName.size())) return static_cast<ItemType>(t);
        cout << "Ошибка: неверный тип.\n";
    }
}

Base* SubjList::CreateObj() const
{
    Base* p = Base::Create(SelectType());
    if (p == nullptr)
    {
        cout << "Ошибка: не удалось создать объект.\n";
        return nullptr;
    }
    p->Input();
    return p;
}

void SubjList::Print() const
{
    if (Head() == nullptr)
    {
        cout << "Список пуст.\n";
        return;
    }

    int i = 0;
    for (Item* p = Head(); p != nullptr; p = p->Next(), i++)
    {
        cout << i << ". ";
        static_cast<Base*>(p)->Print();
    }
}

void SubjList::PrintType(ItemType t) const
{
    bool found = false;
    for (Item* p = Head(); p != nullptr; p = p->Next())
    {
        Base* b = static_cast<Base*>(p);
        if (b->GetType() == t)
        {
            found = true;
            b->Print();
        }
    }
    if (!found)
    {
        cout << "Объекты данного типа не найдены.\n";
    }
}

void SubjList::Sort()
{
    int n = Count();
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if ((*this)[i] > (*this)[j])
            {
                Insert(Remove(j), i);
            }
        }
    }
}

void SubjList::Find(float minVal, float maxVal) const
{
    bool found = false;
    int n = Count();
    for (int i = 0; i < n; i++)
    {
        if ((*this)[i] >= minVal && (*this)[i] <= maxVal)
        {
            found = true;
            (*this)[i].Print();
        }
    }
    if (!found)
    {
        cout << "В заданном диапазоне ничего не найдено.\n";
    }
}

void SubjList::run()
{
    int choice, ind;
    Item* item;
    Item* found;
    Base* p;
    float minVal, maxVal;

    while (true)
    {
        cout << "\n            ----- Меню -----\n";
        cout << "1. Add        - добавить объект в конец\n";
        cout << "2. Insert     - вставить объект по индексу\n";
        cout << "3. Delete     - удалить объект по индексу\n";
        cout << "4. GetItem    - получить объект по индексу\n";
        cout << "5. Remove     - исключить объект по индексу\n";
        cout << "6. Count      - посчитать количество элементов\n";
        cout << "7. GetIndex   - определить индекс элемента\n";
        cout << "8. Clear      - очистить список\n";
        cout << "9. PrintList  - показать адреса списка\n";
        cout << "10. PrintAll  - вывести все объекты\n";
        cout << "11. PrintType - вывести объекты одного типа\n";
        cout << "12. Sort      - сортировать по названию\n";
        cout << "13. Find      - поиск по времени жизни\n";
        cout << "0. Выход\n";
        cout << "-----------------------------------------------\n";

        choice = inputInt("Ваш выбор: ");
        switch (choice)
        {
            case 1:
                p = CreateObj();
                if (p != nullptr)
                {
                    Add(p);
                    cout << "Объект добавлен в конец списка.\n";
                }
                break;

            case 2:
                ind = inputInt("Введите индекс: ");
                p = CreateObj();
                if (p != nullptr)
                {
                    Insert(p, ind);
                    cout << "Операция вставки завершена.\n";
                }
                break;

            case 3:
                ind = inputInt("Введите индекс: ");
                Delete(ind);
                cout << "Операция удаления завершена.\n";
                break;

            case 4:
                ind = inputInt("Введите индекс: ");
                found = GetItem(ind);
                if (found != nullptr)
                {
                    cout << "Элемент с индексом " << ind << " найден. Адрес: " << found << "\n";
                    static_cast<Base*>(found)->Print();
                }
                else
                {
                    cout << "Ошибка: элемент не найден.\n";
                }
                break;

            case 5:
                ind = inputInt("Введите индекс: ");
                item = Remove(ind);
                if (item != nullptr)
                {
                    cout << "Элемент исключен. Адрес: " << item << "\n";
                    delete item;
                }
                else
                {
                    cout << "Ошибка: элемент не найден.\n";
                }
                break;

            case 6:
                cout << "Количество элементов в списке: " << Count() << "\n";
                break;

            case 7:
                ind = inputInt("Введите индекс: ");
                item = GetItem(ind);
                if (item != nullptr)
                {
                    cout << "Реальный индекс в списке: " << GetIndex(item) << "\n";
                }
                else
                {
                    cout << "Ошибка: элемент не существует.\n";
                }
                break;

            case 8:
                Clear();
                cout << "Список очищен.\n";
                break;

            case 9:
                PrintAddresses();
                break;

            case 10:
                Print();
                break;

            case 11:
                PrintType(SelectType());
                break;

            case 12:
                Sort();
                cout << "Список отсортирован по названию.\n";
                break;

            case 13:
                minVal = inputFloat("Минимальное время жизни (в годах): ");
                maxVal = inputFloat("Максимальное время жизни (в годах): ");
                Find(minVal, maxVal);
                break;

            case 0:
                cout << "До свидания!\n";
                return;

            default:
                cout << "Ошибка: такого пункта нет.\n";
        }
    }
}