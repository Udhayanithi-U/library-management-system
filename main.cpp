#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Book {
    int id;
    string title;
    string author;
    int totalCopies;
    int availableCopies;

public:
    Book() : id(0), totalCopies(0), availableCopies(0) {}

    Book(int id, string title, string author, int totalCopies, int availableCopies)
        : id(id), title(title), author(author), totalCopies(totalCopies), availableCopies(availableCopies) {}

    int getId() const {
        return id;
    }

    string getTitle() const {
        return title;
    }

    string getAuthor() const {
        return author;
    }

    int getTotalCopies() const {
        return totalCopies;
    }

    int getAvailableCopies() const {
        return availableCopies;
    }

    bool issueCopy() {
        if (availableCopies <= 0) {
            return false;
        }
        availableCopies--;
        return true;
    }

    void returnCopy() {
        if (availableCopies < totalCopies) {
            availableCopies++;
        }
    }

    string toFileLine() const {
        return to_string(id) + "|" + title + "|" + author + "|" + to_string(totalCopies) + "|" + to_string(availableCopies);
    }

    static Book fromFileLine(const string& line) {
        stringstream input(line);
        string idText;
        string title;
        string author;
        string totalText;
        string availableText;

        getline(input, idText, '|');
        getline(input, title, '|');
        getline(input, author, '|');
        getline(input, totalText, '|');
        getline(input, availableText, '|');

        return Book(stoi(idText), title, author, stoi(totalText), stoi(availableText));
    }
};

class Member {
    int id;
    string name;
    string phone;

public:
    Member() : id(0) {}

    Member(int id, string name, string phone) : id(id), name(name), phone(phone) {}

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    string getPhone() const {
        return phone;
    }

    string toFileLine() const {
        return to_string(id) + "|" + name + "|" + phone;
    }

    static Member fromFileLine(const string& line) {
        stringstream input(line);
        string idText;
        string name;
        string phone;

        getline(input, idText, '|');
        getline(input, name, '|');
        getline(input, phone, '|');

        return Member(stoi(idText), name, phone);
    }
};

class BorrowRecord {
    int bookId;
    int memberId;
    string issueDate;
    bool returned;

public:
    BorrowRecord() : bookId(0), memberId(0), returned(false) {}

    BorrowRecord(int bookId, int memberId, string issueDate, bool returned)
        : bookId(bookId), memberId(memberId), issueDate(issueDate), returned(returned) {}

    int getBookId() const {
        return bookId;
    }

    int getMemberId() const {
        return memberId;
    }

    string getIssueDate() const {
        return issueDate;
    }

    bool isReturned() const {
        return returned;
    }

    void markReturned() {
        returned = true;
    }

    string toFileLine() const {
        return to_string(bookId) + "|" + to_string(memberId) + "|" + issueDate + "|" + (returned ? "1" : "0");
    }

    static BorrowRecord fromFileLine(const string& line) {
        stringstream input(line);
        string bookText;
        string memberText;
        string issueDate;
        string returnedText;

        getline(input, bookText, '|');
        getline(input, memberText, '|');
        getline(input, issueDate, '|');
        getline(input, returnedText, '|');

        return BorrowRecord(stoi(bookText), stoi(memberText), issueDate, returnedText == "1");
    }
};

class Library {
    vector<Book> books;
    vector<Member> members;
    vector<BorrowRecord> records;
    const string booksFile = "books.dat";
    const string membersFile = "members.dat";
    const string recordsFile = "borrow_records.dat";

    static string lowerText(string text) {
        transform(text.begin(), text.end(), text.begin(), [](unsigned char character) {
            return static_cast<char>(tolower(character));
        });
        return text;
    }

    int findBookIndex(int id) const {
        for (int i = 0; i < static_cast<int>(books.size()); i++) {
            if (books[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

    int findMemberIndex(int id) const {
        for (int i = 0; i < static_cast<int>(members.size()); i++) {
            if (members[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

    int generateBookId() const {
        int highest = 1000;
        for (const Book& book : books) {
            highest = max(highest, book.getId());
        }
        return highest + 1;
    }

    int generateMemberId() const {
        int highest = 5000;
        for (const Member& member : members) {
            highest = max(highest, member.getId());
        }
        return highest + 1;
    }

public:
    Library() {
        loadBooks();
        loadMembers();
        loadRecords();
    }

    void loadBooks() {
        books.clear();
        ifstream file(booksFile);
        string line;

        while (getline(file, line)) {
            if (!line.empty()) {
                books.push_back(Book::fromFileLine(line));
            }
        }
    }

    void loadMembers() {
        members.clear();
        ifstream file(membersFile);
        string line;

        while (getline(file, line)) {
            if (!line.empty()) {
                members.push_back(Member::fromFileLine(line));
            }
        }
    }

    void loadRecords() {
        records.clear();
        ifstream file(recordsFile);
        string line;

        while (getline(file, line)) {
            if (!line.empty()) {
                records.push_back(BorrowRecord::fromFileLine(line));
            }
        }
    }

    void saveBooks() const {
        ofstream file(booksFile, ios::trunc);
        for (const Book& book : books) {
            file << book.toFileLine() << '\n';
        }
    }

    void saveMembers() const {
        ofstream file(membersFile, ios::trunc);
        for (const Member& member : members) {
            file << member.toFileLine() << '\n';
        }
    }

    void saveRecords() const {
        ofstream file(recordsFile, ios::trunc);
        for (const BorrowRecord& record : records) {
            file << record.toFileLine() << '\n';
        }
    }

    void addBook() {
        string title;
        string author;
        int copies;

        cout << "Book title: ";
        getline(cin, title);

        cout << "Author name: ";
        getline(cin, author);

        if (!readInt("Number of copies: ", copies) || title.empty() || author.empty() || copies <= 0) {
            cout << "Invalid book details\n";
            return;
        }

        int id = generateBookId();
        books.push_back(Book(id, title, author, copies, copies));
        saveBooks();

        cout << "Book added successfully\n";
        cout << "Book ID: " << id << '\n';
    }

    void addMember() {
        string name;
        string phone;

        cout << "Member name: ";
        getline(cin, name);

        cout << "Phone number: ";
        getline(cin, phone);

        if (name.empty() || phone.empty()) {
            cout << "Invalid member details\n";
            return;
        }

        int id = generateMemberId();
        members.push_back(Member(id, name, phone));
        saveMembers();

        cout << "Member added successfully\n";
        cout << "Member ID: " << id << '\n';
    }

    void issueBook() {
        int bookId;
        int memberId;
        string issueDate;

        if (!readInt("Book ID: ", bookId) || !readInt("Member ID: ", memberId)) {
            cout << "Invalid input\n";
            return;
        }

        int bookIndex = findBookIndex(bookId);
        int memberIndex = findMemberIndex(memberId);

        if (bookIndex == -1) {
            cout << "Book not found\n";
            return;
        }

        if (memberIndex == -1) {
            cout << "Member not found\n";
            return;
        }

        if (!books[bookIndex].issueCopy()) {
            cout << "Book is not available\n";
            return;
        }

        cout << "Issue date: ";
        getline(cin, issueDate);

        if (issueDate.empty()) {
            cout << "Invalid date\n";
            books[bookIndex].returnCopy();
            return;
        }

        records.push_back(BorrowRecord(bookId, memberId, issueDate, false));
        saveBooks();
        saveRecords();

        cout << "Book issued successfully\n";
    }

    void returnBook() {
        int bookId;
        int memberId;

        if (!readInt("Book ID: ", bookId) || !readInt("Member ID: ", memberId)) {
            cout << "Invalid input\n";
            return;
        }

        int bookIndex = findBookIndex(bookId);
        if (bookIndex == -1) {
            cout << "Book not found\n";
            return;
        }

        for (BorrowRecord& record : records) {
            if (record.getBookId() == bookId && record.getMemberId() == memberId && !record.isReturned()) {
                record.markReturned();
                books[bookIndex].returnCopy();
                saveBooks();
                saveRecords();
                cout << "Book returned successfully\n";
                return;
            }
        }

        cout << "Active issue record not found\n";
    }

    void searchBooks() const {
        string keyword;
        bool found = false;

        cout << "Search title or author: ";
        getline(cin, keyword);

        string query = lowerText(keyword);

        cout << left << setw(8) << "ID" << setw(30) << "Title" << setw(25) << "Author" << setw(10) << "Total" << "Available\n";

        for (const Book& book : books) {
            string title = lowerText(book.getTitle());
            string author = lowerText(book.getAuthor());

            if (title.find(query) != string::npos || author.find(query) != string::npos) {
                cout << left << setw(8) << book.getId()
                     << setw(30) << book.getTitle().substr(0, 29)
                     << setw(25) << book.getAuthor().substr(0, 24)
                     << setw(10) << book.getTotalCopies()
                     << book.getAvailableCopies() << '\n';
                found = true;
            }
        }

        if (!found) {
            cout << "No books found\n";
        }
    }

    void viewIssuedBooks() const {
        bool found = false;

        cout << left << setw(10) << "Book ID" << setw(12) << "Member ID" << setw(15) << "Issue Date" << "Status\n";

        for (const BorrowRecord& record : records) {
            cout << left << setw(10) << record.getBookId()
                 << setw(12) << record.getMemberId()
                 << setw(15) << record.getIssueDate()
                 << (record.isReturned() ? "Returned" : "Issued") << '\n';
            found = true;
        }

        if (!found) {
            cout << "No borrowing records found\n";
        }
    }

    static void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    static bool readInt(const string& message, int& value) {
        cout << message;
        if (!(cin >> value)) {
            clearInput();
            return false;
        }
        clearInput();
        return true;
    }
};

int main() {
    Library library;
    int choice;

    do {
        cout << "\nLibrary Management System\n";
        cout << "1. Add Book\n";
        cout << "2. Add Member\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search Book\n";
        cout << "6. View Borrowing Records\n";
        cout << "7. Exit\n";
        cout << "Choose option: ";

        if (!(cin >> choice)) {
            Library::clearInput();
            cout << "Invalid option\n";
            continue;
        }

        Library::clearInput();

        switch (choice) {
            case 1:
                library.addBook();
                break;
            case 2:
                library.addMember();
                break;
            case 3:
                library.issueBook();
                break;
            case 4:
                library.returnBook();
                break;
            case 5:
                library.searchBooks();
                break;
            case 6:
                library.viewIssuedBooks();
                break;
            case 7:
                cout << "Thank you\n";
                break;
            default:
                cout << "Invalid option\n";
        }
    } while (choice != 7);

    return 0;
}
