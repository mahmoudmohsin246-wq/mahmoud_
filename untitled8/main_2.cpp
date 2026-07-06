#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <ctime>
using namespace std;

class Book {
private:
    int id;
    string title, author;
    int totalPages;
public:
    Book(int _id, string _title, string _author, int _pages)
        : id(_id), title(_title), author(_author), totalPages(_pages) {}

    int GetId() const { return id; }
    string GetTitle() const { return title; }
    string GetAuthor() const { return author; }
    int GetPages() const { return totalPages; }

    void Print() const {
        cout << "Book[" << id << "] " << title << " by " << author
             << " (" << totalPages << " pages)\n";
    }
};

class User {
protected:
    int id;
    string username, password, role;
public:
    User(int _id, string _uname, string _pass, string _role)
        : id(_id), username(_uname), password(_pass), role(_role) {}

    string GetRole() const { return role; }
    string GetUsername() const { return username; }
    bool CheckPassword(const string& pass) const { return password == pass; }
    int GetId() const { return id; }

    virtual void PrintProfile() const {
        cout << "User[" << id << "] " << username << " (" << role << ")\n";
    }
};

class Session {
private:
    int bookId;
    int currentPage;
    string lastReadDate;
public:
    Session(int _bookId) : bookId(_bookId), currentPage(1) {
        time_t now = time(0);
        lastReadDate = ctime(&now);
    }
    void NextPage() { currentPage++; }
    void PrevPage() { if(currentPage > 1) currentPage--; }
    void StopReading() { cout << "Stopped reading book " << bookId << "\n"; }
    void PrintSession() const {
        cout << "Book ID: " << bookId << " Current Page: " << currentPage
             << " Last Read: " << lastReadDate;
    }
};

class Customer : public User {
private:
    vector<Session> sessions;
public:
    Customer(int _id, string _uname, string _pass)
        : User(_id, _uname, _pass, "Customer") {}

    void StartSession(int bookId) {
        sessions.push_back(Session(bookId));
    }
    void ShowSessions() const {
        if(sessions.empty()) cout << "No sessions yet\n";
        for (auto& s : sessions) s.PrintSession();
    }
};

class Admin : public User {
public:
    Admin(int _id, string _uname, string _pass)
        : User(_id, _uname, _pass, "Admin") {}
};

class SystemManager {
private:
    vector<Book> books;
    vector<User*> users;
public:
    void AddBook(const Book& book) { books.push_back(book); }
    void ListBooks() const {
        for (auto& b : books) b.Print();
    }
    void AddUser(User* user) { users.push_back(user); }
    User* Login(const string& uname, const string& pass) {
        for(auto* u : users) {
            if(u->GetUsername() == uname && u->CheckPassword(pass))
                return u;
        }
        return nullptr;
    }
};

int main() {
    SystemManager sys;
    Admin* admin = new Admin(1, "admin", "123");
    Customer* cust = new Customer(2, "mahmoud", "abc");

    sys.AddUser(admin);
    sys.AddUser(cust);

    sys.AddBook(Book(1, "C++ Basics", "Bjarne", 200));
    sys.AddBook(Book(2, "OOP Design", "Grady Booch", 150));

    cout << "System Books:\n";
    sys.ListBooks();

    cout << "\nCustomer starts reading:\n";
    cust->StartSession(1);
    cust->ShowSessions();

    return 0;
}
