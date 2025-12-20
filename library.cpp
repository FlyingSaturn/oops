#include <iostream>
#include <string>
#include <limits>
using namespace std;

class LibraryItem
{
    public:
        string title, author;
        bool isBorrowed;
        virtual void displayDetails() = 0;
        virtual void borrowItem() = 0;
        virtual void returnItem() = 0;
};

class Book : public LibraryItem
{
    public:
        Book(string t, string a)
        {
            title = t;
            author = a;
            isBorrowed = false;
        }
        void displayDetails() override
        {
            cout << "==Book==\nTitle: " << title << "\nAuthor: " << author << "\nBorrowed: " << (isBorrowed ? "Yes" : "No") << "\n";
        }
        void borrowItem() override
        {
            if (isBorrowed == true)
            {
                cout << "BOOK not available, please borrow later.\n";
                return;
            }
            isBorrowed = true;
            cout << "BOOK Borrowed!\n";
        }
        void returnItem() override
        {
            if (isBorrowed == false)
            {
                cout << "BOOK hasn't been taken, please borrow it instead.\n";
				return;
            }
            isBorrowed = false;
            cout << "BOOK Reuturned!\n";
        }
};

class Magazine : public LibraryItem
{
    public: 
        Magazine(string t, string a)
        {
            title = t;
            author = a;
            isBorrowed = false;
        }
        void displayDetails() override
        {
            cout << "==Magazine==\nTitle: " << title << "\nPublisher: " << author << "\nBorrowed: " << (isBorrowed ? "Yes" : "No") << "\n";
        }
        void borrowItem() override
        {
            if (isBorrowed == true)
            {
                cout << "MAGAZINE not available, please borrow later.\n";
                return;
            }
            isBorrowed = true;
            cout << "MAGAZINE Borrowed!\n";
        }
        void returnItem() override
        {
            if (isBorrowed == false)
            {
                cout << "MAGAZINE hasn't been taken, please borrow it instead.\n";
				return;
            }
            isBorrowed = false;
            cout << "MAGAZINE returned!\n";
        }
};

int main()
{
    int n;
    cout << "Enter the number of items in library: ";
    cin >> n;
    LibraryItem* a[n];
    for (int i = 0; i < n; i++)
    {
        string t, auth; int bom;
        cout << "==Item " << (i + 1) << "==\n\n";
        do
        {
            cout << "Book(0) or Magazine(1): ";
            cin >> bom;
        } while (bom != 0 && bom != 1);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Title: ";
        getline(cin, t);
        cout << "Author/Publisher: ";
        getline(cin, auth);
        if (bom == 0)
            a[i] = new Book(t, auth);
        else if (bom == 1)
            a[i] = new Magazine(t, auth); 
    }
    while (true)
    {
        cout << "Details: ";
        for (int i = 0; i < n; i++)
        {
            cout << (i + 1) << ". ";
            a[i]->displayDetails();
        }
        int it;
        do
        {
            cout << "Which item? ";
            cin >> it;
        } while (it < 1 || it > n);
        it--;
        int op;
        do
        {
            cout << "Borrow(0) or Return(1)? ";
            cin >> op;
        } while (op != 0 && op != 1);
        if (op == 0)
            a[it]->borrowItem();
        if (op == 1)
            a[it]->returnItem();
    }      
}
