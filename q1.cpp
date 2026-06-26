#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 100;

class LibraryItem
{
private:
    string title;
    string author;
    string dueDate;

public:
    LibraryItem(string t, string a, string d)
    {
        title = t;
        author = a;
        dueDate = d;
    }

    virtual ~LibraryItem() {}

    // Getters
    string getTitle() const
    {
        return title;
    }

    string getAuthor() const
    {
        return author;
    }

    string getDueDate() const
    {
        return dueDate;
    }

    // Setters
    void setTitle(string t)
    {
        title = t;
    }

    void setAuthor(string a)
    {
        author = a;
    }

    void setDueDate(string d)
    {
        dueDate = d;
    }

    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() const = 0;
};


class Book : public LibraryItem
{
private:
    string isbn;
    bool issued;

public:
    Book(string t, string a, string d, string i)
        : LibraryItem(t, a, d)
    {
        isbn = i;
        issued = false;
    }

    void checkOut() override
    {
        if (issued)
            cout << "Book already issued.\n";
        else
        {
            issued = true;
            cout << "Book checked out successfully.\n";
        }
    }

    void returnItem() override
    {
        if (!issued)
            cout << "Book was not issued.\n";
        else
        {
            issued = false;
            cout << "Book returned successfully.\n";
        }
    }

    void displayDetails() const override
    {
        cout << "\nBook\n";
        cout << "Title : " << getTitle() << endl;
        cout << "Author : " << getAuthor() << endl;
        cout << "Due Date : " << getDueDate() << endl;
        cout << "ISBN : " << isbn << endl;
    }
};


class DVD : public LibraryItem
{
private:
    int duration;
    bool issued;

public:
    DVD(string t, string a, string d, int dur)
        : LibraryItem(t, a, d)
    {
        duration = dur;
        issued = false;
    }

    void checkOut() override
    {
        if (issued)
            cout << "DVD already issued.\n";
        else
        {
            issued = true;
            cout << "DVD checked out successfully.\n";
        }
    }

    void returnItem() override
    {
        if (!issued)
            cout << "DVD was not issued.\n";
        else
        {
            issued = false;
            cout << "DVD returned successfully.\n";
        }
    }

    void displayDetails() const override
    {
        cout << "\nDVD\n";
        cout << "Title : " << getTitle() << endl;
        cout << "Author : " << getAuthor() << endl;
        cout << "Due Date : " << getDueDate() << endl;
        cout << "Duration : " << duration << " mins\n";
    }
};

class Magazine : public LibraryItem
{
private:
    int issueNumber;
    bool issued;

public:
    Magazine(string t, string a, string d, int issue)
        : LibraryItem(t, a, d)
    {
        issueNumber = issue;
        issued = false;
    }

    void checkOut() override
    {
        if (issued)
            cout << "Magazine already issued.\n";
        else
        {
            issued = true;
            cout << "Magazine checked out successfully.\n";
        }
    }

    void returnItem() override
    {
        if (!issued)
            cout << "Magazine was not issued.\n";
        else
        {
            issued = false;
            cout << "Magazine returned successfully.\n";
        }
    }

    void displayDetails() const override
    {
        cout << "\nMagazine\n";
        cout << "Title : " << getTitle() << endl;
        cout << "Author : " << getAuthor() << endl;
        cout << "Due Date : " << getDueDate() << endl;
        cout << "Issue Number : " << issueNumber << endl;
    }
};     

int main()
{
    LibraryItem *library[MAX_ITEMS];

    int count = 0;
    int choice;

    do
    {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Add DVD\n";
        cout << "3. Add Magazine\n";
        cout << "4. Display Items\n";
        cout << "5. Search Item\n";
        cout << "6. Check Out Item\n";
        cout << "7. Return Item\n";
        cout << "8. Exit\n";
        cout << "Enter choice : ";
        cin >> choice;

        try
        {
            switch (choice)
            {
            case 1:
            {
                string title, author, dueDate, isbn;

                cin.ignore();

                cout << "Title : ";
                getline(cin, title);

                cout << "Author : ";
                getline(cin, author);

                cout << "Due Date : ";
                getline(cin, dueDate);

                cout << "ISBN : ";
                getline(cin, isbn);

                if (isbn.empty())
                    throw "Invalid ISBN.";

                library[count++] = new Book(title, author, dueDate, isbn);

                cout << "Book Added.\n";
                break;
            }

            case 2:
            {
                string title, author, dueDate;
                int duration;

                cin.ignore();

                cout << "Title : ";
                getline(cin, title);

                cout << "Author : ";
                getline(cin, author);

                cout << "Due Date : ";
                getline(cin, dueDate);

                cout << "Duration : ";
                cin >> duration;

                if (duration <= 0)
                    throw "Invalid Duration.";

                library[count++] = new DVD(title, author, dueDate, duration);

                cout << "DVD Added.\n";
                break;
            }

            case 3:
            {
                string title, author, dueDate;
                int issue;

                cin.ignore();

                cout << "Title : ";
                getline(cin, title);

                cout << "Author : ";
                getline(cin, author);

                cout << "Due Date : ";
                getline(cin, dueDate);

                cout << "Issue Number : ";
                cin >> issue;

                if (issue <= 0)
                    throw "Invalid Issue Number.";

                library[count++] = new Magazine(title, author, dueDate, issue);

                cout << "Magazine Added.\n";
                break;
            }

            case 4:
            {
                if (count == 0)
                {
                    cout << "No Items Found.\n";
                    break;
                }

                for (int i = 0; i < count; i++)
                {
                    cout << "\nIndex : " << i << endl;
                    library[i]->displayDetails();
                }
                break;
            }

            case 5:
            {
                string name;

                cin.ignore();

                cout << "Enter Title : ";
                getline(cin, name);

                bool found = false;

                for (int i = 0; i < count; i++)
                {
                    if (library[i]->getTitle() == name)
                    {
                        library[i]->displayDetails();
                        found = true;
                    }
                }

                if (!found)
                    cout << "Item Not Found.\n";

                break;
            }

            case 6:
            {
                int index;

                cout << "Enter Index : ";
                cin >> index;

                if (index < 0 || index >= count)
                    throw "Invalid Index.";

                library[index]->checkOut();

                break;
            }

            case 7:
            {
                int index;

                cout << "Enter Index : ";
                cin >> index;

                if (index < 0 || index >= count)
                    throw "Invalid Index.";

                library[index]->returnItem();

                break;
            }

            case 8:
            {
                cout << "Thank You!\n";
                break;
            }

            default:
                cout << "Invalid Choice.\n";
            }
        }
        catch (const char *msg)
        {
            cout << "Exception : " << msg << endl;
        }
    } while (choice != 8);

    for (int i = 0; i < count; i++)
    {
        delete library[i];
    }

    return 0;
}