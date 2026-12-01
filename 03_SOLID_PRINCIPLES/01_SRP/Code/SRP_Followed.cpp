#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Product class representing any item in eCommerce.
class Product
{
public:
    string name;
    double price;

    Product(string name, double price)
    {
        this->name = name;
        this->price = price;
    }
};

// 1. ShoppingCart: Only responsible for Cart related business logic.

class ShoppingCart
{
private:
    vector<Product*> products; // Store heap-allocated products

public:
    // The cart OWNS its products, so it deletes them when it is destroyed.
    ~ShoppingCart()
    {
        for (Product *p : products)
        {
            delete p;
        }
    }

    void addProduct(Product *p)
    {
        products.push_back(p);
    }

    // const at the end → this method does not modify the cart.
    const vector<Product *> &getProducts() const
    {
        return products;
    }

    // Calculates total price in cart.
    double calculateTotal() const
    {
        double total = 0;
        for (auto p : products)
        {
            total += p->price;
        }
        return total;
    }
};

// 2. ShoppingCartPrinter: Only responsible for printing invoices

class ShoppingCartPrinter
{
private:
    ShoppingCart *cart;

public:
    ShoppingCartPrinter(ShoppingCart *cart)
    {
        this->cart = cart;
    }

    void printInvoice()
    {
        cout << "Shopping Cart Invoice:\n";
        for (auto p : cart->getProducts())
        {
            cout << p->name << " - Rs " << p->price << endl;
        }
        cout << "Total: Rs " << cart->calculateTotal() << endl;
    }
};

// 3. ShoppingCartStorage: Only responsible for saving cart to DB

class ShoppingCartStorage {
private:
    ShoppingCart* cart; 

public:
    ShoppingCartStorage(ShoppingCart* cart) { 
        this->cart = cart; 
    }

    void saveToDatabase() {
        cout << "Saving shopping cart to database..." << endl;
    }
};


int main() {
    // Stack objects are destroyed automatically at the end of main(),
    // so there is nothing to delete manually.
    ShoppingCart cart;

    // Products are created with new, but the cart deletes them
    // in its destructor.
    cart.addProduct(new Product("Laptop", 50000));
    cart.addProduct(new Product("Mouse", 2000));

    ShoppingCartPrinter printer(&cart);
    printer.printInvoice();

    ShoppingCartStorage db(&cart);
    db.saveToDatabase();

    return 0;
}