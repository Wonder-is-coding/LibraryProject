#ifndef MOVIE_H
#define MOVIE_H

#include "media.h"

using namespace std;

class Movie : public Media {
private:
    string director;
    string genre;
    int runtime;

public:
    Movie(const string& title, const string& itemId,
          const string& director, const string& genre, int runtime);

    void display() const override;
    string getType() const override;

    string getDirector() const;
    string getGenre() const;
    int getRuntime() const;

    void setDirector(const string& newDirector);
    void setGenre(const string& newGenre);
    void setRuntime(int minutes);
};

#endif
