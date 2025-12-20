#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class Library; 

class Book {
protected:
    string title;

private:
    string author;
    float price;

public:
    Book(string t, string a, float p) : title(t), author(a), price(p) {
        cout << "Constructor: Book '" << title << "' created." << endl;
    }

    virtual ~Book() {
        cout << "Destructor: Book '" << title << "' destroyed." << endl;
    }

    virtual void display() const {
        cout << "--- Book Details ---" << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Price: $" << fixed << setprecision(2) << price << endl;
    }

    string getTitle() const {
        return title;
    }

    float getPrice() const {
        return price;
    }

    friend void comparePrice(const Book& b1, const Book& b2);

    friend class Library;
};

class EBook : public Book {
private:
    float fileSize; 

public:
    EBook(string t, string a, float p, float fs)
        : Book(t, a, p), fileSize(fs) {
        cout << "Constructor: EBook '" << title << "' created." << endl;
    }

    virtual ~EBook() {
        cout << "Destructor: EBook \'" << title << "\' destroyed." << endl;
    }

    virtual void display() const override {
        Book::display();
        cout << "File Size: " << fileSize << " MB" << endl;
    }
};

class Library {
private:
    Book** books; 
    int capacity;
    int bookCount;

public:
    Library(int cap) : capacity(cap), bookCount(0) {
        books = new Book*[capacity];
        cout << "Library created with capacity " << capacity << "." << endl;
    }

    ~Library() {
        cout << "\nDestroying Library..." << endl;
        for (int i = 0; i < bookCount; ++i) {
            delete books[i]; 
        }
        delete[] books;
        cout << "Library destroyed." << endl;
    }

    void addBook(Book* book) {
        if (bookCount < capacity) {
            books[bookCount++] = book;
            cout << "Added '" << book->getTitle() << "' to library." << endl;
        } else {
            cout << "Library is full. Could not add '" << book->getTitle() << "'." << endl;
            delete book;
        }
    }

    void polymorphicDisplay() const {
        cout << "\n--- Library (Polymorphic Display) ---" << endl;
        if (bookCount == 0) {
            cout << "Library is empty." << endl;
            return;
        }
        for (int i = 0; i < bookCount; ++i) {
            books[i]->display(); 
            cout << endl;
        }
    }

    void friendAccessDisplay() const {
        cout << "\n--- Library (Friend Class Access Display) ---" << endl;
        if (bookCount == 0) {
            cout << "Library is empty." << endl;
            return;
        }
        for (int i = 0; i < bookCount; ++i) {
            cout << "Slot " << i << ": '" << books[i]->title << "'"
                 << " by " << books[i]->author 
                 << " ($" << fixed << setprecision(2) << books[i]->price << ")" 
                 << endl;
        }
    }

    int getBookCount() const {
        return bookCount;
    }

    Book* getBook(int index) const {
        if (index < 0 || index >= bookCount) {
            return nullptr;
        }
        return books[index];
    }
};

void comparePrice(const Book& b1, const Book& b2) {
    cout << "\n--- Price Comparison ---" << endl;
    cout << "Comparing '" << b1.title << "' ($" << b1.price << ")"
         << " vs. '" << b2.title << "' ($" << b2.price << ")" << endl;

    if (b1.price > b2.price) {
        cout << "'" << b1.title << "' is more expensive." << endl;
    } else if (b2.price > b1.price) {
        cout << "'" << b2.title << "' is more expensive." << endl;
    } else {
        cout << "Both books have the same price." << endl;
    }
}

void getValidatedString(string& str, const string& prompt) {
    cout << prompt;
    getline(cin, str);
    while (str.empty()) {
        cout << "Input cannot be empty. " << prompt;
        getline(cin, str);
    }
}

float getValidatedFloat(const string& prompt) {
    float val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= 0) {
            cin.ignore(1000, '\n'); 
            return val;
        } else {
            cout << "Invalid input. Please enter a positive number." << endl;
            cin.clear(); 
            cin.ignore(1000, '\n'); 
        }
    }
}

int getValidatedInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            cin.ignore(1000, '\n'); 
            return val;
        } else {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

int main() {
    Library myLibrary(10); 
    int choice = 0;

    do {
        cout << "\n========== Book Manager Menu ==========" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Add EBook" << endl;
        cout << "3. Display All Books (Polymorphic)" << endl;
        cout << "4. Display All Books (Friend Access)" << endl;
        cout << "5. Compare Prices of Two Books" << endl;
        cout << "6. Exit" << endl;
        cout << "=======================================" << endl;
        
        choice = getValidatedInt("Enter your choice: ");

        switch (choice) {
            case 1: { 
                cout << "\n--- Add New Book ---" << endl;
                string title, author;
                float price;
                
                getValidatedString(title, "Enter title: ");
                getValidatedString(author, "Enter author: ");
                price = getValidatedFloat("Enter price: $");

                myLibrary.addBook(new Book(title, author, price));
                break;
            }
            case 2: { 
                cout << "\n--- Add New EBook ---" << endl;
                string title, author;
                float price, fileSize;
                
                getValidatedString(title, "Enter title: ");
                getValidatedString(author, "Enter author: ");
                price = getValidatedFloat("Enter price: $");
                fileSize = getValidatedFloat("Enter file size (MB): ");

                myLibrary.addBook(new EBook(title, author, price, fileSize));
                break;
            }
            case 3: { 
                myLibrary.polymorphicDisplay();
                break;
            }
            case 4: { 
                myLibrary.friendAccessDisplay();
                break;
            }
            case 5: { 
                if (myLibrary.getBookCount() < 2) {
                    cout << "\nYou need at least two books to compare." << endl;
                    break;
                }
                
                myLibrary.friendAccessDisplay(); 
                cout << "Enter the slots of the two books to compare." << endl;
                
                int index1 = getValidatedInt("Enter first book slot: ");
                int index2 = getValidatedInt("Enter second book slot: ");

                Book* book1 = myLibrary.getBook(index1);
                Book* book2 = myLibrary.getBook(index2);

                if (book1 && book2) {
                    comparePrice(*book1, *book2); 
                } else {
                    cout << "One or both book slots are invalid." << endl;
                }
                break;
            }
            case 6: { 
                cout << "Exiting program." << endl;
                break;
            }
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);

    return 0;
}
