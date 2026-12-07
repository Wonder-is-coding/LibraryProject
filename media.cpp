#include "media.h"
#include <iomanip>

using namespace std;

Media::Media(const std::string& title, const std::string& itemId)
    : title(title), itemId(itemId), timesCheckedOut(0),
      isCheckedOut(false), dueDate(0) {}

Media::~Media() {}

void Media::display() const {
    cout << "Title: " << title
              << "\nItem ID: " << itemId
              << "\nType: " << getType()
              << "\nTimes checked out: " << timesCheckedOut
              << "\nStatus: " << (isCheckedOut ? "Checked out" : "Available")
              << '\n';
}

string Media::getType() const { return "Media"; }

string Media::getTitle() const { return title; }
string Media::getItemId() const { return itemId; }
int Media::getTimesCheckedOut() const { return timesCheckedOut; }
bool Media::getIsCheckedOut() const { return isCheckedOut; }
time_t Media::getDueDate() const { return dueDate; }

void Media::setTitle(const std::string& newTitle) { title = newTitle; }
void Media::setItemId(const std::string& newItemId) { itemId = newItemId; }
void Media::setTimesCheckedOut(int count) { timesCheckedOut = count; }
void Media::setIsCheckedOut(bool checkedOut) { isCheckedOut = checkedOut; }
void Media::setDueDate(std::time_t date) { dueDate = date; }

bool Media::isOverdue() const {
    return isCheckedOut && dueDate != 0 && std::time(nullptr) > dueDate;
}

double Media::calculateLateFee(double dailyRate) const {
    if (!isOverdue()) return 0.0;

    const double secondsPerDay = 24.0 * 60.0 * 60.0;
    double overdueSeconds = std::difftime(std::time(nullptr), dueDate);
    int overdueDays = static_cast<int>((overdueSeconds + secondsPerDay - 1) / secondsPerDay);
    return overdueDays * dailyRate;
}
