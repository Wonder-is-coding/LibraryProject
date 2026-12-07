#ifndef MEMBER_H
#define MEMBER_H

#include "media.h"
#include <vector>
#include <string>

class Member {
private:
    std::string name;
    std::string memberId;
    std::vector<Media*> borrowedItems;
    double outstandingFines;

public:
    Member(const std::string& name, const std::string& memberId);

    bool checkOutItem(Media* item);
    void restoreBorrowedItem(Media* item);
    bool returnItem(const std::string& itemId);
    Media* findBorrowedItem(const std::string& itemId) const;
    void display() const;

    std::string getName() const;
    std::string getMemberId() const;
    double getOutstandingFines() const;
    const std::vector<Media*>& getBorrowedItems() const;

    void setOutstandingFines(double amount);
    void addFine(double amount);
};

#endif
