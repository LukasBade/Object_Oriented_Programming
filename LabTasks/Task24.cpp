#include <iostream>
#include <list>
#include <string>
#include <map>
#include <exception>

using namespace std;

//HIER OutOfStockException (Exception für zu geringen Lagerbestand)
class OutOfStockException : public exception {
private:
    string _message;

public:
    explicit OutOfStockException(const string& message) : _message(message) {}

    const char* what() const noexcept override {
        return _message.c_str();
    }
};

//HIER ISubscriber (Interface für Observer)
class ISubscriber {
public:
    virtual ~ISubscriber() = default;
    virtual void update(const string& message) = 0;
};

//HIER Customer und GoldCustomer (Concrete Observers mit Pre-Increment IDs)
class Customer : public ISubscriber {
protected:
    int _id;

public:
    static int _id_generator;

    Customer() : _id(++_id_generator) {}

    void update(const string& message) override {
        cout << "Customer " << _id << ": neue Nachricht verfügbar --> " << message << endl;
    }
};

class GoldCustomer : public ISubscriber {
private:
    int _id;

public:
    static int _id_generator;

    GoldCustomer() : _id(++_id_generator) {}

    void update(const string& message) override {
        cout << "GoldCustomer " << _id << ": neue Nachricht verfügbar --> " << message << endl;
    }
};

class Store
{
public:
    //HIER Methoden von Store (subscribe, unsubscribe, notify_subscribers, deliver_products, sell_products)
    void subscribe(ISubscriber* subscriber) {
        _subscribers.push_back(subscriber);
    }

    void unsubscribe(ISubscriber* subscriber) {
        _subscribers.remove(subscriber);
    }

    void notify_subscribers(const string& message) {
        for (ISubscriber* subscriber : _subscribers) {
            subscriber->update(message);
        }
    }

    void deliver_products(const string& product, unsigned int amount) {
        unsigned int current = _product_availability[product];
        bool was_empty = (current == 0);

        cout << "Vorrätige Artikel vom Typ " << product << ": " << current << endl;
        cout << "Ausgelieferte Artikel vom Typ " << product << ": " << amount << endl;

        current += amount;
        _product_availability[product] = current;
        cout << "Neuer Bestand: " << current << endl;

        if (was_empty) {
            notify_subscribers("Neue Artikel vom Typ " + product + " verfügbar.");
        }
    }

    void sell_products(const string& product, unsigned int amount) {
        unsigned int current = _product_availability[product];

        if (amount > current) {
            //HIER Kein cout davor, damit nur die Exception-Ausgabe erscheint
            throw OutOfStockException(
                "Es sind " + to_string(current) + " Artikel vom Typ " + product +
                " verfügbar. Es können nicht " + to_string(amount) + " Artikel verkauft werden."
            );
        }

        cout << "Vorrätige Artikel vom Typ " << product << ": " << current << endl;
        cout << "Verkaufte Artikel vom Typ " << product << ": " << amount << endl;
        current -= amount;
        _product_availability[product] = current;
        cout << "Neuer Bestand: " << current << endl;

        if (current == 0) {
            notify_subscribers("Artikel vom Typ " + product + " nicht mehr verfügbar");
        }
    }

private:
    list<ISubscriber *> _subscribers;
    map<string, unsigned int> _product_availability{{"iPhone", 0}, {"Galaxy", 5}};
};

int Customer::_id_generator = 100;
int GoldCustomer::_id_generator = 0;

void manage_store()
{
    try
    {
        Store *store = new Store;
        ISubscriber *customer_1 = new Customer();
        store->subscribe(customer_1);
        ISubscriber *customer_2 = new GoldCustomer();
        store->subscribe(customer_2);
        ISubscriber *customer_3 = new GoldCustomer();
        store->subscribe(customer_3);
        store->deliver_products("iPhone", 5);
        store->unsubscribe(customer_3);
        store->sell_products("iPhone", 3);
        ISubscriber *customer_4 = new Customer();
        store->subscribe(customer_4);
        store->deliver_products("iPhone", 5);
        store->sell_products("iPhone", 7);
        store->unsubscribe(customer_1);
        ISubscriber *customer_5 = new GoldCustomer();
        store->subscribe(customer_5);
        store->deliver_products("iPhone", 15);
        store->sell_products("Galaxy", 8);
    }
    catch (exception &e)
    {
        cout << e.what() << endl;
    }
    catch (...)
    {
        cout << "Ein unbekannter Fehler ist aufgetreten." << endl;
    }
}

int main(int argc, char *argv[])
{
    manage_store();
    return 0;
}