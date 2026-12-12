#include <iostream>
using namespace std;

const int SIZE = 11;

struct Entry
{
    int key;
    int status;
};

Entry table[SIZE];

// Search
int search(int key)
{
    int index;

    for(int i = 0; i < SIZE; i++)
    {
        index = (key % SIZE + i * i) % SIZE;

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
    // Prevent duplicates
    if(search(key) != -1)
    {
        cout << key << " already exists.\n";
        return;
    }

    int deletedIndex = -1;

    for(int i = 0; i < SIZE; i++)
    {
        int index = (key % SIZE + i * i) % SIZE;

        if(table[index].status == 2 &&
           deletedIndex == -1)
        {
            deletedIndex = index;
        }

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

    // If no never-used position exists,
    // reuse a deleted position.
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
}

int main()
{
    for(int i = 0; i < SIZE; i++)
    {
        table[i].status = 0;
        table[i].key = -1;
    }

    insert(22);
    insert(33);
    insert(44);
    insert(55);
    insert(66);
    insert(77);

    cout << "\nInitial Searches:\n";

    if(search(55) != -1)
        cout << "55 found.\n";
    else
        cout << "55 not found.\n";

    if(search(77) != -1)
        cout << "77 found.\n";
    else
        cout << "77 not found.\n";

    removeKey(33);

    if(search(66) != -1)
        cout << "66 found after deletion.\n";
    else
        cout << "66 not found.\n";

    insert(88);
    insert(55);

    removeKey(44);

    insert(99);

    display();

    return 0;
}
