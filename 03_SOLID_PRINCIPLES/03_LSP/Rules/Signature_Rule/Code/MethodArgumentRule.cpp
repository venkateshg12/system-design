#include <iostream>
using namespace std;


// Method Argument Rule : 
// Subtype method arguments can be identical or wider than the supertype
// Java enforces this by requiring the same method signature for overrides


/*
When a subclass overrides a method, its parameter types must remain compatible with the parameter 
types promised by the parent, so code written for the parent can safely use the child
*/



class Parent
{
public:
    void print(string msg)
    {
        cout << "Parent: " << msg << endl;
    }
};

class Child : public Parent
{
public:
    void print(string msg)
    {
        cout << "Child: " << msg << endl;
    }
};

class Client
{
private:
    Parent *p;

public:
    Client(Parent *p)
    {
        this->p = p;
    }
    void printMsg()
    {
        p->print("Hello");
    }
};

int main()
{
    Parent* parent = new Parent();
    Parent *child = new Child();
    Client* client = new Client(parent);
    client->printMsg();
}