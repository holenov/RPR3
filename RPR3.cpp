#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <Windows.h>

using namespace std;

struct Book {
    int    number;
    string title;
    int    year;
    string language;
    string author;
    string usage;
};

class Library {
private:
    vector<Book> books; 

public:
    Library() {}

    explicit Library(const vector<Book>& data) : books(data) {}

    Library(const Library& other) : books(other.books) {
        cout << "[Конструктор копіювання викликано]\n";
    }

    explicit operator int() const {
        return static_cast<int>(books.size());
    }

    explicit operator string() const {
        return "Бібліотека містить " + to_string(books.size()) + " книг(и)";
    }

    void input() {
        Book b;
        b.number = static_cast<int>(books.size()) + 1;
        cout << "  Назва книги: ";       getline(cin >> ws, b.title);
        cout << "  Рік видання: ";       cin >> b.year;
        cout << "  Мова (українська/російська/англійська): ";
        cin >> ws; getline(cin, b.language);
        cout << "  Прізвище автора: ";   getline(cin >> ws, b.author);
        cout << "  Форма користування (власна/бібліотека): ";
        getline(cin >> ws, b.usage);
        books.push_back(b);
    }

    void input(int n) {
        for (int i = 0; i < n; i++) {
            cout << "\n--- Книга " << (i + 1) << " ---\n";
            input();
        }
    }

    void input(const Book& b) {
        books.push_back(b);
    }

    void output() const {
        if (books.empty()) { cout << "Бібліотека порожня.\n"; return; }
        printHeader();
        for (const auto& b : books) printBook(b);
        printLine();
    }

    void output(const string& lang) const {
        cout << "\nКниги мовою: " << lang << "\n";
        printHeader();
        bool found = false;
        for (const auto& b : books) {
            if (b.language == lang) { printBook(b); found = true; }
        }
        if (!found) cout << "  (немає)\n";
        printLine();
    }

    void output(const string& lang, const string& usage) const {
        cout << "\nКниги мовою «" << lang << "», форма: «" << usage << "»\n";
        printHeader();
        bool found = false;
        for (const auto& b : books) {
            if (b.language == lang && b.usage == usage) {
                printBook(b); found = true;
            }
        }
        if (!found) cout << "  (немає)\n";
        printLine();
    }

    void sort() {
        std::sort(books.begin(), books.end(),
            [](const Book& a, const Book& b) { return a.year < b.year; });
        renumber();
        cout << "[Відсортовано за роком видання]\n";
    }

    void sort(const string& field) {
        if (field == "title") {
            std::sort(books.begin(), books.end(),
                [](const Book& a, const Book& b) { return a.title < b.title; });
        }
        else if (field == "year") {
            std::sort(books.begin(), books.end(),
                [](const Book& a, const Book& b) { return a.year < b.year; });
        }
        else if (field == "author") {
            std::sort(books.begin(), books.end(),
                [](const Book& a, const Book& b) { return a.author < b.author; });
        }
        else if (field == "language") {
            std::sort(books.begin(), books.end(),
                [](const Book& a, const Book& b) { return a.language < b.language; });
        }
        else {
            throw invalid_argument("Невідоме поле сортування: " + field);
        }
        renumber();
        cout << "[Відсортовано за полем: " << field << "]\n";
    }

    void sort(bool ascending) {
        std::sort(books.begin(), books.end(),
            [ascending](const Book& a, const Book& b) {
                return ascending ? a.year < b.year : a.year > b.year;
            });
        renumber();
        cout << "[Відсортовано за роком: "
            << (ascending ? "зростання" : "спадання") << "]\n";
    }

    void findUkrainianLibraryBooks() const {
        cout << "\n=== Книги українською мовою з бібліотеки ===\n";
        output("українська", "бібліотека");
    }

private:
    void renumber() {
        for (int i = 0; i < (int)books.size(); i++)
            books[i].number = i + 1;
    }

    void printLine() const {
        cout << string(85, '-') << "\n";
    }

    void printHeader() const {
        printLine();
        printf("%-4s %-22s %-6s %-14s %-16s %-12s\n",
            "№", "Назва", "Рік", "Мова", "Автор", "Форма");
        printLine();
    }

    void printBook(const Book& b) const {
        printf("%-4d %-22s %-6d %-14s %-16s %-12s\n",
            b.number,
            b.title.substr(0, 22).c_str(),
            b.year,
            b.language.substr(0, 14).c_str(),
            b.author.substr(0, 16).c_str(),
            b.usage.substr(0, 12).c_str());
    }
};

ostream& operator<<(ostream& os, const Library& lib) {
    os << static_cast<string>(lib); 
    return os;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "========================================\n";
    cout << "   БІБЛІОТЕКА КНИГ — Варіант 8\n";
    cout << "========================================\n\n";

    vector<Book> testData = {
        {1, "Кобзар",             1840, "українська", "Шевченко",   "бібліотека"},
        {2, "Лісова пісня",       1911, "українська", "Леся Українка","бібліотека"},
        {3, "Тіні забутих предків",1911,"українська", "Коцюбинський","власна"},
        {4, "Майстер і Маргарита",1967, "російська",  "Булгаков",   "бібліотека"},
        {5, "1984",               1949, "англійська", "Оруелл",     "власна"},
        {6, "Brave New World",    1932, "англійська", "Хакслі",     "бібліотека"},
        {7, "Чорна рада",         1857, "українська", "Куліш",      "бібліотека"},
        {8, "Війна і мир",        1869, "російська",  "Толстой",    "власна"},
    };

    Library lib(testData);

    cout << "Кількість книг (int): " << static_cast<int>(lib) << "\n";
    cout << (static_cast<string>(lib)) << "\n\n";

    cout << "=== УСІ КНИГИ ===\n";
    lib.output();

    Library libCopy(lib);
    cout << "\n[Копія: " << static_cast<string>(libCopy) << "]\n";

    cout << "\n=== СОРТУВАННЯ ЗА АВТОРОМ ===\n";
    lib.sort("author");
    lib.output();

    cout << "\n=== СОРТУВАННЯ ЗА РОКОМ (спадання) ===\n";
    lib.sort(false);
    lib.output();

    cout << "\n=== КНИГИ АНГЛІЙСЬКОЮ ===\n";
    lib.output("англійська");

    lib.findUkrainianLibraryBooks();

    cout << "\n=== ДОДАЄМО НОВУ КНИГУ (програмно) ===\n";
    Book newBook = { 0, "Захар Беркут", 1883, "українська", "Франко", "бібліотека" };
    lib.input(newBook);
    lib.sort("year");
    lib.output();

    lib.findUkrainianLibraryBooks();

    cout << "\n=== Програма завершена ===\n";
    return 0;
}
