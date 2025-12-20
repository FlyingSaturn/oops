#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

struct Account
{
    string id;
    long long balance;
    
    Account(): id(""), balance(0) {}
    Account(string i, long long b): id(i), balance(b) {}
    
    void withdraw(long long amount)
    {
        if (balance < amount)
            cout << "Insufficient Funds\n";
        else
        {
            balance -= amount;
            display();
        }
    }
    
    void deposit(long long amount)
    {
        balance += amount;
        display();
    }
    
    void display()
    {
        cout << balance << "\n";
    }
};

bool compareAccounts(const Account &a, const Account &b)
{
    return a.id < b.id;
}

int main() 
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    
    vector<Account> accounts;
    for (int i = 0; i < n; i++)
    {
        string id1; 
        long long b1;
        cin >> id1 >> b1;
        Account tempAccount(id1, b1);
        accounts.push_back(tempAccount);
    }

    sort(accounts.begin(), accounts.end(), compareAccounts);

    int q;
    cin >> q;
    while(q--)
    {
        string searchId, type;
        long long amount;
        cin >> searchId >> type >> amount;

        int low = 0;
        int high = n - 1;
        int index = -1;

        while (low <= high)
        {
            int mid = low + (high - low) / 2;
            
            if (accounts[mid].id == searchId)
            {
                index = mid;
                break;
            }
            else if (accounts[mid].id < searchId)
            {
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }

        if (index != -1)
        {
            if (amount <= 0)
            {
                cout << "Invalid Amount\n";
            }
            else if (type == "Deposit")
            {
                accounts[index].deposit(amount);
            }
            else if (type == "Withdraw")
            {
                accounts[index].withdraw(amount);
            }
        }
        else
        {
            cout << "Account Does Not Exist\n";
        }
    }
    return 0;
}
