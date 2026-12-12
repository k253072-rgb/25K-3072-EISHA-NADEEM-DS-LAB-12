#include <iostream>
using namespace std;

const int SIZE = 13;

struct Entry
{
    int key;
    int status;
};

Entry table[SIZE];

int collisions = 0;

int h1(int key)
{
    return key % SIZE;
}

int h2(int key)
{
    return 7 - (key % 7);
}

// Search
int search(int key)
{
    for(int i = 0; i < SIZE; i++)
    {
        int index = (h1(key) + i * h2(key)) % SIZE;

        if(table[index].status == 0)
            return -1;

        if(table[index].status == 1 &&
           table[index].key == key)
            return index;
    }

    return -1;
}

// Insert
void insert(int key)
{
    if(search(key) != -1)
    {
        cout << key << " already exists.\n";
        return;
    }

    int deletedIndex = -1;

    for(int i = 0; i < SIZE; i++)
    {
        int index = (h1(key) + i * h2(key)) % SIZE;

        // Collision with occupied position
        if(table[index].status == 1)
        {
            collisions++;
        }

        // Remember deleted position
        if(table[index].status == 2 &&
           deletedIndex == -1)
        {
            deletedIndex = index;
        }

        // Empty position
        if(table[index].status == 0)
        {
            if(deletedIndex != -1)
                index = deletedIndex;

            table[index].key = key;
            table[index].status = 1;

            cout << key << " inserted at index " << index << endl;

            return;
        }
    }

    // Reuse deleted position if available
    if(deletedIndex != -1)
    {
        table[deletedIndex].key = key;
        table[deletedIndex].status = 1;

        cout << key << " inserted at index " << deletedIndex << endl;

        return;
    }

    cout << "Hash table full. Cannot insert " << key << endl;
}

// Delete
void removeKey(int key)
{
    int index = search(key);

    if(index == -1)
    {
        cout << key << " not found.\n";
        return;
    }

    table[index].status = 2;

    cout << key << " deleted.\n";
}

// Display
void display()
{
    cout << "\nFINAL HASH TABLE\n";

    for(int i = 0; i < SIZE; i++)
    {
        cout << i << " : ";

        if(table[i].status == 0)
            cout << "NEVER USED";

        else if(table[i].status == 2)
            cout << "DELETED";

        else
            cout << table[i].key;

        cout << endl;
    }

    cout << "\nTotal Collisions: " << collisions << endl;
}

int main()
{
    for(int i = 0; i < SIZE; i++)
    {
        table[i].status = 0;
        table[i].key = -1;
    }

    insert(18);
    insert(31);
    insert(44);
    insert(57);
    insert(70);
    insert(83);
    insert(96);
    insert(109);

    cout << "\nInitial Searches:\n";

    if(search(83) != -1)
        cout << "83 found.\n";
    else
        cout << "83 not found.\n";

    if(search(120) != -1)
        cout << "120 found.\n";
    else
        cout << "120 not found.\n";

    removeKey(44);

    insert(135);

    cout << "\nSearch after insertion:\n";

    if(search(135) != -1)
        cout << "135 found.\n";
    else
        cout << "135 not found.\n";

    if(search(44) != -1)
        cout << "44 found.\n";
    else
        cout << "44 not found.\n";

    insert(148);
    insert(83);

    removeKey(57);

    display();

    return 0;
}
