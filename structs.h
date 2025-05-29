#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>
#include <vector>
#include <algorithm>

using std::string;
using std::move;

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

    // Copy konstruktorius
    stud(const stud& other) //& leidžia perduoti objekto adresą, kad būtų galima naudoti jo duomenis (kaip perskaityti)
        : vardas_(other.vardas_), pavarde_(other.pavarde_),
          pazymiai_(other.pazymiai_), egzrez_(other.egzrez_),
          galutinis_(other.galutinis_), med_(other.med_) {}

    // Move konstruktorius (sukuriamas other adresas)
    stud(stud&& other) noexcept //&& leidzia objekto vertes pakeisti, siuo atveju perkelti i kita objekta
        : vardas_(move(other.vardas_)),
          pavarde_(move(other.pavarde_)),
          pazymiai_(move(other.pazymiai_)),
          egzrez_(other.egzrez_),
          galutinis_(other.galutinis_),
          med_(other.med_) {}

    // Copy assignment operator
    stud& operator=(const stud& other)
    {
        if (this != &other)
        {
            vardas_ = other.vardas_;
            pavarde_ = other.pavarde_;
            pazymiai_ = other.pazymiai_;
            egzrez_ = other.egzrez_;
            galutinis_ = other.galutinis_;
            med_ = other.med_;
        }
        return *this;
    }

    // Move operatorius (kuris perkelia objekto vertes i kita objekta)
    stud& operator=(stud&& other) noexcept //noexcept leidzia nurodyti, kad operacija gali nepavykti
    {
        if (this != &other)
        {
            vardas_ = std::move(other.vardas_);
            pavarde_ = std::move(other.pavarde_);
            pazymiai_ = std::move(other.pazymiai_);
            egzrez_ = other.egzrez_;
            galutinis_ = other.galutinis_;
            med_ = other.med_;
        }
        return *this;
    }

    // destruktorius
    ~stud() = default;

    // Setteriai leidzia pakeisti privacius objekto duomenis, i juos galima irasyti salygas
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

    // metodai (prasmatnus setteriai)
    void skaiciuotiVidurki() 
    {
        if (pazymiai_.empty()) 
        {// jei pazymiu nera, tai galutinis rezultatas yra lygus egzaminų rezultatui
            galutinis_ = egzrez_;
            return;
        }
        double sum = 0;
        for (int p : pazymiai_) sum += p;
        double vid = sum / pazymiai_.size();
        galutinis_ = 0.4 * vid + 0.6 * egzrez_;
    }

    void skaiciuotiMediana() 
    {
        if (pazymiai_.empty()) {
            med_ = egzrez_;
            return;
        }
        sort(pazymiai_.begin(), pazymiai_.end());
        size_t n = pazymiai_.size();
        double median = (n % 2 == 0) ? (pazymiai_[n/2 - 1] + pazymiai_[n/2]) / 2.0 : pazymiai_[n/2]; //salyga ? teisinga : klaidinga
        med_ = 0.4 * median + 0.6 * egzrez_;
    }

    //skaitymo ir rasymo operatoriai:
    
};

#endif // STRUCTS_H
