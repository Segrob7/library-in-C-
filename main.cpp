#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ---------------------------------------------------------------------------
// Date
// ---------------------------------------------------------------------------

struct Date {
    int day = 1;
    int month = 1;
    int year = 1;
};

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

bool isValidDate(const Date& date) {
    if (date.year < 1 || date.year > 9999) return false;
    if (date.month < 1 || date.month > 12) return false;
    if (date.day < 1) return false;

    static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[date.month - 1];
    if (date.month == 2 && isLeapYear(date.year)) maxDay = 29;

    return date.day <= maxDay;
}

ostream& operator<<(ostream& os, const Date& date) {
    os << setfill('0')
       << setw(2) << date.day << '/'
       << setw(2) << date.month << '/'
       << setw(4) << date.year
       << setfill(' ');
    return os;
}

// ---------------------------------------------------------------------------
// Book
// ---------------------------------------------------------------------------

class Book {
public:
    Book(string author, string title, Date date)
        : author_(move(author)), title_(move(title)), date_(date) {}

    const string& author() const { return author_; }
    const string& title() const { return title_; }
    const Date& date() const { return date_; }

    void print() const {
        cout << "Author: " << author_ << "\n"
             << "Title:  " << title_ << "\n"
             << "Date:   " << date_ << "\n";
    }

private:
    string author_;
    string title_;
    Date date_;
};

// ---------------------------------------------------------------------------
// Input helpers (all of them return false only when the input stream ends)
// ---------------------------------------------------------------------------

string trim(const string& text) {
    const char* spaces = " \t\r\n";
    size_t first = text.find_first_not_of(spaces);
    if (first == string::npos) return "";
    size_t last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

bool readText(const string& prompt, string& result) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return false;

        result = trim(line);
        if (!result.empty()) return true;

        cout << "This field cannot be empty.\n";
    }
}

bool readDate(const string& prompt, Date& result) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return false;

        // Accepts both "25 12 2020" and "25/12/2020".
        replace(line.begin(), line.end(), '/', ' ');

        istringstream input(line);
        Date date;
        string extra;
        if (input >> date.day >> date.month >> date.year && !(input >> extra)
            && isValidDate(date)) {
            result = date;
            return true;
        }

        cout << "Invalid date. Use day month year, for example 25/12/2020.\n";
    }
}

bool readYesNo(const string& prompt, bool& result) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return false;

        line = trim(line);
        transform(line.begin(), line.end(), line.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });

        if (line == "y" || line == "yes") {
            result = true;
            return true;
        }
        if (line == "n" || line == "no") {
            result = false;
            return true;
        }

        cout << "Please answer with y or n.\n";
    }
}

// ---------------------------------------------------------------------------
// Catalog operations
// ---------------------------------------------------------------------------

vector<Book> registerBooks() {
    vector<Book> newBooks;
    bool another = true;

    while (another) {
        string author, title;
        Date date;

        cout << "\n--- Book registration ---\n";
        if (!readText("Author name: ", author)) break;
        if (!readText("Book title: ", title)) break;
        if (!readDate("Publication date (day month year): ", date)) break;

        newBooks.emplace_back(author, title, date);

        if (!readYesNo("Register another book? (y/n): ", another)) break;
    }

    return newBooks;
}

bool saveToFile(const vector<Book>& catalog, const string& filename) {
    ofstream file(filename);

    if (!file.is_open()) {
        cerr << "ERROR: could not open \"" << filename << "\" for writing.\n";
        return false;
    }

    for (const Book& book : catalog) {
        file << book.author() << "\n"
             << book.title() << "\n"
             << book.date().day << " " << book.date().month << " " << book.date().year << "\n";
    }

    if (!file) {
        cerr << "ERROR: failed while writing to \"" << filename << "\".\n";
        return false;
    }

    cout << "Catalog saved in \"" << filename << "\" (" << catalog.size() << " book(s)).\n";
    return true;
}

vector<Book> loadFromFile(const string& filename) {
    vector<Book> catalog;
    ifstream file(filename);

    // No file yet simply means an empty catalog.
    if (!file.is_open()) return catalog;

    string author, title, dateLine;
    int skipped = 0;

    while (getline(file, author) && getline(file, title) && getline(file, dateLine)) {
        istringstream input(dateLine);
        Date date;

        if (!(input >> date.day >> date.month >> date.year) || !isValidDate(date)) {
            ++skipped;
            continue;
        }

        catalog.emplace_back(author, title, date);
    }

    if (skipped > 0) {
        cerr << "Warning: " << skipped << " corrupted record(s) were ignored.\n";
    }

    return catalog;
}

void printCatalog(const vector<Book>& catalog) {
    if (catalog.empty()) {
        cout << "\nThe catalog is empty.\n";
        return;
    }

    for (size_t i = 0; i < catalog.size(); i++) {
        cout << "\nBook #" << (i + 1) << "\n";
        catalog[i].print();
    }
}

// ---------------------------------------------------------------------------
// Program
// ---------------------------------------------------------------------------

int main() {
    const string filename = "catalog.txt";

    vector<Book> catalog = loadFromFile(filename);
    cout << "Books loaded from the file: " << catalog.size() << "\n\n";

    bool wantsToRegister = false;
    if (readYesNo("Do you want to register new books? (y/n): ", wantsToRegister)
        && wantsToRegister) {
        vector<Book> newBooks = registerBooks();

        if (!newBooks.empty()) {
            catalog.insert(catalog.end(), newBooks.begin(), newBooks.end());
            saveToFile(catalog, filename);
        }
    }

    printCatalog(catalog);
    return 0;
}
