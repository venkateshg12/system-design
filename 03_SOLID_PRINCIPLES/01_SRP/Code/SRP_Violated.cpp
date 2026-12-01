#include <string>
#include <vector>
#include <iostream>

using namespace std;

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

// Violating SRP:ShoppingCart is handling multiple responsibilities

class ShoppingCart
{
private:
    vector<Product*> products;

public:
    // The cart OWNS its products, so it deletes them when it is destroyed.
    ~ShoppingCart()
    {
        for (Product *p : products)
        {
            delete p;
        }
    }

    void addProduct(Product *product)
    {
        products.push_back(product);
    }

    
    /*

    const             → read-only
    vector<Product*>  → what we're accessing
    &                 → reference to the existing vector

    */
   
   /*
   Give me a reference to your existing vector of Product*, let me 
   read it without copying it, but don't let me modify the vector itself.
   */

    const vector<Product*> & getProducts()
    {
        return products;
    }

    // 1. Calculates total price in cart.
    double calculateTotal()
    {
        double total = 0;
        for (auto p : products)
        {
            total += p->price;
        }
        return total;
    }

    void printInvoice()
    {
        cout << "Shopping Cart Invoice:\n";
        for (auto p : products)
        {
            cout << p->name << " - Rs " << p->price << endl;
        }
        cout << "Total: Rs " << calculateTotal() << endl;
    }

    // 3. Violating SRP - Saves to DB (Should be in a separate class)
    void saveToDatabase()
    {
        cout << "Saving shopping cart to database..." << endl;
    }
};



int main() {
    // Stack object: destroyed automatically at the end of main().
    ShoppingCart cart;

    cart.addProduct(new Product("Laptop", 50000));
    cart.addProduct(new Product("Mouse", 2000));

    cart.printInvoice();
    cart.saveToDatabase();

    return 0;
}