#ifndef MEDIA_H
#define MEDIA_H

#include <string>
#include <ctime>
#include <iostream>

class Media {
protected:
    std::string title;
    std::string itemId;
    int timesCheckedOut;
    bool isCheckedOut;
    std::time_t dueDate;

public:
    Media(const std::string& title, const std::string& itemId);
    virtual ~Media();

    virtual void display() const;
    virtual std::string getType() const;

    std::string getTitle() const;
    std::string getItemId() const;
    int getTimesCheckedOut() const;
    bool getIsCheckedOut() const;
    std::time_t getDueDate() const;

    void setTitle(const std::string& newTitle);
    void setItemId(const std::string& newItemId);
    void setTimesCheckedOut(int count);
    void setIsCheckedOut(bool checkedOut);
    void setDueDate(std::time_t date);

    bool isOverdue() const;
    double calculateLateFee(double dailyRate = 0.25) const;
};

#endif
