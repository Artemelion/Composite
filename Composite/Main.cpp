#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Component
{
protected:
    string name;
    int price;

public:
    Component(string name, int price)
    {
        this->name = name;
        this->price = price;
    }

    virtual void Add(Component* component) = 0;
    virtual void Show(int depth) = 0;
    virtual int GetTotalPrice() = 0;
    virtual ~Component() {}
};

class Composite : public Component
{
private:
    vector<Component*> children;

public:
    Composite(string name, int price = 0) : Component(name, price)
    {
    }

    void Add(Component* component) override
    {
        children.push_back(component);
    }

    void Show(int depth) override
    {
        string indent(depth * 2, ' ');
        cout << indent << name << " - " << price << " грн" << endl;

        for (Component* child : children)
        {
            child->Show(depth + 1);
        }
    }

    int GetTotalPrice() override
    {
        int total = price;

        for (Component* child : children)
        {
            total += child->GetTotalPrice();
        }

        return total;
    }

    ~Composite()
    {
        for (Component* child : children)
        {
            delete child;
        }
    }
};

class Leaf : public Component
{
public:
    Leaf(string name, int price) : Component(name, price)
    {
    }

    void Add(Component* component) override
    {
    }

    void Show(int depth) override
    {
        string indent(depth * 2, ' ');
        cout << indent << name << " - " << price << " грн" << endl;
    }

    int GetTotalPrice() override
    {
        return price;
    }
};

Component* BuildOffice()
{
    Component* office = new Composite("Office");

    Component* reception = new Composite("Reception");
    reception->Add(new Leaf("Warm colors design", 12000));

    Component* coffeeTable = new Composite("Coffee table", 2500);
    coffeeTable->Add(new Leaf("10-20 computer magazines", 1200));
    reception->Add(coffeeTable);

    reception->Add(new Leaf("Soft sofa", 18000));

    Component* secretaryDesk = new Composite("Secretary desk", 4000);
    Component* secretaryComputer = new Composite("Computer", 22000);
    secretaryComputer->Add(new Leaf("Large hard drive", 3500));
    secretaryDesk->Add(secretaryComputer);
    secretaryDesk->Add(new Leaf("Office tools", 1500));
    reception->Add(secretaryDesk);

    reception->Add(new Leaf("Water cooler", 9000));

    Component* classroom1 = new Composite("Classroom 1");
    classroom1->Add(new Leaf("10 tables", 30000));
    classroom1->Add(new Leaf("Board", 5500));

    Component* teacherDesk = new Composite("Teacher desk", 3500);
    teacherDesk->Add(new Leaf("Computer", 20000));
    classroom1->Add(teacherDesk);

    classroom1->Add(new Leaf("Posters of great mathematicians", 2000));

    Component* classroom2 = new Composite("Classroom 2");

    Component* twentyTables = new Composite("20 tables", 60000);
    twentyTables->Add(new Leaf("Black color", 2000));
    twentyTables->Add(new Leaf("Oval or circle arrangement", 1500));
    classroom2->Add(twentyTables);

    classroom2->Add(new Leaf("Board", 5500));
    classroom2->Add(new Leaf("Soft sofa", 18000));

    Component* computerClassroom = new Composite("Computer classroom");

    Component* computerDesks = new Composite("10 computer desks", 45000);
    Component* deskComputers = new Composite("Computer on each desk");
    deskComputers->Add(new Leaf("Processor 2.2 GHz", 50000));
    deskComputers->Add(new Leaf("Hard drive 80 GB", 20000));
    deskComputers->Add(new Leaf("RAM 1024 MB", 15000));
    computerDesks->Add(deskComputers);
    computerDesks->Add(new Leaf("Socket near each desk", 8000));
    computerClassroom->Add(computerDesks);

    Component* board = new Composite("Board", 5500);
    board->Add(new Leaf("Colored markers set", 700));
    computerClassroom->Add(board);

    Component* diningRoom = new Composite("Dining room");
    diningRoom->Add(new Leaf("Coffee machine", 5000));

    Component* table = new Composite("Table", 4000);
    table->Add(new Leaf("4 chairs", 8000));
    diningRoom->Add(table);

    diningRoom->Add(new Leaf("Fridge", 18000));
    diningRoom->Add(new Leaf("Washbasin", 6000));

    office->Add(reception);
    office->Add(classroom1);
    office->Add(classroom2);
    office->Add(computerClassroom);
    office->Add(diningRoom);

    return office;
}

int main()
{
    Component* office = BuildOffice();

    office->Show(0);
    cout << endl;
    cout << "Total price: " << office->GetTotalPrice() << " грн" << endl;

    delete office;
    return 0;
}