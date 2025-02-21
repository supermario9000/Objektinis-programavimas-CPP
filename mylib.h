#ifndef MYLIB_H_INCLUDED
#define MYLIB_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using std::cout;
using std::cin;
using std::string;
using std::endl;
using std::vector;
using std::setprecision;
using std::setw;
using std::fixed;
using std::cerr;

bool arskaicius(string a)//tikrina ar ivestas string yra pazymys
{
    if(a.length()>=2) return false; //jei ivestas pazymys sudarytas is 2 ar daugiau skaitmenu, neleisti ivesti
    if(a>="0"&&a<="9") return true; //tikrinam ar charas yra numeris
    else return false;
}

#endif //MYLIB_H_INCLUDED
