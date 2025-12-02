#include <iostream>
using namespace std;

template<class T>
class Queue
{
    const int max = 5;
    T* arr = new T[max];
    int front, rear;

public:
    Queue()
    {
        front = -1;
        rear = -1;
    }

    ~Queue()
    {
        delete[] arr;
    }

    void insert(T x)
    {
        if (rear == max - 1)
        {
            cout << "Queue overflow\n";
            return;
        }

        if (front == -1) front = 0;

        arr[++rear] = x;
        cout << x << " inserted.\n";
    }

    void del()
    {
        if (front == -1)
        {
            cout << "Queue underflow\n";
            return;
        }

        T ab = arr[front++];

        if (front > rear)
        {
            front = -1;
            rear = -1;
        }

        cout << ab << " deleted from queue.\n";
    }

    void display()
    {
        if (front == -1)
        {
            cout << "Empty queue.\n";
            return;
        }

        cout << "Elements in queue:\n";
        for (int i = front; i <= rear; i++)
            cout << arr[i] << " ";
        cout << "\n";
    }
};

int main()
{
    Queue<int> q1;

    q1.insert(10);
    q1.insert(20);
    q1.insert(30);
    q1.display();

    // 3. Delete some
    q1.del();
    q1.display();

    Queue<float> q2;

    q2.insert(61.0f);
    q2.insert(.67f);
    q2.del();
    q2.display();

    Queue<char> q3;

    // 4. Test Overflow (Since max = 5)
    q3.insert('a');
    q3.insert('b');
    q3.insert('c'); // Should fit
    q3.insert('d'); // Should OVERFLOW here because it's a linear queue
    q3.display();

    return 0;
}
