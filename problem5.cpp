// create a class product with attributes productname and price. write a function
// getCostlier(float discountPercentage) that reduces the price using the this pointer.
// display the updated price of the product.
#include <iostream>
#include <string>
using namespace std;

class Product {
    public:
    string productName;
    float price;

    // Constructor
    Product(string name, float p) {
        this->productName = name;
        this->price = p;
    }

    // Reduces the price by the given discount percentage using the this pointer
    void getCostlier(float discountPercentage) {
        this->price = this->price - (this->price * discountPercentage / 100.0f);
    }

    // Display the (updated) price
    void display() {
        cout << "Product : " << this->productName << "\n";
        cout << "Price   : " << this->price << "\n";
    }
};

int main() {
    Product p("Laptop", 50000.0f);

    cout << "--- Before discount ---\n";
    p.display();

    float discount = 10.0f;  // 10 %
    p.getCostlier(discount);

    cout << "\n--- After a " << discount << "% discount ---\n";
    p.display();

    return 0;
}
