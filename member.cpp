#include "member.h"
#include <iostream>
#include <iomanip>

using namespace std;

Member::Member(const ::string& name, const string& memberId)
    : name(name), memberId(memberId), outstandingFines(0.0) {}

bool Member::checkOutItem(Media* item) {
    if (item == nullptr || item->getIsCheckedOut()) return false;

    borrowedItems.push_back(item);
    item->setIsCheckedOut(true);
    item->setTimesCheckedOut(item->getTimesCheckedOut() + 1);

    // Borrowing period: 14 days.
    item->setDueDate(time(nullptr) + 14 * 24 * 60 * 60);
    return true;
}

void Member::restoreBorrowedItem(Media* item) {
    if (item != nullptr) borrowedItems.push_back(item);
}

bool Member::returnItem(const string& itemId) {
    for (auto it = borrowedItems.begin(); it != borrowedItems.end(); ++it) {
        if ((*it)->getItemId() == itemId) {
            borrowedItems.erase(it);
            return true;
        }
    }
    return false;
}

Media* Member::findBorrowedItem(const string& itemId) const {
    for (Media* item : borrowedItems) {
        if (item != nullptr && item->getItemId() == itemId) return item;
    }
    return nullptr;
}

void Member::display() const {
    cout << "\nMember name: " << name
              << "\nMember ID: " << memberId
              << "\nOutstanding fines: $" << fixed << setprecision(2)
              << outstandingFines << "\nBorrowed items:\n";

    if (borrowedItems.empty()) {
        cout << "  No borrowed items.\n";
    } else {
        for (const Media* item : borrowedItems) {
            cout << "  " << item->getTitle()
                      << " (ID: " << item->getItemId() << ")\n";
        }
    }
    cout << '\n';
}

string Member::getName() const { return name; }
string Member::getMemberId() const { return memberId; }
double Member::getOutstandingFines() const { return outstandingFines; }
const vector<Media*>& Member::getBorrowedItems() const { return borrowedItems; }

void Member::setOutstandingFines(double amount) { outstandingFines = amount; }
void Member::addFine(double amount) {
    if (amount > 0) outstandingFines += amount;
}
