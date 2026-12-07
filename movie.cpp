#include "movie.h"
#include <iostream>

Movie::Movie(const std::string& title, const std::string& itemId,
             const std::string& director, const std::string& genre, int runtime)
    : Media(title, itemId), director(director), genre(genre), runtime(runtime) {}

void Movie::display() const {
    Media::display();
    std::cout << "Director: " << director
              << "\nGenre: " << genre
              << "\nRuntime: " << runtime << " minutes\n\n";
}

std::string Movie::getType() const { return "Movie"; }

std::string Movie::getDirector() const { return director; }
std::string Movie::getGenre() const { return genre; }
int Movie::getRuntime() const { return runtime; }

void Movie::setDirector(const std::string& newDirector) { director = newDirector; }
void Movie::setGenre(const std::string& newGenre) { genre = newGenre; }
void Movie::setRuntime(int minutes) { runtime = minutes; }
