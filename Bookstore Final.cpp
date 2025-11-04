#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

class Account {
private:
    string username, password, role;
    double balance;

public:
    Account(string username = "", string password = "", double balance = 0, string role = "customer") {
        this->username = username;
        this->password = password;
        this->balance = balance;
        this->role = role;
    }

    string get_username() const { return username; }
    string get_password() const { return password; }
    string get_role() const { return role; }
    double get_balance() const { return balance; }

    void set_balance(double b) { balance = b; }
};

class Book {
private:
    int id, qty;
    double price;
    string title, author;

public:
    Book(int i = 0, int q = 0, double p = 0, string t = "", string a = "")
            : id(i), qty(q), price(p), title(t), author(a) {}

    int getId() const { return id; }
    int getQty() const { return qty; }
    double getPrice() const { return price; }
    string getTitle() const { return title; }

    void setQty(int q) { qty = q; }

    void show() const {
        cout << id << "\t" << qty << "\t" << price << "\t" << title << "\t" << author << "\n";
    }
};

class Transaction {
public:
    string username, bookTitle;
    int quantity;
    double totalPrice;

    Transaction(string u = "", string b = "", int q = 0, double tp = 0, string dt = "")
            : username(u), bookTitle(b), quantity(q), totalPrice(tp) {}
};

class Library {
private:
    vector<Book> books;
    vector<Account> accounts;
    vector<Transaction> transactions;
    double store_balance;
    Account *currentUser = nullptr;

public:
    Library() {
        store_balance = 0;
        // Default admin
        accounts.push_back(Account("admin", "1234", 0, "admin"));
    }

    void start() {
        while (true) {
            cout << "\n--- Bookstore Management System ---\n";
            cout << "1. Login\n2. Register\n3. Exit\n";
            cout << "Enter choice: ";
            char opt;
            cin >> opt;

            if (opt == '1')
                userLogin();
            else if (opt == '2')
                userRegister();
            else if (opt == '3') {
                cout << "Goodbye!\n";
                break;
            } else
                cout << "Invalid option.\n";
        }
    }

private:
    void userLogin() {
        string username, password;
        cout << "Username: ";
        cin.ignore();
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);

        for (auto &account: accounts) {
            if (account.get_username() == username && account.get_password() == password) {
                currentUser = &account;
                cout << "Login successful!\n";
                if (account.get_role() == "customer")
                    customerMenu();
                else
                    adminMenu();
                return;
            }
        }
        cout << "Invalid credentials.\n";
    }

    void userRegister() {
        string username, password;
        double balance;

        cout << "Enter username: ";
        cin >> username;
        for (auto &acc: accounts) {
            if (acc.get_username() == username) {
                cout << "Username already exists.\n";
                return;
            }
        }

        cout << "Enter password: ";
        cin.ignore();
        getline(cin, password);
        if (password.size() < 8) {
            cout << "Password too short.\n";
            return;
        }

        cout << "Enter initial balance: ";
        cin >> balance;

        accounts.push_back(Account(username, password, balance));
        cout << "Registration successful!\n";
        saveAccounts();
    }

    void customerMenu() {
        while (true) {
            cout << "\n--- Customer Menu ---\n";
            cout << "1. Browse Books\n";
            cout << "2. Buy Book\n";
            cout << "3. View Balance\n";
            cout << "4. Deposit Balance\n";
            cout << "5. Logout\n";
            cout << "------------------------\n";
            cout << "Enter your choice: ";
            char opt;
            cin >> opt;

            if (opt == '1')
                browseBooks();
            else if (opt == '2')
                buyBook();
            else if (opt == '3')
                viewBalance();
            else if (opt == '4')
                depositBalance();
            else if (opt == '5') {
                cout << "Logging out...\n";
                currentUser = nullptr;
                break;
            } else
                cout << "Invalid choice.\n";
        }
    }

    void adminMenu() {
        while (true) {
            cout << "\n--- Admin Menu ---\n";
            cout << "1. View Books\n";
            cout << "2. Add Book\n";
            cout << "3. Logout\n";
            cout << "Enter choice: ";
            char opt;
            cin >> opt;

            if (opt == '1')
                browseBooks();
            else if (opt == '2')
                addBook();
            else if (opt == '3') {
                cout << "Logging out...\n";
                break;
            } else
                cout << "Invalid choice.\n";
        }
    }

    void browseBooks() {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        cout << "\nID\tQty\tPrice\tTitle\tAuthor\n";
        cout << "--------------------------------------\n";
        for (auto &book: books)
            book.show();
    }

    void addBook() {
        int id, qty;
        double price;
        string title, author;

        cout << "Enter ID: ";
        cin >> id;

        for (auto &b: books)
            if (b.getId() == id) {
                cout << "Book ID already exists.\n";
                return;
            }

        cout << "Enter Quantity: ";
        cin >> qty;
        cout << "Enter Price: ";
        cin >> price;
        cin.ignore();
        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);

        books.emplace_back(id, qty, price, title, author);
        cout << "Book added successfully!\n";
    }

    void buyBook() {
        if (books.empty()) {
            cout << "No books available to buy.\n";
            return;
        }

        int id, quantity;
        cout << "Enter Book ID: ";
        cin >> id;
        cout << "Enter Quantity: ";
        cin >> quantity;

        for (auto &book: books) {
            if (book.getId() == id) {
                if (quantity > book.getQty()) {
                    cout << "Not enough stock.\n";
                    return;
                }

                double totalPrice = quantity * book.getPrice();
                if (currentUser->get_balance() < totalPrice) {
                    cout << "Insufficient balance.\n";
                    return;
                }

                book.setQty(book.getQty() - quantity);
                currentUser->set_balance(currentUser->get_balance() - totalPrice);
                store_balance += totalPrice;


                transactions.emplace_back(currentUser->get_username(), book.getTitle(), quantity, totalPrice);
                saveAccounts();
                saveTransactions();

                cout << "Purchase successful!\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }

    void viewBalance() {
        cout << "Your current balance: " << fixed << setprecision(2)
             << currentUser->get_balance() << " USD\n";
    }

    void depositBalance() {
        double amount;
        cout << "Enter deposit amount: ";
        cin >> amount;
        if (amount <= 0) {
            cout << "Invalid amount.\n";
            return;
        }

        currentUser->set_balance(currentUser->get_balance() + amount);
        saveAccounts();
        cout << "Deposit successful! New balance: " << currentUser->get_balance() << " USD\n";
    }

    void saveAccounts() {
        ofstream fout("accounts.txt");
        for (auto &acc: accounts) {
            fout << acc.get_username() << " "
                 << acc.get_password() << " "
                 << acc.get_balance() << " "
                 << acc.get_role() << "\n";
        }
        fout.close();
    }

    void saveTransactions() {
        ofstream fout("transactions.txt", ios::app);
        for (auto &t: transactions) {
            fout << t.username << ","
                 << t.bookTitle << ","
                 << t.quantity << ","
                 << t.totalPrice << ",";
            transactions.clear();
            fout.close();
        }
    }
};
int main() {
    Library lib;
    lib.start();
    return 0;
}
