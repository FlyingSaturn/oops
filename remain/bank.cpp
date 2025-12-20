#include <iostream>
using namespace std;

class Bank
{
    int account;
    int pin;
    double balance;
public:
    Bank(int acc, int pin)
    {
        account = acc;
        this->pin = pin;
        balance = 0.0;
    }

    ~Bank()
    {
    }

    bool authenticate(int pin)
    {
        if (pin == this->pin)
            return true;
        return false;
    }

    void display()
    {
        cout << "Account number: " << account << "\nBalance: " << balance << "\n";
    }

    void withdrawal(double amt)
    {
        int p;
        cout << "PIN: ";
        cin >> p;
        if (!authenticate(p))
        {
            cout << "Wrong PIN entered, please try again.\n";
            return;
        }
        if (amt > balance)
        {
            cout << "Insufficient balance. Please enter a smaller amount and try again.\n";
            return;
        }
        balance -= amt;
        cout << "Balance amount withdrawn!\nRemaining balance: " << balance << "\n";
    }

    void deposit(double amt)
    {
        int p;
        cout << "PIN: ";
        cin >> p;
        if (!authenticate(p))
        {
            cout << "Wrong PIN entered, please try again.\n";
            return;
        }
        balance += amt;
        cout << "Balance amount deposited!\nRemaining balance: " << balance << "\n";
    }
};

int main()
{
    int a, p;
    cout << "==Initialization==\n";
    cout << "Account Number: ";
    cin >> a;
    cout << "Pin: ";
    cin >> p;
    Bank obj(a, p);
    int op = -1;
    cout << "==Transactions==\n";
    while (op != 0)
    {
        cout << "\n\nDeposit (1) or withdrawal(2) or Mini-statement(3) or Exit(0)? Option: ";
        cin >> op;
        if (op == 0)
            continue;
        if (op < 0 || op > 3)
        {
            cout << "Please enter a valid option.\n";
            continue;
        }
        double am;

        switch(op)
        {
            case 1:
            {
                cout << "Enter the amount: ";
                cin >> am;
                obj.deposit(am);
                break;
            }
            case 2:
            {
                cout << "Enter the amount: ";
                cin >> am;
                obj.withdrawal(am);
                break;
            }
            case 3:
            {
                obj.display();
                break;
            }
            default:
            {
                cout << "Invalid case, please try again.\n";
            }
        }
    }
    cout << "==Exit==\n";
}
