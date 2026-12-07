#ifndef BOOK_H
#define BOOK_H

#include "media.h"

class Book : public Media {
private:
    std::string author;
    std::string genre;
    int pageCount;

public:
    Book(const std::string& title, const std::string& itemId,
         const std::string& author, const std::string& genre, int pageCount);

    void display() const override;
    std::string getType() const override;

    std::string getAuthor() const;
    std::string getGenre() const;
    int getPageCount() const;

    void setAuthor(const std::string& newAuthor);
    void setGenre(const std::string& newGenre);
    void setPageCount(int pages);
};

#endif
