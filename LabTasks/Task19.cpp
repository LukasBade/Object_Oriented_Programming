#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include <array>
using namespace std;

//class meal abstract
class Meal
{
    //Auch Attribute 
    public:
        virtual void prepare() = 0;
        virtual void add_topping(string topping) = 0;
};



//klasse pizza
class Pizza:public Meal
{
    private:
        string name;
        vector<string> toppings;
    public:
        Pizza(string name):name(name){}
        void add_topping(string topping) override;
        void prepare() override;
        
};

void Pizza::prepare()
{
    cout << "Pizza " << name << ". Pizzaboden, belegt mit: " << endl;
    for (string topping : toppings)
    {
        cout <<"- " << topping << endl;
    }
}

void Pizza::add_topping(string topping) //arbeitet mit vector
{
    toppings.push_back(topping);
}

//klasse burger
class Burger:public Meal
{
    private:
        string name;
        vector<string> toppings;
    public:
        Burger(string name):name(name){}
        void add_topping(string topping) override;
        void prepare() override;
        
};

void Burger::prepare()
{
    cout << name << ". Brötchen mit: " << endl;
    for (string topping : toppings)
    {
        cout <<"- " << topping << endl;
    }
}

void Burger::add_topping(string topping)
{
    toppings.push_back(topping);
}

int main(int argc, char* argv[])
{
    Pizza *mista = new Pizza("Mista");
    mista->add_topping("Salami");
    mista->add_topping("Pilzen");
    Meal *hawaii = new Pizza("Hawaii");
    hawaii->add_topping("Schinken");
    hawaii->add_topping("Ananas");
    Burger *hamburger = new Burger("Hamburger");
    hamburger->add_topping("Hackfleisch");
    Meal *cheesburger = new Burger("Cheesburger");
    cheesburger->add_topping("Hackfleisch");
    cheesburger->add_topping("Käse");
    array<Meal *, 4> menu = {mista, hawaii, hamburger, cheesburger};
    for (Meal *g : menu)
    {
        g->prepare(); //*[1]
    }
    return 0;
}

