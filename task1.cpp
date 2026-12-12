#include <iostream>
#include <string>
using namespace std;

struct Node
{
    int appNo;
    string name;
    Node* next;
};

Node* table[10];

// Insert application
void insert(int appNo, string name)
{
    int index = appNo % 10;

    Node* temp = table[index];

    // Check duplicate
    while(temp != NULL)
    {
        if(temp->appNo == appNo)
        {
            cout << "Duplicate application number!\n";
            return;
        }
        temp = temp->next;
    }

    Node* newNode = new Node;
    newNode->appNo = appNo;
    newNode->name = name;
    newNode->next = NULL;

    // Insert at end of chain
    if(table[index] == NULL)
    {
        table[index] = newNode;
    }
    else
    {
        temp = table[index];

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    cout << "Inserted: " << appNo << endl;
}

// Search application
void search(int appNo)
{
    int index = appNo % 10;

    Node* temp = table[index];

    while(temp != NULL)
    {
        if(temp->appNo == appNo)
        {
            cout << "Found: " << temp->appNo << " - " << temp->name << endl;
            return;
        }

        temp = temp->next;
    }

    cout << appNo << " not found.\n";
}

// Delete application
void removeApp(int appNo)
{
    int index = appNo % 10;

    Node* temp = table[index];
    Node* prev = NULL;

    while(temp != NULL)
    {
        if(temp->appNo == appNo)
        {
            // First node
            if(prev == NULL)
                table[index] = temp->next;

            // Middle or last node
            else
                prev->next = temp->next;

            delete temp;

            cout << appNo << " deleted.\n";
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << appNo << " not found for deletion.\n";
}

// Display hash table
void display()
{
    cout << "\nHASH TABLE\n";

    for(int i = 0; i < 10; i++)
    {
        cout << i << " : ";

        Node* temp = table[i];

        if(temp == NULL)
            cout << "EMPTY";

        while(temp != NULL)
        {
            cout << "[" << temp->appNo << ", " << temp->name << "] -> ";

            temp = temp->next;
        }

        cout << "NULL\n";
    }
}

int main()
{
    for(int i = 0; i < 10; i++)
        table[i] = NULL;

    insert(27, "Ali");
    insert(37, "Sara");
    insert(17, "Ahmed");
    insert(42, "Hina");
    insert(52, "Zain");
    insert(62, "Ayesha");
    insert(34, "Usman");
    insert(44, "Fatima");
    insert(54, "Hamza");
    insert(24, "Maryam");

    cout << "\nInitial Searches:\n";
    search(62);
    search(72);

    removeApp(27);
    removeApp(54);

    insert(47, "Daniyal");

    cout << "\nFinal Searches:\n";
    search(37);
    search(54);
    search(47);

    display();

    return 0;
}
