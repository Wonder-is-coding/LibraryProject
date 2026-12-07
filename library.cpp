#include "library.h"
#include "book.h"
#include "movie.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>

using namespace std;

Library::Library() {}

Library::~Library() { clear(); }

void Library::clear() {
for (Media* item : catalog) delete item;
    for (Member* member : members) delete member;
catalog.clear();
    members.clear();
}

Media* Library::findMedia(const string& itemId) const {
    for (Media* item : catalog)
        if (item != nullptr && item->getItemId() == itemId) return item;
    return nullptr;
}

Member* Library::findMember(const string& memberId) const {
for (Member* member : members)
    if (member != nullptr && member->getMemberId() == memberId) return member;
    return nullptr;
}

void Library::addBook() {
    string title, id, author, genre;
int pages;

    cout << "Book title: ";
    getline(cin >> ws, title);
cout << "Unique item ID: ";
    getline(cin, id);

    if (findMedia(id)) {
cout << "That item ID already exists.\n";
        return;
    }

    cout << "Author: ";
    getline(cin, author);
cout << "Genre: ";
    getline(cin, genre);
    cout << "Page count: ";
    if (!(cin >> pages) || pages <= 0) {
        cout << "Invalid page count.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

catalog.push_back(new Book(title, id, author, genre, pages));
    cout << "Book added successfully.\n";
}

void Library::addMovie() {
string title, id, director, genre;
    int runtime;

    cout << "Movie title: ";
    getline(cin >> ws, title);
    cout << "Unique item ID: ";
    getline(cin, id);

if (findMedia(id)) {
        cout << "That item ID already exists.\n";
        return;
    }

    cout << "Director: ";
    getline(cin, director);
    cout << "Genre: ";
    getline(cin, genre);
cout << "Runtime in minutes: ";
    if (!(cin >> runtime) || runtime <= 0) {
        cout << "Invalid runtime.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    catalog.push_back(new Movie(title, id, director, genre, runtime));
cout << "Movie added successfully.\n";
}

void Library::registerMember() {
    string name, id;
    cout << "Member name: ";
    getline(cin >> ws, name);
cout << "Unique member ID: ";
    getline(cin, id);

    if (findMember(id)) {
        cout << "That member ID already exists.\n";
        return;
    }

members.push_back(new Member(name, id));
    cout << "Member registered successfully.\n";
}

void Library::viewCatalog() const {
    if (catalog.empty()) {
        cout << "The catalog is empty.\n";
        return;
    }

    for (const Media* item : catalog) item->display();
}

void Library::viewByType(const string& type) const {
bool found = false;
    for (const Media* item : catalog) {
        if (item->getType() == type) {
            item->display();
            found = true;
        }
    }
    if (!found) cout << "No " << type << " items found.\n";
}

void Library::searchByTitle(const string& title) const {
    bool found = false;
    for (const Media* item : catalog) {
        if (item->getTitle() == title) {
            item->display();
            found = true;
        }
    }
if (!found) cout << "No item found with that title.\n";
}

void Library::checkOutMedia(const string& memberId, const string& itemId) {
    Member* member = findMember(memberId);
    if (!member) {
        cout << "Member not found.\n";
        return;
    }

    Media* item = findMedia(itemId);
    if (!item) {
        cout << "Item not found.\n";
        return;
    }

    if (item->getIsCheckedOut()) {
        cout << "Item is unavailable.\n";
        return;
    }

    if (member->checkOutItem(item))
        cout << "Item successfully checked out. It is due in 14 days.\n";
    else
        cout << "Checkout could not be completed.\n";
}

void Library::returnMedia(const string& memberId, const string& itemId) {
Member* member = findMember(memberId);
    if (!member) {
        cout << "Member not found.\n";
        return;
    }

    Media* item = member->findBorrowedItem(itemId);
    if (!item) {
        cout << "Item was not borrowed by this member.\n";
        return;
    }

    double fee = item->calculateLateFee();
    if (fee > 0) {
        member->addFine(fee);
        cout << "Item was overdue. Late fee: $" << fixed
             << setprecision(2) << fee << '\n';
    }

    member->returnItem(itemId);
item->setIsCheckedOut(false);
    item->setDueDate(0);

    cout << "Item successfully returned.\n"
         << "Outstanding fines: $" << fixed << setprecision(2)
         << member->getOutstandingFines() << '\n';
}

void Library::removeMedia(const string& itemId) {
    for (auto it = catalog.begin(); it != catalog.end(); ++it) {
        if ((*it)->getItemId() == itemId) {
            if ((*it)->getIsCheckedOut()) {
                cout << "Cannot remove an item while it is checked out.\n";
                return;
            }
            delete *it;
            catalog.erase(it);
            cout << "Media removed successfully.\n";
            return;
        }
    }
    cout << "Item not found.\n";
}

void Library::saveToFile(ofstream& output) const {
    output << catalog.size() << '\n';

    for (const Media* item : catalog) {
        if (const Book* book = dynamic_cast<const Book*>(item)) {
            output << "BOOK " << quoted(book->getTitle()) << ' '
                   << quoted(book->getItemId()) << ' '
                   << book->getTimesCheckedOut() << ' '
                   << book->getIsCheckedOut() << ' '
                   << book->getDueDate() << ' '
                   << quoted(book->getAuthor()) << ' '
                   << quoted(book->getGenre()) << ' '
                   << book->getPageCount() << '\n';
        } else if (const Movie* movie = dynamic_cast<const Movie*>(item)) {
            output << "MOVIE " << quoted(movie->getTitle()) << ' '
                   << quoted(movie->getItemId()) << ' '
                   << movie->getTimesCheckedOut() << ' '
                   << movie->getIsCheckedOut() << ' '
                   << movie->getDueDate() << ' '
                   << quoted(movie->getDirector()) << ' '
                   << quoted(movie->getGenre()) << ' '
                   << movie->getRuntime() << '\n';
        }
    }

    output << members.size() << '\n';
    for (const Member* member : members) {
        output << "MEMBER " << quoted(member->getName()) << ' '
               << quoted(member->getMemberId()) << ' '
               << member->getOutstandingFines() << ' '
               << member->getBorrowedItems().size();

        for (const Media* item : member->getBorrowedItems())
            output << ' ' << quoted(item->getItemId());

        output << '\n';
    }
}

void Library::loadFromFile(ifstream& input) {
    if (!input) {
        cout << "Could not open the data file.\n";
        return;
    }

    clear();

    size_t mediaCount;
    if (!(input >> mediaCount)) return;

    for (size_t i = 0; i < mediaCount; ++i) {
        string kind, title, id, extra1, genre;
        int checkedOutCount;
        bool checkedOut;
        time_t due;

        input >> kind >> quoted(title) >> quoted(id)
              >> checkedOutCount >> checkedOut >> due;

        if (kind == "BOOK") {
            int pages;
            input >> quoted(extra1) >> quoted(genre) >> pages;
            Book* book = new Book(title, id, extra1, genre, pages);
            book->setTimesCheckedOut(checkedOutCount);
            book->setIsCheckedOut(checkedOut);
            book->setDueDate(due);
            catalog.push_back(book);
        } else if (kind == "MOVIE") {
            int runtime;
            input >> quoted(extra1) >> quoted(genre) >> runtime;
            Movie* movie = new Movie(title, id, extra1, genre, runtime);
            movie->setTimesCheckedOut(checkedOutCount);
            movie->setIsCheckedOut(checkedOut);
            movie->setDueDate(due);
            catalog.push_back(movie);
        } else {
            string discard;
            getline(input, discard);
        }
    }

    size_t memberCount;
    if (!(input >> memberCount)) return;

    for (size_t i = 0; i < memberCount; ++i) {
        string marker, name, id;
        double fines;
        size_t borrowedCount;

        input >> marker >> quoted(name) >> quoted(id)
              >> fines >> borrowedCount;

        Member* member = new Member(name, id);
        member->setOutstandingFines(fines);

        for (size_t j = 0; j < borrowedCount; ++j) {
            string borrowedId;
            input >> quoted(borrowedId);
            Media* item = findMedia(borrowedId);
            if (item) {
                member->restoreBorrowedItem(item);
            }
        }
        members.push_back(member);
    }
}

void Library::saveToFile(const string& filename) const {
    ofstream output(filename);
    if (!output) {
        cout << "Could not save data to file.\n";
        return;
    }
    saveToFile(output);
}

void Library::loadFromFile(const string& filename) {
    ifstream input(filename);
    if (!input) return;
    loadFromFile(input);
}