#include "mylib.h"
#include "structs.h"

//is vektoriaus programos paimtos funkcijos, pakeistos kad galetu veikti be vartotojo ivesties.

void autogeneruotif(int n)
{
    cout<<"Pradedamas failo generavimas..."<<endl;
    create_directories("Student_Files"); // sukuria direktorija, jei jos nera
    ofstream out("Student_Files/stud" + to_string(n) + ".txt");//pavadiname faila pagal tai, kiek studentu jis talpins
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
                        it->egzrez = stoi(zodis);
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
                it->egzrez = stoi(zodis);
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
    for (auto &student : S)
    {
        if (student.pazymiai.empty())student.med = student.egzrez;
        else {
            auto &paz = student.pazymiai;

            // Sort marks
            if constexpr (std::is_same_v<typename std::iterator_traits<typename std::decay_t<decltype(paz)>::iterator>::iterator_category,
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
                std::advance(it1, m / 2 - 1); // iteratorius, kuris rodo i vidurini elementa
                auto it2 = it1;
                std::advance(it2, 1);
                med = (*it1 + *it2) / 2.0; // du viduriniai elementai
                //rodykles naudojamos, kad gauti reiksmes is iteratoriu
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
    if (laikin == 1) return;

    // Sukuriu lambda funkcija, kuri bus naudojama rikiavimui
    // Lambda funkcija priima du studentus ir grazina true arba false
    // [&] - tai lambda funkcijos uzdara, kuri leidzia pasiekti kintamuosius is isorines aplinkos (tai yra laikin kintamasis)
    // -> bool - grazinamo tipo nurodymas
    auto comparator = [&](const stud& a, const stud& b) -> bool {
        switch (laikin) {
            case 2: return a.vardas < b.vardas;
            case 3: return a.pavarde < b.pavarde;
            case 4: return a.galutinis > b.galutinis;
            case 5: return a.med > b.med;
            default: return false;
        }
    };

    if constexpr (std::is_same_v<typename std::iterator_traits<typename Container::iterator>::iterator_category,
                                 std::random_access_iterator_tag>) { // tikrina ar ar naudojamas random access konteineris (vector / deque)
        sort(S.begin(), S.end(), comparator); //surikiuoja pagal comparator salyga
    } 
    else S.sort(comparator); // list::sort
}

template<typename Container>
void padalinti(Container &S, Container &nuskriaustieji, Container &rimtuoliai)
{
    // ne visi konteineriai turi size() arba resize() funkcijas (jos veike tik su vector konteineriais)
    for (const auto &student : S)
    {
        if (student.galutinis >= 5)
            rimtuoliai.push_back(student);
        else
            nuskriaustieji.push_back(student);
    }
}

template<typename Container>
void padalintiv2(Container &S, Container &nuskriaustieji) //varsija, skirta igyvendinti 2 dalijimo strategija
{
    // vietoj rimtuoliai konteinerio, isimame irasus is S konteinerio, kurie turi galutini rezultata maziau nei 5
    // likes S konteineris bus rimtuoliai
    for (auto i = S.begin(); i != S.end(); )
    {
        if (i->galutinis < 5)
        {
            nuskriaustieji.push_back(*i); // nukopijuojame studento duomenis i nuskriaustieji konteineri
            i = S.erase(i);              // istriname irasa is S konteinerio
        }
        else ++i;//pakeliam iteratoriu tik tuomet, kai neistrinamas irasas is studentu
    }
}

// 3 stretegija, kuria darysime pagal pirma strategija, nes antroje vector konteineris veikia labai lėtai
template<typename Container>
void padalintiv3(Container& S, Container& nuskriaustieji, Container& rimtuoliai)
{
    // Kuriu particijos funkcija, kuri padalina studentus i dvi dalis (greiciausias sprendimas nepakeitus eiliskumo (ka daro ne stable partition))
    auto i = std::stable_partition(S.begin(), S.end(), [](const auto& student) {
        return student.galutinis >= 5;
    });

    //rezultatai nukopijuojami su insert funkcija
    rimtuoliai.insert(rimtuoliai.end(), S.begin(), i);
    nuskriaustieji.insert(nuskriaustieji.end(), i, S.end());
}

template<typename Container>
void spausfail(Container &nuskriaustieji, Container &rimtuoliai)
{
    std::ofstream out("nuskriaustieji.txt");
    std::ofstream out2("rimtuoliai.txt");

    // lambda funkcija, kuri spausdina header'i
    const auto header = [](std::ostream &o) {
        o << std::setw(15) << std::left << "Vardas"
          << std::setw(15) << "Pavarde"
          << std::setw(10) << "Vidurkis"
          << "Mediana\n"
          << "----------------------------------------------------------------\n";
    };

    header(out);
    header(out2);

    // lambda funkcija, kuri spausdina studento duomenis
    auto spausdinti = [](std::ostream &o, const stud &s) {
        o << std::setw(15) << std::left << s.vardas
          << std::setw(15) << s.pavarde
          << std::setw(10) << std::fixed << std::setprecision(2) << s.galutinis
          << std::fixed << std::setprecision(2) << s.med << '\n';
    };

    for (const auto &s : nuskriaustieji) spausdinti(out, s); // spausdiname nuskriaustuju studentus
    for (const auto &s : rimtuoliai) spausdinti(out2, s); //naudojamas const auto, kad nebutu kopijuojami studentai i nauja objekta

    out.close();
    out2.close();
}

template<typename Container>
void testFunc1(int laikin, int count, Container &S, Container &nuskriaustieji, Container &rimtuoliai)
{
    //1 dalis
    startTimer();
    skaityk(S, 1000*count);
    vidurk(S);
    median(S);
    cout<<"Baigtas nuskaitymas is failo. ";
    stopTimer();
    //2 dalis
    startTimer();
    rikiuoti(laikin, S);
    cout<<"Baigtas rikiavimas. ";
    stopTimer();
    //3 dalis
    startTimer();
    padalinti(S, nuskriaustieji, rimtuoliai);
    cout<<"Baigtas studentu padalinimas. ";
    stopTimer();
    cout<<endl;

    //patikrinau ar viskas korektiskai veikia
    // if (count==100)spausfail(nuskriaustieji, rimtuoliai); //spausdiname tik su 1,000,000 studentu failu, kad patikrinti ar teisingai paskirste

    S.clear();//isvalome konteinerius pries kitus testus
    nuskriaustieji.clear();
    rimtuoliai.clear();
}

template<typename Container> // funkcija duomenu padalinimo strategiju testavimui
void testFunc2(int count, Container &S, Container &nuskriaustieji, Container &rimtuoliai)
{
    cout<<"Nuskaitomas failas."<<endl;
    skaityk(S, 1000*count);
    vidurk(S);

    startTimer();
    cout<<"Pradedama pirmoji strategija."<<endl;
    padalinti(S, nuskriaustieji, rimtuoliai);
    cout<<"Baigtas studentu padalinimas 1 strategija. ";
    stopTimer();
    nuskriaustieji.clear();//istriname konteinerius kad galetume isbandyti 2 strategija
    rimtuoliai.clear();

    if(count<1000) //2 strategija veikia per ilgai su vector ir deque konteineriais (1,000,000 studentu failas uztrunka virs 30 min.) 
    {
        startTimer();
        cout<<"Pradedama antroji strategija."<<endl;
        padalintiv2(S, nuskriaustieji);
        cout<<"Baigtas studentu padalinimas 2 strategija. ";
        stopTimer();
        cout<<endl;
        S.clear();//isvalome konteinerius pries kitus testus
        nuskriaustieji.clear();
        rimtuoliai.clear();
        skaityk(S, 1000*count);//nuskaitome is naujo, nes istriname faila pries tai
        vidurk(S);
    }

    //3 strategija
    startTimer();
    cout<<"Pradedama trecioji strategija."<<endl;
    padalintiv3(S, nuskriaustieji, rimtuoliai);
    cout<<"Baigtas studentu padalinimas 3 strategija. ";
    stopTimer();
    cout<<endl;

    //patikrinau ar 3 strategija veikia
    if (count==100)spausfail(nuskriaustieji, S); // S - rimtuoliai siuo atzvilgiu

    S.clear();//isvalome konteinerius pries kitus testus
    nuskriaustieji.clear();
    rimtuoliai.clear();
}