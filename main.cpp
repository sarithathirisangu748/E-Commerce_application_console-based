#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <list>
#include <map>
#include <algorithm>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>
#include <limits>
#include <ctime>
using namespace std;

// -------------------- Utility functions --------------------

string readLine(const string& prompt) {
    cout << prompt << flush;

    string value;
    if (!getline(cin, value))
        throw runtime_error("Input stream closed.");

    return value;
}

int readInt(const string& prompt) {
    while (true) {
        cout << prompt << flush;

        string line;

        if (!getline(cin, line))
            throw runtime_error("Input stream closed.");

        stringstream ss(line);
        int value;
        char extra;

        if (ss >> value && !(ss >> extra))
            return value;

        cout << "Please enter a valid integer.\n";
    }
}

double readDouble(const string& prompt) {
    while (true) {
        cout << prompt << flush;

        string line;

        if (!getline(cin, line))
            throw runtime_error("Input stream closed.");

        stringstream ss(line);
        double value;
        char extra;

        if (ss >> value && !(ss >> extra) && value >= 0)
            return value;

        cout << "Please enter a valid non-negative number.\n";
    }
}

string cleanField(string s) {
    replace(s.begin(), s.end(), '|', '/');
    return s;
}

vector<string> split(const string& line, char delimiter='|') {
    vector<string> parts;
    string part;
    stringstream ss(line);
    while (getline(ss, part, delimiter)) parts.push_back(part);
    return parts;
}

string nowText() {
    time_t t = time(nullptr);
    tm* local = localtime(&t);
    stringstream ss;
    ss << put_time(local, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

// -------------------- Custom exceptions --------------------

class ProductNotFound : public runtime_error {
public: ProductNotFound() : runtime_error("Product not found.") {}
};
class InsufficientStock : public runtime_error {
public: InsufficientStock() : runtime_error("Requested quantity is not available.") {}
};
class EmptyCart : public runtime_error {
public: EmptyCart() : runtime_error("Your cart is empty.") {}
};
class InvalidCoupon : public runtime_error {
public: InvalidCoupon() : runtime_error("Invalid coupon code.") {}
};
class OrderNotFound : public runtime_error {
public: OrderNotFound() : runtime_error("Order not found.") {}
};

// -------------------- Interfaces for multiple inheritance --------------------

class Discountable {
public:
    virtual double calculateDiscount() const = 0;
    virtual ~Discountable() = default;
};

class Taxable {
public:
    virtual double calculateTax() const = 0;
    virtual ~Taxable() = default;
};

// -------------------- User hierarchy --------------------

class User {
protected:
    int userID;
    string name, email, password;
    static int userCount;

public:
    User(int id=0, string n="", string e="", string p="")
        : userID(id), name(n), email(e), password(p) { if (id != 0) ++userCount; }

    virtual ~User() = default;
    int getID() const { return userID; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPasswordForStorage() const { return password; }
    bool checkPassword(const string& p) const { return password == p; }

    virtual string role() const = 0;
    virtual void displayDetails() const {
        cout << "ID: " << userID << " | Name: " << name
             << " | Email: " << email << " | Role: " << role() << '\n';
    }

    static int getUserCount() { return userCount; }
};
int User::userCount = 0;

class Admin : public User {
public:
    Admin(int id=0, string n="", string e="", string p="")
        : User(id, n, e, p) {}
    string role() const override { return "Admin"; }
    void displayDetails() const override {
        cout << "[ADMIN] ";
        User::displayDetails();
    }
};

class Customer : public User {
protected:
    string address;
public:
    Customer(int id=0, string n="", string e="", string p="", string a="")
        : User(id, n, e, p), address(a) {}
    string role() const override { return "Customer"; }
    string getAddress() const { return address; }
    void setAddress(const string& a) { address = a; }
    void displayDetails() const override {
        cout << "[CUSTOMER] ";
        User::displayDetails();
        cout << "Address: " << address << '\n';
    }
};

class PremiumCustomer : public Customer {
    int membershipPoints;
public:
    PremiumCustomer(int id=0, string n="", string e="", string p="", string a="", int points=0)
        : Customer(id, n, e, p, a), membershipPoints(points) {}
    string role() const override { return "Premium Customer"; }
    double specialDiscount() const { return 10.0; }
    int getPoints() const { return membershipPoints; }
    void addPoints(int p) { membershipPoints += p; }
    void displayDetails() const override {
        cout << "[PREMIUM CUSTOMER] ";
        User::displayDetails();
        cout << "Address: " << address << " | Points: " << membershipPoints << '\n';
    }
};

// -------------------- Product hierarchy --------------------

class Product : public Discountable, public Taxable {
protected:
    int id;
    string name, category, description;
    double price, discount;
    int stock;
    static int productCount;

public:
    Product(int i=0, string n="", string c="General", double p=0,
            int s=0, double d=0, string desc="")
        : id(i), name(n), category(c), description(desc),
          price(p), discount(d), stock(s) { if (i != 0) ++productCount; }

    virtual ~Product() = default;
    int getID() const { return id; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }
    double getDiscountRate() const { return discount; }
    void setName(const string& n) { name = n; }
    void setPrice(double p) { price = p; }
    void setStock(int s) { stock = s; }
    void setDiscount(double d) { discount = d; }
    void reduceStock(int q) {
        if (q <= 0) throw invalid_argument("Quantity must be positive.");
        if (q > stock) throw InsufficientStock();
        stock -= q;
    }
    void increaseStock(int q) {
        if (q <= 0) throw invalid_argument("Quantity must be positive.");
        stock += q;
    }
    double calculateDiscount() const override { return price * discount / 100.0; }
    double calculateTax() const override { return (price - calculateDiscount()) * 0.05; }
    double finalUnitPrice() const { return price - calculateDiscount() + calculateTax(); }
    virtual string type() const { return "General"; }
    virtual void display() const {
        cout << left << setw(6) << id << setw(22) << name.substr(0,20)
             << setw(16) << category.substr(0,14)
             << right << setw(10) << fixed << setprecision(2) << price
             << setw(7) << stock << setw(8) << discount << "%\n";
    }
    static int getProductCount() { return productCount; }

    // Operator overloading: compare products by price.
    bool operator<(const Product& other) const { return price < other.price; }
};
int Product::productCount = 0;

class Electronics : public Product {
    int warrantyMonths;
public:
    Electronics(int i=0, string n="", double p=0, int s=0, double d=0,
                string desc="", int w=12)
        : Product(i,n,"Electronics",p,s,d,desc), warrantyMonths(w) {}
    string type() const override { return "Electronics"; }
    void display() const override {
        Product::display();
        cout << "       Warranty: " << warrantyMonths << " months\n";
    }
};

class Clothing : public Product {
    string size, brand;
public:
    Clothing(int i=0, string n="", double p=0, int s=0, double d=0,
             string desc="", string z="M", string b="Generic")
        : Product(i,n,"Clothing",p,s,d,desc), size(z), brand(b) {}
    string type() const override { return "Clothing"; }
    void display() const override {
        Product::display();
        cout << "       Size: " << size << " | Brand: " << brand << '\n';
    }
};

class Book : public Product {
    string author;
public:
    Book(int i=0, string n="", double p=0, int s=0, double d=0,
         string desc="", string a="Unknown")
        : Product(i,n,"Books",p,s,d,desc), author(a) {}
    string type() const override { return "Books"; }
    void display() const override {
        Product::display();
        cout << "       Author: " << author << '\n';
    }
};

// -------------------- Cart classes --------------------

class CartItem {
    int productID, quantity;
    string productName;
    double unitPrice;
public:
    CartItem(int id=0, string n="", double p=0, int q=1)
        : productID(id), quantity(q), productName(n), unitPrice(p) {}
    int getProductID() const { return productID; }
    int getQuantity() const { return quantity; }
    string getProductName() const { return productName; }
    double getUnitPrice() const { return unitPrice; }
    double subtotal() const { return unitPrice * quantity; }
    void setQuantity(int q) { quantity = q; }

    friend ostream& operator<<(ostream& out, const CartItem& item) {
        out << left << setw(8) << item.productID << setw(22) << item.productName.substr(0,20)
            << right << setw(8) << item.quantity << setw(12) << fixed << setprecision(2)
            << item.unitPrice << setw(12) << item.subtotal();
        return out;
    }
};

class ShoppingCart {
    list<CartItem> items;
public:
    ShoppingCart() = default;
    bool isEmpty() const { return items.empty(); }
    const list<CartItem>& getItems() const { return items; }

    void addProduct(const Product& p, int quantity) {
        if (quantity <= 0) throw invalid_argument("Quantity must be positive.");
        if (quantity > p.getStock()) throw InsufficientStock();
        for (auto& item : items) {
            if (item.getProductID() == p.getID()) {
                int newQty = item.getQuantity() + quantity;
                if (newQty > p.getStock()) throw InsufficientStock();
                item.setQuantity(newQty);
                return;
            }
        }
        items.emplace_back(p.getID(), p.getName(), p.finalUnitPrice(), quantity);
    }

    void removeProduct(int id) {
        auto it = find_if(items.begin(), items.end(),
                          [id](const CartItem& x){ return x.getProductID() == id; });
        if (it == items.end()) throw ProductNotFound();
        items.erase(it);
    }

    void updateQuantity(int id, int q, const vector<unique_ptr<Product>>& products) {
        if (q <= 0) throw invalid_argument("Quantity must be positive.");
        auto it = find_if(items.begin(), items.end(),
                          [id](const CartItem& x){ return x.getProductID() == id; });
        if (it == items.end()) throw ProductNotFound();
        auto p = find_if(products.begin(), products.end(),
                         [id](const unique_ptr<Product>& x){ return x->getID() == id; });
        if (p == products.end()) throw ProductNotFound();
        if (q > (*p)->getStock()) throw InsufficientStock();
        it->setQuantity(q);
    }

    double total() const {
        double sum = 0;
        for (const auto& item : items) sum += item.subtotal();
        return sum;
    }

    void display() const {
        if (items.empty()) { cout << "Cart is empty.\n"; return; }
        cout << "\nID      Product                 Qty      Unit Price       Total\n";
        cout << string(66,'-') << '\n';
        for (const auto& item : items) cout << item << '\n';
        cout << string(66,'-') << "\nCart total: Rs. " << fixed << setprecision(2) << total() << "\n";
    }

    // Operator overloading: cart + item adds an item.
    ShoppingCart& operator+(const CartItem& item) {
        auto it = find_if(items.begin(), items.end(), [&](const CartItem& x) {
            return x.getProductID() == item.getProductID();
        });
        if (it == items.end()) items.push_back(item);
        else it->setQuantity(it->getQuantity() + item.getQuantity());
        return *this;
    }
};

// -------------------- Coupon and payment classes --------------------

class Coupon {
    string code;
    double percentage;
public:
    Coupon(string c="", double p=0) : code(c), percentage(p) {}
    double apply(const string& entered, double amount) const {
        if (entered != code || code.empty()) throw InvalidCoupon();
        return amount * percentage / 100.0;
    }
    string getCode() const { return code; }
};

class Payment {
protected:
    double amount;
public:
    explicit Payment(double a) : amount(a) {}
    virtual bool processPayment() = 0;
    virtual string method() const = 0;
    virtual ~Payment() = default;
};

class UPIPayment : public Payment {
    string upiID;
public:
    UPIPayment(double a, string u) : Payment(a), upiID(u) {}
    bool processPayment() override {
        cout << "Simulating UPI payment for Rs. " << fixed << setprecision(2) << amount
             << " using " << upiID << "...\n";
        return true;
    }
    string method() const override { return "UPI"; }
};

class CardPayment : public Payment {
    string holder;
public:
    CardPayment(double a, string h) : Payment(a), holder(h) {}
    bool processPayment() override {
        cout << "Simulating card payment for Rs. " << fixed << setprecision(2) << amount
             << " for " << holder << "...\n";
        return true;
    }
    string method() const override { return "Card (simulation)"; }
};

class CashOnDelivery : public Payment {
public:
    explicit CashOnDelivery(double a) : Payment(a) {}
    bool processPayment() override {
        cout << "Cash on delivery selected. Amount due: Rs. "
             << fixed << setprecision(2) << amount << '\n';
        return true;
    }
    string method() const override { return "Cash on Delivery"; }
};

// -------------------- Order and invoice --------------------

class Order {
    int orderID, customerID;
    string customerName, date, status, paymentMethod;
    vector<CartItem> items;
    double subtotalAmount, discountAmount, totalAmount;
public:
    Order(int oid=0, int cid=0, string cn="", vector<CartItem> it={},
          double sub=0, double disc=0, double total=0, string pay="")
        : orderID(oid), customerID(cid), customerName(cn), date(nowText()),
          status("Placed"), paymentMethod(pay), items(move(it)),
          subtotalAmount(sub), discountAmount(disc), totalAmount(total) {}
    int getID() const { return orderID; }
    int getCustomerID() const { return customerID; }
    string getStatus() const { return status; }
    double getTotal() const { return totalAmount; }
    void setStatus(const string& s) { status = s; }
    void display() const {
        cout << "\nOrder ID: " << orderID << " | Customer: " << customerName
             << " | Date: " << date << "\nStatus: " << status
             << " | Payment: " << paymentMethod << '\n';
        for (const auto& item : items) cout << item << '\n';
        cout << "Subtotal: Rs. " << subtotalAmount
             << " | Discount: Rs. " << discountAmount
             << " | Final: Rs. " << totalAmount << "\n";
    }
    string serialize() const {
        // Compact record: order metadata followed by semicolon-separated items.
        stringstream ss;
        ss << orderID << '|' << customerID << '|' << cleanField(customerName) << '|'
           << date << '|' << status << '|' << paymentMethod << '|'
           << subtotalAmount << '|' << discountAmount << '|' << totalAmount << '|';
        for (size_t i=0; i<items.size(); ++i) {
            if (i) ss << ';';
            ss << items[i].getProductID() << '~' << cleanField(items[i].getProductName())
               << '~' << items[i].getUnitPrice() << '~' << items[i].getQuantity();
        }
        return ss.str();
    }
    static Order deserialize(const string& line) {
        auto p = split(line);
        if (p.size() < 10) throw runtime_error("Invalid order record.");
        vector<CartItem> its;
        if (!p[9].empty()) {
            stringstream ss(p[9]); string token;
            while (getline(ss, token, ';')) {
                auto a = split(token, '~');
                if (a.size()==4)
                    its.emplace_back(stoi(a[0]),a[1],stod(a[2]),stoi(a[3]));
            }
        }
        Order o(stoi(p[0]),stoi(p[1]),p[2],its,stod(p[6]),stod(p[7]),stod(p[8]),p[5]);
        o.date=p[3]; o.status=p[4];
        return o;
    }
};

class Invoice {
public:
    static void print(const Order& order) {
        cout << "\n============== E-COMMERCE INVOICE ==============\n";
        order.display();
        cout << "================================================\n";
    }
};

// -------------------- Generic template classes --------------------

template <typename T>
class RecordStore {
    vector<T> records;
public:
    void add(const T& value) { records.push_back(value); }
    size_t size() const { return records.size(); }
    void clear() { records.clear(); }
    const vector<T>& getAll() const { return records; }
};

template <typename T>
int findRecordByID(const vector<T>& records, int id) {
    for (size_t i=0; i<records.size(); ++i)
        if (records[i]->getID() == id) return static_cast<int>(i);
    return -1;
}

// -------------------- File manager --------------------

class FileManager {
    string folder;
public:
    explicit FileManager(string f="data") : folder(move(f)) {}
    void ensureFiles() const {
        // The data directory must exist; the supplied project includes it.
        vector<string> names={"products.txt","customers.txt","admins.txt","orders.txt","coupons.txt"};
        for (const auto& n : names) {
            ofstream out(folder + "/" + n, ios::app);
        }
    }

    void loadProducts(vector<unique_ptr<Product>>& products) const {
        ifstream in(folder + "/products.txt");
        string line;
        while (getline(in,line)) {
            try {
                auto p=split(line);
                if (p.size()<8) continue;
                int id=stoi(p[0]); string type=p[1], name=p[2];
                double price=stod(p[4]); int stock=stoi(p[5]); double disc=stod(p[6]);
                string desc=p[7];
                if (type=="Electronics") products.push_back(make_unique<Electronics>(id,name,price,stock,disc,desc,p.size()>8?stoi(p[8]):12));
                else if (type=="Clothing") products.push_back(make_unique<Clothing>(id,name,price,stock,disc,desc,p.size()>8?p[8]:"M",p.size()>9?p[9]:"Generic"));
                else if (type=="Books") products.push_back(make_unique<Book>(id,name,price,stock,disc,desc,p.size()>8?p[8]:"Unknown"));
                else products.push_back(make_unique<Product>(id,name,p[3],price,stock,disc,desc));
            } catch (...) { /* skip malformed row */ }
        }
    }

    void saveProducts(const vector<unique_ptr<Product>>& products) const {
        ofstream out(folder + "/products.txt");
        for (const auto& p : products) {
            out << p->getID() << '|' << p->type() << '|' << cleanField(p->getName()) << '|'
                << p->getCategory() << '|' << p->getPrice() << '|' << p->getStock() << '|'
                << p->getDiscountRate() << "|Product item";
            if (auto e=dynamic_cast<Electronics*>(p.get())) out << "|12";
            else if (auto c=dynamic_cast<Clothing*>(p.get())) out << "|M|Generic";
            else if (auto b=dynamic_cast<Book*>(p.get())) out << "|Unknown";
            out << '\n';
        }
    }

    void loadCustomers(vector<shared_ptr<Customer>>& customers) const {
        ifstream in(folder + "/customers.txt"); string line;
        while (getline(in,line)) {
            try {
                auto p=split(line);
                if (p.size()<5) continue;
                if (p.size()>5 && p[5]=="PREMIUM")
                    customers.push_back(make_shared<PremiumCustomer>(stoi(p[0]),p[1],p[2],p[3],p[4],p.size()>6?stoi(p[6]):0));
                else customers.push_back(make_shared<Customer>(stoi(p[0]),p[1],p[2],p[3],p[4]));
            } catch (...) {}
        }
    }

    void saveCustomers(const vector<shared_ptr<Customer>>& customers) const {
        ofstream out(folder + "/customers.txt");
        for (const auto& c : customers) {
            auto premium=dynamic_pointer_cast<PremiumCustomer>(c);
            out << c->getID() << '|' << cleanField(c->getName()) << '|'
                << cleanField(c->getEmail()) << '|' << c->getPasswordForStorage()
                << '|' << cleanField(c->getAddress()) << '|'
                << (premium?"PREMIUM":"REGULAR") << '|'
                << (premium?premium->getPoints():0) << '\n';
        }
    }

    void loadAdmins(vector<shared_ptr<Admin>>& admins) const {
        ifstream in(folder + "/admins.txt"); string line;
        while (getline(in,line)) {
            try {
                auto p=split(line);
                if (p.size()>=4) admins.push_back(make_shared<Admin>(stoi(p[0]),p[1],p[2],p[3]));
            } catch (...) {}
        }
    }
    void saveAdmins(const vector<shared_ptr<Admin>>& admins) const {
        ofstream out(folder + "/admins.txt");
        for (const auto& a : admins)
            out << a->getID() << '|' << cleanField(a->getName()) << '|'
                << cleanField(a->getEmail()) << '|' << a->getPasswordForStorage() << '\n';
    }

    void loadOrders(vector<Order>& orders) const {
        ifstream in(folder + "/orders.txt"); string line;
        while (getline(in,line)) {
            try { orders.push_back(Order::deserialize(line)); } catch (...) {}
        }
    }
    void saveOrders(const vector<Order>& orders) const {
        ofstream out(folder + "/orders.txt");
        for (const auto& o : orders) out << o.serialize() << '\n';
    }
};

// Add storage accessor without exposing password to UI.

// -------------------- Main application controller --------------------

class Store {
    FileManager files;
    vector<unique_ptr<Product>> products;
    vector<shared_ptr<Customer>> customers;
    vector<shared_ptr<Admin>> admins;
    vector<Order> orders;
    map<int, Order> orderIndex;
    int nextProductID=1001, nextUserID=501, nextOrderID=9001;
    shared_ptr<Customer> currentCustomer;

    Product* productByID(int id) {
        for (auto& p : products) if (p->getID()==id) return p.get();
        return nullptr;
    }
    shared_ptr<Customer> customerByID(int id) {
        for (auto& c : customers) if (c->getID()==id) return c;
        return nullptr;
    }
    bool emailExists(const string& email) const {
        for (const auto& c:customers) if (c->getEmail()==email) return true;
        for (const auto& a:admins) if (a->getEmail()==email) return true;
        return false;
    }
    void saveAll() {
        files.saveProducts(products);
        files.saveCustomers(customers);
        files.saveAdmins(admins);
        files.saveOrders(orders);
    }
    void loadAll() {
        files.ensureFiles();
        files.loadProducts(products);
        files.loadCustomers(customers);
        files.loadAdmins(admins);
        files.loadOrders(orders);
        for (const auto& p:products) nextProductID=max(nextProductID,p->getID()+1);
        for (const auto& c:customers) nextUserID=max(nextUserID,c->getID()+1);
        for (const auto& a:admins) nextUserID=max(nextUserID,a->getID()+1);
        for (const auto& o:orders) nextOrderID=max(nextOrderID,o.getID()+1);
    }

    void seedData() {
        if (admins.empty()) {
            admins.push_back(make_shared<Admin>(1,"Store Admin","admin@shop.com","admin123"));
            cout << "Default admin created: admin@shop.com / admin123\n";
        }
        if (products.empty()) {
            products.push_back(make_unique<Electronics>(100,"Wireless Headphones",2499,15,10,"Bluetooth headphones",12));
            products.push_back(make_unique<Clothing>(101,"Cotton T-Shirt",599,30,5,"Regular fit T-shirt","L","Everyday"));
            products.push_back(make_unique<Book>(102,"C++ Programming",799,20,0,"Programming textbook","B. Stroustrup"));
            saveAll();
        }
        saveAll();
    }

    void showProducts(const vector<Product*>& list) const {
        if (list.empty()) { cout << "No products found.\n"; return; }
        cout << "\nID    Product               Category          Price   Stock Discount\n";
        cout << string(72,'-') << '\n';
        for (const Product* p:list) p->display();
    }
    vector<Product*> allProductPointers() const {
        vector<Product*> result;
        for (const auto& p:products) result.push_back(p.get());
        return result;
    }
    void browseProducts() const { showProducts(allProductPointers()); }

    void addProduct() {
        cout << "\n1. Electronics\n2. Clothing\n3. Book\n4. General product\n";
        int type=readInt("Choose category: ");
        string name=cleanField(readLine("Product name: "));
        double price=readDouble("Price: Rs. ");
        int stock=readInt("Opening stock: ");
        double discount=readDouble("Discount percentage (0-80): ");
        if (stock<0 || discount>80) { cout << "Invalid stock or discount.\n"; return; }
        string desc=cleanField(readLine("Description: "));
        int id=nextProductID++;
        if (type==1) {
            int warranty=readInt("Warranty months: ");
            products.push_back(make_unique<Electronics>(id,name,price,stock,discount,desc,warranty));
        } else if (type==2) {
            string size=readLine("Size: ");
            string brand=cleanField(readLine("Brand: "));
            products.push_back(make_unique<Clothing>(id,name,price,stock,discount,desc,size,brand));
        } else if (type==3) {
            string author=cleanField(readLine("Author: "));
            products.push_back(make_unique<Book>(id,name,price,stock,discount,desc,author));
        } else if (type==4) {
            string category=cleanField(readLine("Category: "));
            products.push_back(make_unique<Product>(id,name,category,price,stock,discount,desc));
        } else { cout << "Invalid category.\n"; return; }
        saveAll();
        cout << "Product added. Product ID: " << id << '\n';
    }

    void updateProduct() {
        int id=readInt("Product ID to update: ");
        Product* p=productByID(id);
        if (!p) throw ProductNotFound();
        cout << "1. Name  2. Price  3. Stock  4. Discount\n";
        int ch=readInt("Choose field: ");
        if (ch==1) p->setName(cleanField(readLine("New name: ")));
        else if (ch==2) p->setPrice(readDouble("New price: Rs. "));
        else if (ch==3) p->setStock(readInt("New stock: "));
        else if (ch==4) {
            double d=readDouble("New discount (0-80): ");
            if (d>80) throw invalid_argument("Discount cannot exceed 80%.");
            p->setDiscount(d);
        } else cout << "Invalid choice.\n";
        saveAll();
    }

    void deleteProduct() {
        int id=readInt("Product ID to delete: ");
        auto it=find_if(products.begin(),products.end(),[id](const auto& p){return p->getID()==id;});
        if (it==products.end()) throw ProductNotFound();
        products.erase(it);
        saveAll();
        cout << "Product deleted.\n";
    }

    void inventoryMenu() {
        int id=readInt("Product ID: ");
        Product* p=productByID(id);
        if (!p) throw ProductNotFound();
        cout << "Current stock: " << p->getStock() << "\n1. Add stock\n2. Set stock\n";
        int ch=readInt("Choice: ");
        if (ch==1) p->increaseStock(readInt("Quantity to add: "));
        else if (ch==2) {
            int q=readInt("New stock: ");
            if (q<0) throw invalid_argument("Stock cannot be negative.");
            p->setStock(q);
        }
        saveAll();
    }

    void searchProducts() const {
        cout << "1. Search by ID\n2. Search by name\n3. Search by category\n";
        int ch=readInt("Choice: ");
        vector<Product*> found;
        if (ch==1) {
            int id=readInt("Product ID: ");
            for (const auto& p:products) if (p->getID()==id) found.push_back(p.get());
        } else {
            string key=readLine(ch==2?"Product name: ":"Category: ");
            transform(key.begin(),key.end(),key.begin(),::tolower);
            for (const auto& p:products) {
                string value=ch==2?p->getName():p->getCategory();
                transform(value.begin(),value.end(),value.begin(),::tolower);
                if (value.find(key)!=string::npos) found.push_back(p.get());
            }
        }
        showProducts(found);
    }

    void sortProducts() {
        sort(products.begin(),products.end(),[](const auto& a,const auto& b){return *a < *b;});
        cout << "Products sorted by price (low to high).\n";
        browseProducts();
    }

    void viewCustomers() const {
        if (customers.empty()) { cout << "No customers registered.\n"; return; }
        for (const auto& c:customers) c->displayDetails();
    }

    void viewOrders(bool all) const {
        bool found=false;
        for (const auto& o:orders) {
            if (all || (currentCustomer && o.getCustomerID()==currentCustomer->getID())) {
                o.display(); found=true;
            }
        }
        if (!found) cout << "No orders found.\n";
    }

    void updateOrderStatus() {
        int id=readInt("Order ID: ");
        auto it=find_if(orders.begin(),orders.end(),[id](const Order& o){return o.getID()==id;});
        if (it==orders.end()) throw OrderNotFound();
        cout << "1. Processing\n2. Shipped\n3. Delivered\n4. Cancelled\n";
        int ch=readInt("New status: ");
        vector<string> statuses={"","Processing","Shipped","Delivered","Cancelled"};
        if (ch<1 || ch>4) { cout << "Invalid status.\n"; return; }
        it->setStatus(statuses[ch]);
        saveAll();
        cout << "Order status updated.\n";
    }

    void salesReport() const {
        double total=0;
        map<string,int> statusCount;
        for (const auto& o:orders) {
            if (o.getStatus()!="Cancelled") total+=o.getTotal();
            statusCount[o.getStatus()]++;
        }
        cout << "\n========== SALES REPORT ==========\n"
             << "Total orders: " << orders.size() << "\n"
             << "Recorded sales (excluding cancelled): Rs. "
             << fixed << setprecision(2) << total << '\n';
        cout << "Products in catalogue: " << products.size() << '\n';
        cout << "Registered customers: " << customers.size() << '\n';
        for (const auto& x:statusCount) cout << x.first << ": " << x.second << '\n';
    }

    void adminMenu() {
        while (true) {
            cout << "\n========== ADMIN DASHBOARD ==========\n"
                 << "1. Add Product\n2. View Products\n3. Search Product\n"
                 << "4. Update Product\n5. Delete Product\n6. Manage Inventory\n"
                 << "7. View Customers\n8. View Orders\n9. Update Order Status\n"
                 << "10. Sort Products by Price\n11. Sales Report\n12. Logout\n";
            int ch=readInt("Choice: ");
            try {
                switch(ch) {
                    case 1:addProduct();break;
                    case 2:browseProducts();break;
                    case 3:searchProducts();break;
                    case 4:updateProduct();break;
                    case 5:deleteProduct();break;
                    case 6:inventoryMenu();break;
                    case 7:viewCustomers();break;
                    case 8:viewOrders(true);break;
                    case 9:updateOrderStatus();break;
                    case 10:sortProducts();break;
                    case 11:salesReport();break;
                    case 12:return;
                    default:cout << "Invalid choice.\n";
                }
            } catch(const exception& e) { cout << "Error: " << e.what() << '\n'; }
        }
    }

    void registerCustomer() {
        string name=cleanField(readLine("Name: "));
        string email=cleanField(readLine("Email: "));
        if (emailExists(email)) { cout << "Email already registered.\n"; return; }
        string password=readLine("Password (demo account): ");
        string address=cleanField(readLine("Address: "));
        cout << "1. Regular customer\n2. Premium customer\n";
        int type=readInt("Select membership: ");
        int id=nextUserID++;
        if (type==2) customers.push_back(make_shared<PremiumCustomer>(id,name,email,password,address));
        else customers.push_back(make_shared<Customer>(id,name,email,password,address));
        saveAll();
        cout << "Registration successful. Your customer ID is " << id << ".\n";
    }

    void customerLogin() {
        string email=readLine("Email: ");
        string password=readLine("Password: ");
        for (auto& c:customers) {
            if (c->getEmail()==email && c->checkPassword(password)) {
                currentCustomer=c;
                cout << "Welcome, " << c->getName() << "!\n";
                customerMenu();
                currentCustomer.reset();
                return;
            }
        }
        cout << "Invalid email or password.\n";
    }

    void adminLogin() {
        string email=readLine("Admin email: ");
        string password=readLine("Password: ");
        for (const auto& a:admins) {
            if (a->getEmail()==email && a->checkPassword(password)) {
                cout << "Welcome, " << a->getName() << "!\n";
                adminMenu();
                return;
            }
        }
        cout << "Invalid admin credentials.\n";
    }

    void customerMenu() {
        ShoppingCart cart;
        string couponCode;
        while (true) {
            cout << "\n========== CUSTOMER DASHBOARD ==========\n"
                 << "1. View Profile\n2. Update Address\n3. Browse Products\n"
                 << "4. Search Products\n5. Add to Cart\n6. Remove from Cart\n"
                 << "7. Update Cart Quantity\n8. View Cart\n9. Apply Coupon\n"
                 << "10. Checkout\n11. Order History\n12. Cancel Order\n13. Logout\n";
            int ch=readInt("Choice: ");
            try {
                if (ch==1) currentCustomer->displayDetails();
                else if (ch==2) {
                    currentCustomer->setAddress(cleanField(readLine("New address: ")));
                    saveAll();
                } else if (ch==3) browseProducts();
                else if (ch==4) searchProducts();
                else if (ch==5) {
                    int id=readInt("Product ID: ");
                    int q=readInt("Quantity: ");
                    Product* p=productByID(id);
                    if (!p) throw ProductNotFound();
                    cart.addProduct(*p,q);
                    cout << "Added to cart.\n";
                } else if (ch==6) {
                    cart.removeProduct(readInt("Product ID: "));
                    cout << "Removed from cart.\n";
                } else if (ch==7) {
                    int id=readInt("Product ID: "), q=readInt("New quantity: ");
                    cart.updateQuantity(id,q,products);
                } else if (ch==8) cart.display();
                else if (ch==9) {
                    couponCode=readLine("Coupon code (SAVE10): ");
                    if (couponCode!="SAVE10") throw InvalidCoupon();
                    cout << "Coupon accepted: 10% discount at checkout.\n";
                } else if (ch==10) checkout(cart,couponCode);
                else if (ch==11) viewOrders(false);
                else if (ch==12) cancelCustomerOrder();
                else if (ch==13) return;
                else cout << "Invalid choice.\n";
            } catch(const exception& e) { cout << "Error: " << e.what() << '\n'; }
        }
    }

    void checkout(ShoppingCart& cart, string& couponCode) {
        if (cart.isEmpty()) throw EmptyCart();

        // Revalidate stock at checkout before accepting payment.
        for (const auto& item:cart.getItems()) {
            Product* p=productByID(item.getProductID());
            if (!p) throw ProductNotFound();
            if (item.getQuantity()>p->getStock()) throw InsufficientStock();
        }

        double subtotal=cart.total();
        double discount=0;
        if (!couponCode.empty()) discount=subtotal*0.10;
        if (auto premium=dynamic_pointer_cast<PremiumCustomer>(currentCustomer))
            discount += (subtotal-discount)*premium->specialDiscount()/100.0;
        double total=max(0.0,subtotal-discount);

        cout << "\n========== ORDER SUMMARY ==========\n";
        cart.display();
        cout << "Coupon/member discount: Rs. " << fixed << setprecision(2) << discount
             << "\nAmount payable: Rs. " << total << '\n';
        cout << "Payment: 1. UPI  2. Card  3. Cash on Delivery\n";
        int choice=readInt("Choose payment: ");
        unique_ptr<Payment> payment;
        string method;
        if (choice==1) {
            string upi=readLine("Demo UPI ID (any text): ");
            payment=make_unique<UPIPayment>(total,upi);
        } else if (choice==2) {
            string holder=readLine("Cardholder name (simulation only): ");
            payment=make_unique<CardPayment>(total,holder);
        } else if (choice==3) payment=make_unique<CashOnDelivery>(total);
        else { cout << "Invalid payment choice. Checkout cancelled.\n"; return; }

        if (!payment->processPayment()) { cout << "Payment failed.\n"; return; }

        vector<CartItem> orderItems(cart.getItems().begin(),cart.getItems().end());
        // Reduce stock only after simulated payment succeeds.
        for (const auto& item:orderItems) productByID(item.getProductID())->reduceStock(item.getQuantity());

        Order order(nextOrderID++,currentCustomer->getID(),currentCustomer->getName(),
                    orderItems,subtotal,discount,total,payment->method());
        orders.push_back(order);
        saveAll();
        Invoice::print(order);
        cart=ShoppingCart();
        couponCode.clear();
    }

    void cancelCustomerOrder() {
        int id=readInt("Order ID to cancel: ");
        auto it=find_if(orders.begin(),orders.end(),[&](const Order& o){
            return o.getID()==id && o.getCustomerID()==currentCustomer->getID();
        });
        if (it==orders.end()) throw OrderNotFound();
        if (it->getStatus()=="Cancelled" || it->getStatus()=="Delivered") {
            cout << "This order cannot be cancelled.\n"; return;
        }
        it->setStatus("Cancelled");
        saveAll();
        cout << "Order marked as cancelled. Contact store admin for refund/stock reconciliation in this demo.\n";
    }

public:
    Store() { loadAll(); seedData(); }
    ~Store() { saveAll(); }

    void run() {
        while (true) {
            cout << "\n============================================\n"
                 << "       E-COMMERCE SHOPPING SYSTEM\n"
                 << "============================================\n"
                 << "1. Admin Login\n2. Customer Registration\n"
                 << "3. Customer Login\n4. Browse Products\n"
                 << "5. Search Products\n6. Exit\n";
            int ch=readInt("Enter your choice: ");
            try {
                switch(ch) {
                    case 1:adminLogin();break;
                    case 2:registerCustomer();break;
                    case 3:customerLogin();break;
                    case 4:browseProducts();break;
                    case 5:searchProducts();break;
                    case 6:saveAll();cout << "Thank you for using the store!\n";return;
                    default:cout << "Invalid choice. Try again.\n";
                }
            } catch(const exception& e) { cout << "Error: " << e.what() << '\n'; }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    try {
        Store application;
        application.run();
    } catch(const exception& e) {
        cerr << "Application error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
