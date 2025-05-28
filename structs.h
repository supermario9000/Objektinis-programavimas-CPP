#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>
#include <vector>

using std::string;

/*
struct stud
{
    string vardas, pavarde;
    vector<int> pazymiai;
    int egzrez; //nemaniau kad reikai rasyti viska double
    double galutinis, med; //galutiniai rezultatai
};
*/

//getteriai leidzia perskaityti privacius kintamuosius, bet ne juos keisti
//setteriai leidzia irasyti privacius kintamuosius, bet ne juos skaityti

class stud
{
    private: // privatus kintamieji, kurie bus naudojami tik klasės viduje (apibudinti objekta)
        string vardas_, pavarde_;
        vector<int> pazymiai_;
        int egzrez_; //egzaminų rezultatas
        double galutinis_, med_; //galutiniai rezultatai
    public:
    stud() = default; //defaultinis konstruktorius
    stud(const string& vardas, const string& pavarde, const vector<int>& pazymiai, int egzrez) // konstruktorius su parametrais
        : vardas_(vardas), pavarde_(pavarde), pazymiai_(pazymiai), egzrez_(egzrez) {}

    // Setteriai leidzia pakeisti privacius objekto duomenis
    void setVardas(const string& vardas) { vardas_ = vardas; }
    void setPavarde(const string& pavarde) { pavarde_ = pavarde; }
    void addPazymys(int pazymys) { pazymiai_.push_back(pazymys); }
    void setEgzaminas(int egz) { egzrez_ = egz; }
    void setGalutinis(double g) { galutinis_ = g; }
    void setMediana(double m) { med_ = m; }

    // Getteriai leidzia pasiekti (skaityti) privacius objekto duomenis
    string vardas() const { return vardas_; }
    string pavarde() const { return pavarde_; }
    vector<int> pazymiai() const { return pazymiai_; }
    int egzrez() const { return egzrez_; }
    double galutinis() const { return galutinis_; }
    double med() const { return med_; }
};

#endif // STRUCTS_H
