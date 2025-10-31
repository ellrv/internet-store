#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include <limits>
#include <cctype>
#include <locale.h>

#define NOMINMAX
#include <windows.h>

using namespace std;

enum class CustomerType {
    VIP,
    Regular
};

// Класс Товар
class Product {
private:
    string name;
    double price;

public:
    Product(const string& n = "", double p = 0.0)
        : name(n), price(p) {}

    string getName() const { return name; }
    double getPrice() const { return price; }

    void setName(const string& newName) {
        if (!newName.empty()) name = newName;
    }

    void setPrice(double newPrice) {
        if (newPrice >= 0 && newPrice <= 1000000)
            price = newPrice;
    }

    void show() const {
        cout << "Товар: " << name << ", цена: " << price << " руб.\n";
    }
};

// Класс Клиент
class Customer {
private:
    string surname;
    CustomerType type;
    vector<shared_ptr<Product>> cart;

public:
    Customer(const string& s = "", CustomerType t = CustomerType::Regular)
        : surname(s), type(t) {}

    string getSurname() const { return surname; }
    CustomerType getType() const { return type; }

    void addProduct(shared_ptr<Product> product) {
        if (product) {
            cart.push_back(product);
            cout << "Добавлен товар '" << product->getName()
                << "' в заказ клиента " << surname << endl;
        }
    }

    double getTotal() const {
        double total = 0;
        for (auto& item : cart)
            total += item->getPrice();

        if (type == CustomerType::VIP)
            total *= 0.9; // скидка 10%

        return total;
    }

    void showInfo() const {
        cout << "\n=== Информация о клиенте ===\n";
        cout << "Фамилия: " << surname << endl;
        cout << "Тип клиента: " << (type == CustomerType::VIP ? "VIP" : "Обычный") << endl;

        if (cart.empty()) {
            cout << "Нет заказанных товаров.\n";
        }
        else {
            cout << "Список товаров:\n";
            for (auto& product : cart)
                product->show();
            cout << "Общая сумма заказа: " << getTotal() << " руб.\n";
            if (type == CustomerType::VIP)
                cout << "(Применена скидка 10%)\n";
        }
    }
};

// Класс Магазин (Singleton)
class Store {
private:
    static Store* instance;
    vector<shared_ptr<Product>> products;
    vector<shared_ptr<Customer>> customers;

    Store() {
        addProduct("Ноутбук", 50000);
        addProduct("Смартфон", 30000);
        addProduct("Наушники", 6000);
        addCustomer("Иванов", CustomerType::Regular);
        addCustomer("Петров", CustomerType::VIP);
    }

public:
    static Store* getInstance() {
        if (!instance)
            instance = new Store();
        return instance;
    }

    ~Store() {
        cout << "Магазин закрыт. Очистка данных...\n";
        products.clear();
        customers.clear();
    }

    void addProduct(const string& name, double price) {
        for (auto& p : products) {
            if (equalsIgnoreCase(p->getName(), name)) {
                cout << "Ошибка: товар '" << name << "' уже существует!\n";
                return;
            }
        }
        products.push_back(make_shared<Product>(name, price));
        cout << "Добавлен товар '" << name << "' в каталог.\n";
    }

    void addCustomer(const string& name, CustomerType type) {
        for (auto& c : customers) {
            if (equalsIgnoreCase(c->getSurname(), name)) {
                cout << "Ошибка: клиент '" << name << "' уже зарегистрирован!\n";
                return;
            }
        }
        customers.push_back(make_shared<Customer>(name, type));
        cout << "Клиент '" << name << "' добавлен в систему.\n";
    }

    shared_ptr<Product> findProduct(const string& name) {
        for (auto& p : products)
            if (equalsIgnoreCase(p->getName(), name))
                return p;
        return nullptr;
    }

    shared_ptr<Customer> findCustomer(const string& name) {
        for (auto& c : customers)
            if (equalsIgnoreCase(c->getSurname(), name))
                return c;
        return nullptr;
    }

    void buyProduct(const string& customerName, const string& productName) {
        auto customer = findCustomer(customerName);
        auto product = findProduct(productName);

        if (!customer) {
            cout << "Ошибка: клиент не найден.\n";
            return;
        }
        if (!product) {
            cout << "Ошибка: товар не найден.\n";
            return;
        }

        customer->addProduct(product);
    }

    void showAllProducts() const {
        cout << "\n=== Каталог товаров ===\n";
        if (products.empty())
            cout << "Нет товаров.\n";
        else
            for (auto& p : products)
                p->show();
    }

    void showAllCustomers() const {
        cout << "\n=== Список клиентов ===\n";
        if (customers.empty())
            cout << "Нет зарегистрированных клиентов.\n";
        else
            for (auto& c : customers)
                c->showInfo();
    }

    static bool equalsIgnoreCase(const string& a, const string& b) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i)
            if (tolower(a[i]) != tolower(b[i]))
                return false;
        return true;
    }

    double totalSum() const {
        double sum = 0;
        for (auto& c : customers)
            sum += c->getTotal();
        return sum;
    }
};

Store* Store::instance = nullptr;

// Функции для безопасного ввода 
string inputStringLettersOnly(const string& msg) {
    string s;
    while (true) {
        cout << msg;
        getline(cin, s);
        if (s.empty()) {
            cout << "Ошибка: ввод не должен быть пустым!\n";
            continue;
        }

        bool valid = true;
        for (unsigned char c : s) { 
            if (!isalpha(c)) {      
                valid = false;
                break;
            }
        }

        if (valid) return s;
        cout << "Ошибка: вводить можно только буквы!\n";
    }
}


double inputDouble(const string& msg) {
    string s;
    double val;
    while (true) {
        cout << msg;
        getline(cin, s); 
        try {
            size_t pos;
            val = stod(s, &pos); 
            if (pos != s.length()) { 
                throw invalid_argument("Лишние символы");
            }
            if (val < 0 || val > 1000000) {
                throw out_of_range("Число вне диапазона");
            }
            return val;
        }
        catch (...) {
            cout << "Ошибка: введите корректное число от 0 до 1 000 000!\n";
        }
    }
}


int inputInt(const string& msg, int min, int max) {
    int val;
    while (true) {
        cout << msg;
        if(cin.peek() == '\n') {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите целое число." << endl;
            continue;
        }
        cin >> val;
        if (!cin.fail() && val >= min && val <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        else if (cin.peek() != '\n') {
            cout << "Ошибка! Введите только целое число без лишних символов." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else if (val < min || val > max) {
            cout << "Ошибка! Число должно быть от " << min << " до " << max << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
    }
}

// Меню 
void showMenu() {
    cout << "\n=== МЕНЮ ===\n";
    cout << "1. Добавить клиента\n";
    cout << "2. Добавить товар\n";
    cout << "3. Оформить заказ\n";
    cout << "4. Показать всех клиентов\n";
    cout << "5. Показать все товары\n";
    cout << "6. Показать общую сумму заказов\n";
    cout << "0. Выход\n";
}

int main() {
    
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    Store* store = Store::getInstance();
    int choice;

    cout << "Добро пожаловать в систему интернет-магазина!\n";

    do {
        showMenu();
        choice = inputInt("Выберите пункт: ", 0, 6);

        switch (choice) {
        case 1: {
            string name = inputStringLettersOnly("Введите фамилию клиента: ");
            cout << "1 - Обычный, 2 - VIP\n";
            int t = inputInt("Тип клиента: ", 1, 2);
            CustomerType type = (t == 2) ? CustomerType::VIP : CustomerType::Regular;
            store->addCustomer(name, type);
            break;
        }
        case 2: {
            string name = inputStringLettersOnly("Введите название товара: ");
            double price = inputDouble("Введите цену товара: ");
            store->addProduct(name, price);
            break;
        }
        case 3: {
            string c = inputStringLettersOnly("Введите фамилию клиента: ");
            string p = inputStringLettersOnly("Введите название товара: ");
            store->buyProduct(c, p);
            break;
        }
        case 4:
            store->showAllCustomers();
            break;
        case 5:
            store->showAllProducts();
            break;
        case 6:
            cout << "Общая сумма всех заказов: " << store->totalSum() << " руб.\n";
            break;
        case 0:
            cout << "Выход из программы...\n";
            break;
        }
    } while (choice != 0);

    delete store;
    return 0;
}
