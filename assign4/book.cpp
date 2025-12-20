#include <iostream>
using namespace std;

class Book
{
	string *title, *author;
	float price;
	public:
	Book (string t, string a, float p)
	{
 		title = new string(t);
		author = new string(a);
		price = p;		
	}
	~Book()
	{
	}
	void display()
	{
		cout << "Title: " << *title << "\nAuthor: " << *author << "\nPrice: " << price << "\n";		
	}
};

int main()
{
	string t, a;
	float p;
	cout << "Title: ";
	cin >> t;	
	cout << "Author: ";
	cin >> a;	
	cout << "Price: ";	
	cin >> p;
	Book* obj = new Book(t, a, p);
        obj->display();
}
