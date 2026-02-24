#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

// ================= BOOK CLASS =================
class Book {
public:
    int id;
    string title;
    string author;
    int quantity;

    Book(int _id, string _title, string _author, int _qty)
        : id(_id), title(_title), author(_author), quantity(_qty) {}

    void display() const {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Author: " << author
             << " | Quantity: " << quantity << endl;
    }
};

// ================= LIBRARY CLASS =================
class Library {
private:
    vector<Book> books;

    bool isValidText(const string &text) {
        if (text.empty()) return false;
        for (char c : text) {
            if (!(isalnum(c) || c == ' ' || c == ',' || c == '.' || c == '-'))
                return false;
        }
        return true;
    }

    int getValidInt(const string &prompt, int minValue = 0) {
        int val;
        while (true) {
            cout << prompt;
            cin >> val;

            if (cin.fail() || val < minValue) {
                cout << " Invalid input. Enter number >= "
                     << minValue << endl;
                cin.clear();
                cin.ignore(1000, '\n');
            } else {
                cin.ignore(1000, '\n');
                return val;
            }
        }
    }

    string getValidString(const string &prompt) {
        string input;
        while (true) {
            cout << prompt;
            getline(cin, input);
            if (isValidText(input))
                return input;
            cout << " Invalid input. Use letters/numbers only.\n";
        }
    }

public:
    Library() { loadFromFile(); }
    ~Library() { saveToFile(); }

    void addBook() {
        cout << "\n--- Add Book ---\n";

        int id = getValidInt("Enter Book ID: ", 1);

        for (const Book &b : books) {
            if (b.id == id) {
                cout << " Book ID already exists!\n";
                return;
            }
        }

        string title = getValidString("Enter Title: ");
        string author = getValidString("Enter Author: ");
        int qty = getValidInt("Enter Quantity: ", 0);

        books.emplace_back(id, title, author, qty);
        cout << " Book added successfully!\n";
    }

    void searchById() const {
        cout << "\n--- Search by ID ---\n";
        int id;
        cout << "Enter Book ID: ";
        cin >> id;

        if (cin.fail()) {
            cout << " Invalid input.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }

        for (const Book &b : books) {
            if (b.id == id) {
                b.display();
                return;
            }
        }
        cout << " Book not found.\n";
    }

    void searchByTitle() const {
        cout << "\n--- Search by Title ---\n";
        string title;
        cin.ignore();
        cout << "Enter Book Title (partial/full): ";
        getline(cin, title);

        bool found = false;
        for (const Book &b : books) {
            if (b.title.find(title) != string::npos) {
                b.display();
                found = true;
            }
        }

        if (!found)
            cout << " Book not found.\n";
    }

    void displayBooks() const {
        cout << "\n--- All Books ---\n";
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }

        for (const Book &b : books)
            b.display();
    }

    void issueBook() {
        int id = getValidInt("Enter Book ID to issue: ", 1);

        for (Book &b : books) {
            if (b.id == id) {
                if (b.quantity > 0) {
                    b.quantity--;
                    cout << " Book issued successfully.\n";
                } else {
                    cout << " Book out of stock.\n";
                }
                return;
            }
        }
        cout << " Book not found.\n";
    }

    void returnBook() {
        int id = getValidInt("Enter Book ID to return: ", 1);

        for (Book &b : books) {
            if (b.id == id) {
                b.quantity++;
                cout << " Book returned successfully.\n";
                return;
            }
        }
        cout << " Book not found.\n";
    }

    void deleteBook() {
        int id = getValidInt("Enter Book ID to delete: ", 1);

        auto it = remove_if(books.begin(), books.end(),
            [id](const Book &b) { return b.id == id; });

        if (it != books.end()) {
            books.erase(it, books.end());
            cout << " Book deleted successfully.\n";
        } else {
            cout << " Book not found.\n";
        }
    }

    void saveToFile() {
        ofstream out("library.txt");
        for (const Book &b : books) {
            out << b.id << "," << b.title << ","
                << b.author << "," << b.quantity << endl;
        }
    }

    void loadFromFile() {
        ifstream in("library.txt");
        string line;

        while (getline(in, line)) {
            stringstream ss(line);
            string id, title, author, qty;

            getline(ss, id, ',');
            getline(ss, title, ',');
            getline(ss, author, ',');
            getline(ss, qty, ',');

            books.emplace_back(stoi(id), title, author, stoi(qty));
        }
    }
};

// ================= AUTHENTICATION =================
bool authenticateManager() {
    string username, password;
    int attempts = 3;

    while (attempts--) {
        cout << "\n--- Manager Login ---\n";
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        if (username == "admin" && password == "password123") {
            cout << " Login successful.\n";
            return true;
        }

        cout << " Invalid credentials. Attempts left: "
             << attempts << endl;
    }

    return false;
}

// ================= MANAGER MENU =================
void managerMenu(Library &lib) {
    int choice;
    do {
        cout << "\n--- Manager Menu ---\n";
        cout << "1. Add Book\n";
        cout << "2. Search Book by ID\n";
        cout << "3. Search Book by Title\n";
        cout << "4. Display All Books\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Delete Book\n";
        cout << "8. Logout\n";

        while (true) {
            cout << "Enter choice: ";
            cin >> choice;

            if (cin.fail()) {
                cout << " Invalid input. Enter numbers only.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            if (choice < 1 || choice > 8) {
                cout << " Invalid option. Select 1-8.\n";
                continue;
            }

            break;
        }

        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.searchById(); break;
            case 3: lib.searchByTitle(); break;
            case 4: lib.displayBooks(); break;
            case 5: lib.issueBook(); break;
            case 6: lib.returnBook(); break;
            case 7: lib.deleteBook(); break;
            case 8: cout << " Logging out...\n"; break;
        }

    } while (choice != 8);
}

// ================= USER MENU =================
void userMenu(Library &lib) {
    int choice;
    do {
        cout << "\n--- User Menu ---\n";
        cout << "1. Search Book by ID\n";
        cout << "2. Search Book by Title\n";
        cout << "3. View All Books\n";
        cout << "4. Exit\n";

        while (true) {
            cout << "Enter choice: ";
            cin >> choice;

            if (cin.fail()) {
                cout << " Invalid input. Enter numbers only.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            if (choice < 1 || choice > 4) {
                cout << " Invalid option. Select 1-4.\n";
                continue;
            }

            break;
        }

        switch (choice) {
            case 1: lib.searchById(); break;
            case 2: lib.searchByTitle(); break;
            case 3: lib.displayBooks(); break;
            case 4: cout << " Thank you for visiting.\n"; break;
        }

    } while (choice != 4);
}

// ================= MAIN =================
int main() {
    Library lib;
    int role;

    while (true) {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Login as Manager\n";
        cout << "2. Enter as User\n";
        cout << "3. Exit\n";

        while (true) {
            cout << "Select option: ";
            cin >> role;

            if (cin.fail()) {
                cout << " Invalid input. Enter numbers only.\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            if (role < 1 || role > 3) {
                cout << " Invalid option. Select 1-3.\n";
                continue;
            }

            break;
        }

        switch (role) {
            case 1:
                if (authenticateManager())
                    managerMenu(lib);
                break;
            case 2:
                userMenu(lib);
                break;
            case 3:
                cout << " Exiting. Have a great day!\n";
                return 0;
        }
    }
}