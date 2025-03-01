#ifndef MYLIB_H_INCLUDED
#define MYLIB_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm> //sort funkcijai
#include <random>

using std::cin;
using std::cout;
using std::endl;
using std::fixed;
using std::left;
using std::setprecision;
using std::setw;
using std::sort;
using std::string;
using std::vector;

struct stud
{
    string vardas, pavarde, ndpaz; // ndpaz saugau kaip string, kad galima butu patogiai nutraukti cikla
    int egzrez;
};

// bendrai naudojamos funkcijos
// saugau po 11, kad uztikrinti jog nenuskaito pavardes vietoj vardo netyciom
string Vardas[11] = {"Tomas", "Rokas", "Teofilija", "Remigijus", "Sigmute", "Tautvile", "Ona", "Jonas", "Stasys", "Marijus", "Arvydas"};
string Pavarde[11] = {"Povilaitis", "Mikutavicius", "Surajev", "Meschino", "Paulauskas", "Stonkus", "Katleris", "Nauseda", "Teodosija", "Kuprys", "Sabonis"};
std::mt19937 gen(std::random_device{}()); // atsitiktiniu skaiciu generatorius, sugeneruotas viena karta kad kaskart nereiktu sukurti atskiro mt19937

int randominis()
{
    static std::uniform_int_distribution<int> distrib(0, 10); // paskirsto sugeneruotus skaicius vienodu desningumu
    return distrib(gen);
}

bool arskaicius(string a) // tikrina ar ivestas string yra pazymys
{
    if (a.length() >= 2)
        return false; // jei ivestas pazymys sudarytas is 2 ar daugiau skaitmenu, neleisti ivesti
    if (a >= "0" && a <= "9")
        return true; // tikrinam ar charas yra numeris
    else
        return false;
}

void pasirinkimai()
{
    cout << "Pasirinkite kokiu budu norite, kad programa nuskaitytu duomenis" << endl;
    cout << "1-Visus duomenis suvesti ranka" << endl;
    cout << "2-Ranka suvesti vardus ir pavardes, sugeneruoti namu darbu ir egzamino rezultatus" << endl;
    cout << "3-Sugeneruoti visus duomenis atsitiktine tvarka" << endl;
}

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#endif

void txtfailai(const string &path, int i) //Failu parodymas pagal operacine sistema
{//i - indeksas, kuri gali naudoti abi operacines sistemos.
#ifdef _WIN32
    WIN32_FIND_DATAA findFileData;
    HANDLE hFind = FindFirstFileA((path + "\\*.txt").c_str(), &findFileData);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        cout << "No .txt files found or error opening directory!" << endl;
        return;
    }
    do
    {
        i++;//iskart indeksuojam failus
        cout << i << " - " << findFileData.cFileName << endl;
    } while (FindNextFileA(hFind, &findFileData) != 0);

    FindClose(hFind);

#else
    // Linux/macOS su dirent.h
    DIR *dir = opendir(path.c_str());
    if (dir == nullptr)
    {
        cout << "Error opening directory!" << endl;
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != nullptr)
    {
        string filename = entry->d_name;
        if (filename.size() > 4 && filename.substr(filename.size() - 4) == ".txt")
        {
            i++;
            cout << i << " - " << filename << endl;
        }
    }

    closedir(dir);
#endif
}

#endif // MYLIB_H_INCLUDED
