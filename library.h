#ifndef LIBRARY_H
#define LIBRARY_H

#include "media.h"
#include "member.h"
#include <vector>
#include <string>
#include <fstream>

class Library {
private:
    std::vector<Media*> catalog;
    std::vector<Member*> members;

    Media* findMedia(const std::string& itemId) const;
    Member* findMember(const std::string& memberId) const;
    void clear();

public:
    Library();
    ~Library();

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    void addBook();
    void addMovie();
    void registerMember();
    void viewCatalog() const;
    void viewByType(const std::string& type) const;
    void searchByTitle(const std::string& title) const;
    void checkOutMedia(const std::string& memberId, const std::string& itemId);
    void returnMedia(const std::string& memberId, const std::string& itemId);
    void removeMedia(const std::string& itemId);

    void saveToFile(std::ofstream& output) const;
    void loadFromFile(std::ifstream& input);
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif
