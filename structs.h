#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>
#include <vector>
#include <algorithm>
#include <iostream>


using std::string;
using std::move;
using std::istream;
using std::ostream;

class Zmogus { // Zmogus yra bazinė klasė, kuri bus naudojama kaip pagrindas kitoms klasėms
protected:
    string vardas_, pavarde_; //protected leidžia prieiti prie šių kintamųjų iš paveldėtų klasių
public:
    Zmogus() = default;
    Zmogus(const string& vardas, const string& pavarde) //konstruktorius su parametrais
        : vardas_(vardas), pavarde_(pavarde) {}

    virtual ~Zmogus() = default; //virtual destruktorius leidžia tinkamai išvalyti išteklius, jei klasė yra paveldima

    // Getteriai
    string vardas() const { return vardas_; }
    string pavarde() const { return pavarde_; }

    // Setteriai
    void setVardas(const string& vardas) { vardas_ = vardas; }
    void setPavarde(const string& pavarde) { pavarde_ = pavarde; }

    // Pure virtual function (abstract)
    // virtual void spausdinti() const = 0;
};

class stud : public Zmogus { // stud yra studento klasė, kuri paveldi Zmogus klasę
    private: // privatus kintamieji, kurie bus naudojami tik klasės viduje (apibudinti objekta)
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
    stud& operator=(const stud& other) //iskvieciamas taip: stud a,b; a=b;
    {
        if (this != &other)//this - tas objektas, i kuri kopijuojame arba perkeliame duomenis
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
    { //iskvieciamas taip: stud a,b; a=move(b); Tai reiskia, b bus perkeltas i a.
        if (this != &other) 
        {
            vardas_ = move(other.vardas_);
            pavarde_ = move(other.pavarde_);
            pazymiai_ = move(other.pazymiai_);
            egzrez_ = other.egzrez_; //sitie perkeliami automatiskai, nes tai yra primityvus tipas
            galutinis_ = other.galutinis_;
            med_ = other.med_;

            other.egzrez_ = 0; //panaikiname objekte uzsilikusius skaicius (kadangi jie nera sudetingesni konteineriai, ju move nepanaikina)
            other.galutinis_ = 0.0;
            other.med_ = 0.0;
        }
        return *this;
    }

    // destruktorius
    ~stud() {
        cout<< "Destruktorius iskvietas studentui: " << vardas_ << " " << pavarde_ << endl;
        // destruktorius automatiškai išvalys vektorius ir kitus primityvius tipus
    }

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
    } //sad 
 
    // friend funkcijos leidzia naudoti operatorius su klase stud
    friend istream& operator>>(istream& in, stud& s);
    friend ostream& operator<<(ostream& out, const stud& s);
};

//skaitymo ir rasymo operatoriai:
// ivesties operatorius >>
//sis operatorius gali nuskaityti studento vardą, pavardę, namų darbų pažymius ir egzaminų rezultatą iš srauto ir failo
istream& operator >>(istream& in, stud& s) {
    in >> s.vardas_ >> s.pavarde_;
    int paz;
    char simbolis;
    while (in >> paz) {
        simbolis = in.peek(); // in.peek pasiziuri koks kitas charas yra sraute.
        if (simbolis == '\n') {
            s.egzrez_ = paz; // paskutinis pazymys yra egzaminų rezultatas (nukopijuojama reiksme)
            in.get(); //panaikiname \n is srauto
            break;
        } else {
            s.pazymiai_.push_back(paz);
            in.get(); //panaikiname tarpa arba kita simboli po pazymio
        }
    }

    s.skaiciuotiVidurki();
    s.skaiciuotiMediana();
    return in;
}

    // isvesties operatorius <<
ostream& operator <<(ostream& out, const stud& s) {
    //antraste apdorojama atskirai
    out << setw(15) << left << s.vardas_ << setw(15) << left << s.pavarde_ << setw(10) << left << fixed << setprecision(2) << s.galutinis_ << fixed << setprecision(2) << s.med_ << endl;
    return out;
}

#endif // STRUCTS_H
