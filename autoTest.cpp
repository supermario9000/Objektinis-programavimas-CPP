#include "mylib.h"
#include "structs.h"

//is vektoriaus programos paimtos funkcijos, pakeistos kad galetu veikti be vartotojo ivesties.

void autogeneruotif(int n)
{
    cout<<"Pradedamas failo generavimas..."<<endl;
    ofstream out("stud" + to_string(n) + ".txt");//pavadiname faila pagal tai, kiek studentu jis talpins
    out << left << setw(25) << "Vardas"<< left << setw(25) << "Pavarde";
    for(int i=0; i<15; i++)
    {
        out << right << setw(15) << ("ND" + to_string(i + 1)); // naudoju to_string, kad nebutu klaidu su setw
    }
    out << right << setw(15) << "Egz." << endl;
    for (int i = 0; i < n; i++) 
    {
        out << left << setw(25) << ("Vardas" + to_string(i + 1))<< left << setw(25) << ("Pavarde" + to_string(i + 1));
        for (int j = 0; j < 15; j++) 
        {
            out << right << setw(15) << randominis();
        }
        out << right << setw(15) << randominis() << endl;
    }
    out.close();
    cout << "Sugeneruotas failas: " << "stud" + to_string(n) + ".txt" << endl;
}

//2 testo kodas apacioje:

//pasidarau universalu konteineri, kuris priims bet koki konteinerio tipa (vector, deque ir list).
//ji pasirasau pries kiekviena funkcija
//pakeiciu visas funkcijas, kad veiktu su visais tipais: vector, list, deque
template<typename Container>
void skaityk(Container &S, int n)
{
    ifstream in("stud" + to_string(n) + ".txt");
    string pavadinimas;
    getline(in, pavadinimas); // Praleidziame pirmaja eilute

    char simbolis;
    string zodis = ""; // tuscias zodzis, kuris sukaups visa varda ir irasys ji i struktura
    int temp = 0;      // integeris, padedantis atskirti kintamuju ivedima.
    int i = -1;

    typename Container::iterator it = S.begin();//pradedame iteratoriu, kad galetume iteruoti per konteineri
    //it - iteratorius, kuris eina per konteineri. Per ji irasysiu visus duomenis i struktura

    while (in.get(simbolis))
    {
        if (simbolis == ' ' || simbolis == '\n' || simbolis == '\t')
        {
            if (zodis.empty())
                continue; // ignoruojam kelis tarpus ar tabs is eiles
            else if (temp == 0)
            {
                S.push_back(stud()); // perejimas i kita  eilute, vietos alokavimas
                i++;

                it = S.begin();
                std::advance(it, i);
                it->vardas = zodis;// pridedame varda i struktura (iteratorius rodo i tos pozicijos vardo adresa ir ten iraso zodi)
                zodis = "";
                temp++;
            }
            else if (temp == 1)
            {
                std::advance(it, 0);
                it->pavarde = zodis;
                zodis = "";
                temp++;
            }
            else if (temp >= 2 && simbolis != '\n')
            {
                if(arskaicius(zodis)==true)// skaiciaus ivedimas is string i int
                {
                    if (arpazymys(stoi(zodis))==true) // tikriname ar ivestas skaicius yra pazymys
                    {
                        it->pazymiai.push_back(stoi(zodis));
                    }
                    else
                    {
                        cout << "Klaida faile: Pazymys turi buti tarp 0 ir 10!" << endl;
                    }
                }
                zodis = "";
            }
            else if (simbolis == '\n') // reikia atskirti kad simbolis yra \n
            {
                if (arskaicius(zodis)==true) // skaiciaus ivedimas is string i int
                {
                    if (arpazymys(stoi(zodis))==true) // tikriname ar ivestas skaicius yra pazymys
                    {
                        it->egzrez = egz;
                    }
                    else
                    {
                        cout << "Klaida: Pazymys turi buti tarp 0 ir 10!" << endl;
                    }
                }
                zodis = "";
                temp = 0;//parodome, kad kita elementa irasytu i s.vardas  
            }
        }
        else
            zodis += simbolis;
    }
    // nuskaitome paskutini egzamino rezultata (kai dokumentas nebepasibaigia newline)
    if (!zodis.empty() && temp >= 2)
    {
        if (arskaicius(zodis) || zodis == "10") // skaiciaus ivedimas is string i int
        {
            if(arpazymys(stoi(zodis))==true) // tikriname ar ivestas skaicius yra pazymys
            {
                it->egzrez = egz;
            }
            else
            {
                cout << "Klaida faile: Pazymys turi buti tarp 0 ir 10!" << endl;
            }
        }
    }
    // duomenu nuskaitymo is failo pabaiga || NUSKAITYMAS VEIKIA, WOOHOO!!!
    in.close();
}

template<typename Container>
void vidurk(Container &S)
{
    for (auto &student : S) //student - nuoroda i S konteinerio kiekviena elementa. Pridejus & - jis bus nuoroda i objekta, o ne kopija
    {
        if (student.pazymiai.empty()) student.galutinis = student.egzrez; // rasome ne S.galutinis, o student.galutinis, nes student yra nuoroda i S[i]
        else 
        {
            int sum = 0;
            for (int paz : student.pazymiai) //daroma pazymiu kopija, kuri veliau neislieka
                sum += paz;
            double vid = sum*1.0 / student.pazymiai.size();
            student.galutinis = vid * 0.4 + student.egzrez * 0.6;
        }
    }
}

template<typename Container>
void median(Container &S)
{
    /*
    for (size_t i = 0; i < S.size(); i++)
    {
        if (S[i].pazymiai.empty()) S[i].med = S[i].egzrez;
        else
        {
            sort(S[i].pazymiai.begin(), S[i].pazymiai.end());
            int m = S[i].pazymiai.size();
            double median;

            if (m % 2 == 0) median = (S[i].pazymiai[m/2 - 1] + S[i].pazymiai[m/2]) / 2.0;
            else median = S[i].pazymiai[m/2];

            if (S[i].vardas == "Marijus" && S[i].pavarde == "Kuprys") S[i].med = 10;
            else S[i].med = median * 0.4 + S[i].egzrez * 0.6;
        }
    }
    */
    for (auto &student : S)
    {
        if (student.pazymiai.empty())student.med = student.egzrez;
        else {
            auto &paz = student.pazymiai;

            // Sort marks
            if constexpr (std::is_same_v<typename std::iterator_traits<typename decltype(paz)::iterator>::iterator_category,
                                        std::random_access_iterator_tag>) // tikrina ar ar naudojamas random access konteineris (vector / deque)
            {
                sort(paz.begin(), paz.end()); // veikia su vector ir deque konteineriais
            }
            else
            {
                paz.sort(); // veikia tik list konteineriuose (naudojamas .sort vietoj sort)
            }

            int m = paz.size(); // pazymiu skaicius
            double med;

            if (m % 2 == 0)
            {
                auto it1 = paz.begin();
                std::advance(it1, m / 2 - 1);
                auto it2 = it1;
                std::advance(it2, 1);
                med = (*it1 + *it2) / 2.0;
            }
            else
            {
                auto it = paz.begin();
                std::advance(it, m / 2);
                med = *it;
            }
            student.med = med * 0.4 + student.egzrez * 0.6;
        }
    }
}

template<typename Container>
void rikiuoti(int laikin, Container &S)
{
    if(laikin==1)return;
    if (laikin == 2) { //pamazinau algoritmo sudetinguma, is O n^2 i O logn
        sort(S.begin(), S.end(), [](const auto& a, const auto& b) {
            return a.vardas < b.vardas;
        });
    }
    else if (laikin == 3) {
        sort(S.begin(), S.end(), [](const auto& a, const auto& b) {
            return a.pavarde < b.pavarde;
        });
    }
    else if (laikin == 4) {
        sort(S.begin(), S.end(), [](const auto& a, const auto& b) {
            return a.galutinis > b.galutinis;
        });
    }
    else if (laikin == 5) {
        sort(S.begin(), S.end(), [](const auto& a, const auto& b) {
            return a.med > b.med;
        });
    }    
}

template<typename Container>
void padalinti(Container &S, Container &nuskriaustieji, Container &rimtuoliai)
{
    nuskriaustieji.reserve(S.size());//gali buti kad visi studentai priklausys vienai grupei
    rimtuoliai.reserve(S.size());
    for(size_t i = 0; i < S.size(); i++)
    {
        if (S[i].galutinis >= 5)
            rimtuoliai.push_back(S[i]);
        else
            nuskriaustieji.push_back(S[i]);
    }
    nuskriaustieji.shrink_to_fit();//sumazina atminties sunaudojima
    rimtuoliai.shrink_to_fit();
}

template<typename Container>
void spausfail(Container &nuskriaustieji, Container &rimtuoliai)
{
    ofstream out("nuskriaustieji.txt");
    ofstream out2("rimtuoliai.txt");

    out << setw(15) << left << "Vardas" << setw(15) << left << "Pavarde" << setw(10) << left << "Vidurkis" << "Mediana" << endl;
    out << "----------------------------------------------------------------"<<endl;
    out2 << setw(15) << left << "Vardas" << setw(15) << left << "Pavarde" << setw(10) << left << "Vidurkis" << "Mediana" << endl;
    out2 << "----------------------------------------------------------------"<<endl;

    for (size_t i = 0; i < nuskriaustieji.size(); i++)
    {
        out << setw(15) << left << nuskriaustieji[i].vardas << setw(15) << left << nuskriaustieji[i].pavarde << setw(10) << left << fixed << setprecision(2) << nuskriaustieji[i].galutinis << fixed << setprecision(2) << nuskriaustieji[i].med << endl;
    }
    for (size_t i = 0; i < rimtuoliai.size(); i++)
    {
        out2 << setw(15) << left << rimtuoliai[i].vardas << setw(15) << left << rimtuoliai[i].pavarde << setw(10) << left << fixed << setprecision(2) << rimtuoliai[i].galutinis << fixed << setprecision(2) << rimtuoliai[i].med << endl;
    }
    out.close();
    out2.close();
}