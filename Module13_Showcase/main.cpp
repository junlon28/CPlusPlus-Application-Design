#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <cmath>
using namespace std;

const int MAX_PRODUCTS = 100;

class Product
{
public:
    int id;
    string name;
    int quantity;
    double price;

    Product() : id(0), name(""), quantity(0), price(0)
    {
    }

    void display() const
    {
        cout << "ID: " << id << " | " << name << " | Stock: " << quantity
             << " | Price: $" << fixed << setprecision(2) << price << endl;
    }
};

Product products[MAX_PRODUCTS];
int productCount = 0;

string readLine(string prompt)
{
    string line;
    cout << prompt;
    if (!getline(cin, line))
    {
        exit(0);
    }
    return line;
}

int readNumber(string prompt, int minimum, int maximum)
{
    while (true)
    {
        stringstream input(readLine(prompt));
        int number;
        char extra;
        if (input >> number && !(input >> extra) && number >= minimum && number <= maximum)
        {
            return number;
        }
        cout << "Invalid input. Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}

double readPrice()
{
    while (true)
    {
        stringstream input(readLine("Enter unit price: $"));
        double price;
        char extra;
        if (input >> price && !(input >> extra) && isfinite(price) && price >= 0 && price <= 1000000)
        {
            return price;
        }
        cout << "Invalid price. Enter a number from 0 to 1000000.\n";
    }
}

// Binary search requires products to be sorted by ID.
int binarySearch(int target)
{
    int left = 0;
    int right = productCount - 1;
    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        if (products[mid].id == target)
        {
            return mid;
        }
        if (products[mid].id < target)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
    return -1;
}

void insertProduct(Product product)
{
    int pos = productCount;
    while (pos > 0 && products[pos - 1].id > product.id)
    {
        products[pos] = products[pos - 1];
        pos--;
    }
    products[pos] = product;
    productCount++;
}

bool saveRecords()
{
    ofstream file("inventory.txt");
    for (int i = 0; i < productCount; i++)
    {
        file << products[i].id << '\n' << products[i].name << '\n'
             << products[i].quantity << '\n' << setprecision(17) << products[i].price << '\n';
    }
    file.close();
    if (!file)
    {
        cout << "Warning: inventory could not be saved.\n";
        return false;
    }
    return true;
}

void loadRecords()
{
    ifstream file("inventory.txt");
    Product product;
    while (productCount < MAX_PRODUCTS && file >> product.id)
    {
        string rest;
        getline(file, rest);
        if (!getline(file, product.name) || !(file >> product.quantity >> product.price))
        {
            break;
        }
        if (product.id > 0 && product.id <= 1000000 && product.quantity >= 0 && product.quantity <= 1000000
            && isfinite(product.price) && product.price >= 0 && product.price <= 1000000
            && product.name.find_first_not_of(" \t\r") != string::npos && binarySearch(product.id) == -1)
        {
            insertProduct(product);
        }
    }
}

void addProduct()
{
    if (productCount == MAX_PRODUCTS)
    {
        cout << "Inventory is full.\n";
        return;
    }
    Product product;
    while (true)
    {
        product.id = readNumber("Enter product ID: ", 1, 1000000);
        if (binarySearch(product.id) == -1)
        {
            break;
        }
        cout << "ID already exists. Try again.\n";
    }
    do
    {
        product.name = readLine("Enter product name: ");
        if (product.name.find_first_not_of(" \t\r") == string::npos)
        {
            cout << "Name cannot be empty. Try again.\n";
        }
        else
        {
            break;
        }
    }
    while (true);
    product.quantity = readNumber("Enter stock quantity: ", 0, 1000000);
    product.price = readPrice();
    insertProduct(product);
    if (saveRecords())
    {
        cout << "Product added and saved.\n";
    }
}

void viewProducts()
{
    if (productCount == 0)
    {
        cout << "No products available.\n";
        return;
    }
    cout << "\n--- Inventory (sorted by ID) ---\n";
    for (int i = 0; i < productCount; i++)
    {
        Product* productPtr = &products[i];
        productPtr->display();
    }
}

void searchProduct()
{
    int index = binarySearch(readNumber("Enter ID to search: ", 1, 1000000));
    if (index == -1)
    {
        cout << "Product not found.\n";
    }
    else
    {
        products[index].display();
    }
}

void updateStock()
{
    int index = binarySearch(readNumber("Enter ID to update: ", 1, 1000000));
    if (index == -1)
    {
        cout << "Product not found.\n";
        return;
    }
    products[index].quantity = readNumber("Enter new quantity: ", 0, 1000000);
    if (saveRecords())
    {
        cout << "Stock updated and saved.\n";
    }
}

void deleteProduct()
{
    int index = binarySearch(readNumber("Enter ID to delete: ", 1, 1000000));
    if (index == -1)
    {
        cout << "Product not found.\n";
        return;
    }
    for (int i = index; i < productCount - 1; i++)
    {
        products[i] = products[i + 1];
    }
    productCount--;
    if (saveRecords())
    {
        cout << "Product deleted and saved.\n";
    }
}

void inventoryReport()
{
    double total = 0;
    int lowStock = 0;
    cout << "\n=== INVENTORY REPORT ===\n";
    for (int i = 0; i < productCount; i++)
    {
        total += products[i].quantity * products[i].price;
        if (products[i].quantity <= 5)
        {
            cout << "Low stock: " << products[i].name << " (" << products[i].quantity << ")\n";
            lowStock++;
        }
    }
    cout << "Total products: " << productCount << endl;
    cout << "Low-stock products: " << lowStock << endl;
    cout << "Total inventory value: $" << fixed << setprecision(2) << total << endl;
}

int main()
{
    loadRecords();
    int choice;
    do
    {
        cout << "\n=== INVENTORY MANAGEMENT ===\n"
             << "1. Add Product\n2. View Products\n3. Search Product\n"
             << "4. Update Stock\n5. Delete Product\n6. Inventory Report\n7. Exit\n";
        choice = readNumber("Choose an option: ", 1, 7);
        switch (choice)
        {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateStock(); break;
            case 5: deleteProduct(); break;
            case 6: inventoryReport(); break;
            case 7: cout << "Goodbye!\n"; break;
        }
    }
    while (choice != 7);
    return 0;
}
