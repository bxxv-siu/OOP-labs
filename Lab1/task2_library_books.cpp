#include <iostream>
#include <string>
#include <vector>
#include <clocale>
#include <stdexcept>

using namespace std;

enum BookType {
    fict = 1,
    tech = 2
};

class Book {
private:
    string author;
    string title;
    BookType type;

public:

    Book(string a, string t, BookType tp) {
        if (a.empty() || t.empty()) {
            throw invalid_argument("Автор и название не могут быть пустыми!");
        }

        author = a;
        title = t;
        type = tp;
    }

    string getAuthor() const {
        return author;
    }

    string getTitle() const {
        return title;
    }

    BookType getType() const {
        return type;
    }

    void print() const {
        cout << "Автор: " << author
            << ", название: " << title
            << ", тип: ";

        switch (type) {
        case fict:
            cout << "художественная";
            break;
        case tech:
            cout << "техническая";
            break;
        }

        cout << endl;
    }
};

class Library {
private:
    vector<Book> books;

public:

    void addBook(const Book& book) {
        books.push_back(book);
    }

    void printBooks() const {
        cout << "Список книг библиотеки:" << endl;

        for (int i = 0; i < books.size(); i++) {
            books[i].print();
        }
    }

    // п.Б
    void countWithSwitch() const {
        int fiction = 0;
        int technical = 0;

        for (int i = 0; i < books.size(); i++) {
            switch (books[i].getType()) {
            case fict:
                fiction++;
                break;
            case tech:
                technical++;
                break;
            }
        }

        cout << "\nПодсчет с помощью switch:" << endl;
        cout << "Художественных книг: " << fiction << endl;
        cout << "Технических книг: " << technical << endl;
    }

    // п.В
    void countWithoutSwitch() const {
        int fiction = 0;
        int technical = 0;

        for (int i = 0; i < books.size(); i++) {
            if (books[i].getType() == fict) {
                fiction++;
            }
            else if (books[i].getType() == tech) {
                technical++;
            }
        }

        cout << "\nПодсчет без switch:" << endl;
        cout << "Художественных книг: " << fiction << endl;
        cout << "Технических книг: " << technical << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        Library library;

        // п.А
        library.addBook(Book("Александр Пушкин",
            "Евгений Онегин", fict));

        library.addBook(Book("Лев Толстой",
            "Война и мир", fict));

        library.addBook(Book("Федор Достоевский",
            "Преступление и наказание", fict));

        library.addBook(Book("Брайан Керниган",
            "Язык программирования C", tech));

        library.addBook(Book("Бьярне Страуструп",
            "Язык программирования C++", tech));

        library.addBook(Book("Эндрю Таненбаум",
            "Современные операционные системы", tech));

        library.printBooks();

        // п.Б
        library.countWithSwitch();

        // п.В
        library.countWithoutSwitch();
    }
    catch (const invalid_argument& e) {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}
