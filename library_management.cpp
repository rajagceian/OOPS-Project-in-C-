#include <iostream>
#include <vector>
#include <chrono>
#include <ctime>
#include <iomanip> // for put_time
#include <sstream>

using namespace std;
struct Book
{
    string bookName;
    string Author;
    bool isAvail;
};
struct BorrowedBookInfo
{
    Book book;
    string borrowedDate;
};
struct Student
{
    string stdName;
    string stdReg;
    vector<BorrowedBookInfo> booksRecord;
};

struct DateTime
{
    string full; // e.g., "2025-08-07 13:10:00"
    string date; // e.g., "2025-08-07"
    string time; // e.g., "13:10:00"

    DateTime()
    {
        auto now = chrono::system_clock::now();
        time_t now_time = chrono::system_clock::to_time_t(now);
        tm *local_time = localtime(&now_time);

        stringstream ss_full, ss_date, ss_time;
        ss_full << put_time(local_time, "%Y-%m-%d %H:%M:%S");
        ss_date << put_time(local_time, "%Y-%m-%d");
        ss_time << put_time(local_time, "%H:%M:%S");

        full = ss_full.str();
        date = ss_date.str();
        time = ss_time.str();
    }
};

class Library
{
    vector<pair<Book, string>> books;
    vector<Student> students;

public:
    Library()
    {
        cout << "\n------------- Welcome To The Advanced Library System ------------------\n";
    }

    void addBook()
    {
        cout << "\n-------- Add a Book --------\n";
        int choice = 1;

        while (choice == 1)
        {
            Book book;

            cout << "Enter Book's Name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, book.bookName);

            cout << "Enter Author's Name: ";
            getline(cin, book.Author);

            book.isAvail = true;
            DateTime now;

            books.push_back({book, now.full});
            cout << "\n'" << book.bookName << "' is added successfully at " << now.full << endl;

            cout << "\n--- Add More Books ---\n";
            cout << "Yes - 1\nNo  - 0\nEnter Choice: ";
            cin >> choice;

        }
    }
    void borrowBooks()
    {
        cout << "\n--- Borrow the Books -----\n";

        string title;
        cout << "Enter Book's Name : ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, title);

        for (int i = 0; i < books.size(); i++)
        {
            if (title == books[i].first.bookName && books[i].first.isAvail)
            {
                Student std;
                cout << "Enter Students Details : \n";
                cout << "Name : ";
                getline(cin, std.stdName);
                cout << "Reg. no. : ";
                cin >> std.stdReg;
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                DateTime now;
                BorrowedBookInfo currBook;
                currBook.book = books[i].first;
                currBook.borrowedDate = now.full;
                std.booksRecord.push_back(currBook);

                students.push_back(std);

                cout << "\nBook : " << title << " is Borrowed Successfully at " << now.full << endl;
                // Mark the book as unavailable
                books[i].first.isAvail = false;
                return;
            }
        }
        cout << "\n" << title << " is not Available or not found!\n";
    }

    void returnBook()
    {
        cout << "\n--- Return a Book ---\n";
        string title;
        cout << "\nEnter Book's Name : ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, title);

        for (int i = 0; i < books.size(); i++)
        {
            if (title == books[i].first.bookName && books[i].first.isAvail == false)
            {
                books[i].first.isAvail = true;
                DateTime now;

                cout << "\nBook : " << title << " is returned Successfully at " << now.full << endl;
                return;
            }
        }
        cout << "\nBook is not Borrowed or not found!\n";
    }
    void displayBooks()
    {
        cout << "\n------ Currently available Books ------\n";
        bool found = false;
        for (const auto& bookPair : books) {
            if (bookPair.first.isAvail) {
                cout << bookPair.first.bookName << " by " << bookPair.first.Author << " added at " << bookPair.second << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "No books are currently available.\n";
        }
        cout << "---------------------------------------\n";
    }
};
int main()
{
    Library GCE_Gaya_Library;
    int choice;
    while(true){ // changed to an infinite loop that breaks on '0'
        cout<<"\n====================\n";
        cout << "To add a Book - Press 1\n";
        cout << "To Borrow a Book - Press 2\n";
        cout << "To return a Book - Press 3\n";
        cout << "To show all available Books - Press 4\n";
        cout << "Press 0 to exit \n";
        cout << "Choose a option : ";
        cin >> choice;

        if (choice == 1)
        {
            GCE_Gaya_Library.addBook();
        }
        else if (choice == 2)
        {
            GCE_Gaya_Library.borrowBooks();
        }
        else if (choice == 3)
        {
            GCE_Gaya_Library.returnBook();
        }
        else if (choice == 4)
        {
            GCE_Gaya_Library.displayBooks();
        }
        else if (choice == 0)
        {
            cout << "\nThank you......\n";
            break;
        }
        else {
            cout << "\nInvalid choice. Please try again.\n";
        }
    }
    return 0;
}