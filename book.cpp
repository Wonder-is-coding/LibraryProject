#include "book.h"
#include <iostream>
using namespace std;


Book::Book(const string& title, const std::string& itemId,
           const string& author, const std::string& genre, int pageCount)
    : Media(title, itemId), author(author), genre(genre), pageCount(pageCount) {}

void Book::display() const {
    Media::display();
    std::cout << "Author: " << author
              << "\nGenre: " << genre
              << "\nPage count: " << pageCount << "\n\n";
}

string Book::getType() const { return "Book"; }

string Book::getAuthor() const { return author; }
string Book::getGenre() const { return genre; }
int Book::getPageCount() const { return pageCount; }

void Book::setAuthor(const std::string& newAuthor) { author = newAuthor; }
void Book::setGenre(const std::string& newGenre) { genre = newGenre; }
void Book::setPageCount(int pages) { pageCount = pages; }
