
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
using namespace std;

// Book class
class Book {
private:
    string title;
    string author;

public:
    Book(string title, string author)
        : title(title), author(author) {}

    string getTitle() const {
        return title;
    }

    string getAuthor() const {
        return author;
    }

    void display() const {
        cout << title << " - " << author << endl;
    }
};

// Iterator Interface
class Iterator {
public:
    virtual bool hasNext() = 0;
    virtual Book next() = 0;
    virtual ~Iterator() = default;
};

// Aggregate Interface
class Aggregate {
public:
    virtual unique_ptr<Iterator> createIterator() = 0;
    virtual unique_ptr<Iterator> createReverseIterator() = 0;
    virtual ~Aggregate() = default;
};

// Forward Iterator
class BookIterator : public Iterator {
private:
    const vector<Book>& books;
    int index;

public:
    BookIterator(const vector<Book>& books)
        : books(books), index(0) {}

    bool hasNext() override {
        return index < books.size();
    }

    Book next() override {
        if (!hasNext()) {
            throw out_of_range("No more books available");
        }

        return books[index++];
    }
};

// Reverse Iterator
class ReverseBookIterator : public Iterator {
private:
    const vector<Book>& books;
    int index;

public:
    ReverseBookIterator(const vector<Book>& books)
        : books(books), index(static_cast<int>(books.size()) - 1) {}

    bool hasNext() override {
        return index >= 0;
    }

    Book next() override {
        if (!hasNext()) {
            throw out_of_range("No more books available");
        }

        return books[index--];
    }
};

// Concrete Aggregate
class BookCollection : public Aggregate {
private:
    vector<Book> books;

public:
    void addBook(const Book& book) {
        books.push_back(book);
    }

    unique_ptr<Iterator> createIterator() override {
        return make_unique<BookIterator>(books);
    }

    unique_ptr<Iterator> createReverseIterator() override {
        return make_unique<ReverseBookIterator>(books);
    }
};

// Main Function
int main() {

    BookCollection collection;

    collection.addBook(
        Book("Clean Code", "Robert Martin")
    );

    collection.addBook(
        Book("Effective Java", "Joshua Bloch")
    );

    collection.addBook(
        Book("Design Patterns", "Gang of Four")
    );

    collection.addBook(
        Book("Head First Design Patterns", "Eric Freeman")
    );

    // Forward Iterator
    cout << "Forward Traversal:\n";

    auto iterator1 = collection.createIterator();

    while (iterator1->hasNext()) {
        Book book = iterator1->next();
        book.display();
    }

    // Reverse Iterator
    cout << "\nReverse Traversal:\n";

    auto reverseIterator = collection.createReverseIterator();

    while (reverseIterator->hasNext()) {
        Book book = reverseIterator->next();
        book.display();
    }

    // Two Independent Iterators
    cout << "\nIndependent Iterator Demonstration:\n";

    auto iterator2 = collection.createIterator();
    auto iterator3 = collection.createIterator();

    cout << "Iterator 2: ";
    iterator2->next().display();

    cout << "Iterator 3: ";
    iterator3->next().display();

    cout << "Iterator 2: ";
    iterator2->next().display();

    cout << "Iterator 3: ";
    iterator3->next().display();

    return 0;
}
