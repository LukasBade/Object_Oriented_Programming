#include <iostream>
#include <vector>

using namespace std;

//HIER Interface IComponent (Component im Composite Pattern)
class IComponent {
public:
    virtual ~IComponent() = default;
    virtual double get_price() const = 0;

    // Default-Implementierung für Blattknoten (Product), damit add() auf IComponent* aufrufbar ist
    virtual void add(IComponent* component) {}
};

//HIER Klasse Product (Leaf im Composite Pattern)
class Product : public IComponent {
private:
    double price;

public:
    explicit Product(double price) : price(price) {}

    double get_price() const override {
        return price;
    }
};

//HIER Klasse Box (Composite im Composite Pattern)
class Box : public IComponent {
private:
    vector<IComponent*> children;

public:
    ~Box() override {
        for (IComponent* child : children) {
            delete child;
        }
    }

    void add(IComponent* component) override {
        children.push_back(component);
    }

    double get_price() const override {
        double total = 0.0;
        for (const IComponent* child : children) {
            total += child->get_price();
        }
        return total;
    }
};

void calculate_price(IComponent *component)
{
    cout << "Preis: " << component->get_price() << endl;
}

int main(int argc, char* argv[]) {

    cout << "Preisermittlung fuer ein einfaches Produkt: " << endl;
    IComponent *product = new Product(10);
    calculate_price(product);
    cout << endl;

    cout << "Preisermittlung fuer eine verschachtelte Box: " << endl;
    IComponent *outer_box = new Box;
    IComponent *inner_box_1 = new Box;
    IComponent *product_1 = new Product(10);
    IComponent *product_2 = new Product(5);
    IComponent *product_3 = new Product(4);
    inner_box_1->add(product_1);
    inner_box_1->add(product_2);
    IComponent *inner_box_2 = new Box;
    inner_box_2->add(product_3);
    outer_box->add(inner_box_1);
    outer_box->add(inner_box_2);
    calculate_price(outer_box);
    cout << endl;
    
    cout << "Preisermittlung fuer eine erweiterte verschachtelte Box: " << endl;
    IComponent *product_4 = new Product(7);
    inner_box_2->add(product_4);
    calculate_price(outer_box);
    cout << endl;

    //HIER Speicher freigeben (optional, vermeidet Memory Leaks)
    delete product;
    delete outer_box;

    return 0;
}