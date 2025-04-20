#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>

using std::string;

struct stud
{
    string vardas, pavarde, ndpaz; // ndpaz saugau kaip string, kad galima butu patogiai nutraukti cikla
    int egzrez;
    double galutinis, med;
};

#endif // STRUCTS_H
