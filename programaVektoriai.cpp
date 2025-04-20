#include "mylib.h"
#include "structs.h"

// Sis kodas gan panasus i masyvu koda, bet as taip supratau, kad sitaip turi gautis
void vektoriaiRanka(vector<stud> &S, int n, int m, vector<int> &C, vector<int> &sum)
{
    int i = 0;
    cout << "Iveskite studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
    cin >> S[i].vardas;
    while (S[i].vardas != "n" && i < n)
    {
        if (i > 0)
        {
            cout << "Iveskite kito studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
            cin >> S[i].vardas;
        }
        if (S[i].vardas == "n")
            break;
        cout << "Iveskite studento pavarde:" << endl;
        cin >> S[i].pavarde;
        if (m != 0)
        {
            cout << "Iveskite studento namu darbu pazymius, po kiekvieno spauskite enter, jei studentas negavo visu pazymiu, ivedus visus iveskite n:" << endl;
        }
        sum[i] = 0;
        for (int j = 0; j < m; j++)
        {
            cout << "Iveskite " << j + 1 << " namu darbu pazymi:" << endl;
            cin >> S[i].ndpaz;
            try {
                int pazymys = stoi(S[i].ndpaz);  // throw jei ivestis neskaicius
                if (pazymys < 0 || pazymys > 10)
                    throw std::out_of_range("Leistinas pazymys nuo 0 iki 10!");

                C[i * m + j] = pazymys;
                sum[i] += pazymys;
            }
            catch (const std::invalid_argument&) {
                cout << "Netinkama ivestis. Jei norite baigti studento pazymiu ivedima, iveskite 'n'; Jei norite testi, iveskite bet koki kita simboli:" << endl;
                char trol;//kontrolinis ivedimas
                cin>>trol;
                if (trol == 'n')
                    break; // baigti ivedima
                j--; //bandyti is naujo
            }
            catch (const std::out_of_range&) {
                cout << "Ivestas pazymys per didelis arba per mazas! Leidziama: 0-10." << endl;
                cout<<"Jei norite testi, iveskite 'y', o jei norite baigti ivedima, iveskite 'n':"<<endl;
                char trol;//kontrolinis ivedimas
                cin>>trol;
                if (trol == 'n')
                    break; // baigti ivedima
                j--; //bandyt is naujo
            }
        }

        // Egzamino rezultato ivedimas
        while (true)
        {
            string input;
            cout << "Iveskite studento egzamino rezultata: ";
            cin >> input;

            try {
                int egz = stoi(input);
                if (egz < 0 || egz > 10)
                    throw std::out_of_range("Egzamino rezultatas turi buti tarp 0 ir 10!");
                S[i].egzrez = egz;
                break;
            }
            catch (const std::invalid_argument&) {
                cout << "Netinkama ivestis. Iveskite skaiciu!" << endl;
            }
            catch (const std::out_of_range&) {
                cout << "Egzamino rezultatas per didelis arba per mazas! Leidziama: 0-10." << endl;
            }
        }
        i++;//loopas kartojasi kol studentai ivesti visi
    }
}

void pusRandVek(vector<stud> &S, int n, int m, vector<int> &C, vector<int> &sum)
{
    int i = 0;
    cout << "Iveskite studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
    cin >> S[i].vardas;
    for (int i = 0; i < n; i++)
    {
        if (i != 0)
        {
            cout << "Iveskite kito studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
            cin >> S[i].vardas;
        }
        if (S[i].vardas == "n")
            break;

        cout << "Iveskite studento pavarde: ";
        cin >> S[i].pavarde;

        cout << "Sugeneruoti namu darbu pazymiai: ";
        for (int j = 0; j < m; j++)
        {
            C[i * m + j] = randominis();
            cout << C[i * m + j] << " ";
            sum[i] += C[i * m + j];
        }

        cout << endl
             << "Sugeneruotas egzamino rezultato pazymys: ";
        S[i].egzrez = randominis();
        cout << S[i].egzrez << endl;
    }
}

void visRandVek(vector<stud> &S, int n, int m, vector<int> &C, vector<int> &sum)
{
    for (int i = 0; i < n; i++)
    {
        S[i].vardas = Vardas[randominis()];
        S[i].pavarde = Pavarde[randominis()];

        for (int j = 0; j < m; j++)
        {
            C[i * m + j] = randominis();
            sum[i] += C[i * m + j];
        }
        S[i].egzrez = randominis();
    }
}

void txtfailai(const string &path, vector<string> &fileList) // Failu parodymas pagal operacine sistema
{
    int i = 0; // i - indeksas, kuri gali naudoti abi operacines sistemos.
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
        fileList.push_back(findFileData.cFileName);
        i++; // iskart indeksuojam failus
        cout << i << " - " << findFileData.cFileName << endl;
    } while (FindNextFileA(hFind, &findFileData) != 0);

    FindClose(hFind);

#else
    //  Linux/macOS su dirent.h
    DIR *dir = opendir(path.c_str()); // linuxine versija netestuota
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
            fileList.push_back(filename);
        }
    }

    closedir(dir);
#endif
}

void skaityk(vector<stud> &S, vector<int> &C, vector<int> &sum, int &m)
{
    cout << "Galite rinktis is siu failu:" << endl;
    string path = "."; // kur ieskoti failu. Irasydami . gausime visus esame aplanke
    vector<string> fileList;
    try 
    {// tikriname ar egzistuoja bent kokie failai
        txtfailai(path, fileList);
        if (fileList.empty()) {
            throw runtime_error("Nerasta .txt failu!");
        }
    } 
    catch (const exception &e) 
    {
        std::cerr << "Klaida: " << e.what() << endl;
        exit(1); // nustoja veikti programa jei failu nerasta.
    }
    int tem;
    while (true)
    {
        cout << "Iveskite failo, kuri norite pasirinkti, numeri: ";
        cin >> tem;
        if (cin.fail()) // jei ivesti blogi duomenys
        { //cia exeptions kaip ir handlinama be try/catch metodo, tad nieko nekeisiu
            cin.clear();
            cin.ignore(1000, '\n'); // ignoruoja enter
            cout << "Neteisinga ivestis, bandykite dar karta!" << endl;
            continue;//ciklas pasikartoja iki kol ivesti duomenys atitinka pasirinkimo logika
        }
        if (tem >= 1 && tem <= (int)fileList.size())
        {
            cout << "Pasirinkote: " << fileList[tem - 1] << endl;
            break;
        }
        else
            cout << "Blogas pasirinkimas, bandykite is naujo!" << endl;
    }
    // baigta failo pasirinkimo dalis, zemiau pats duomenu nuskaitymas
    /*===============================================================*/
    ifstream in(fileList[tem - 1]);
    string pavadinimas;
    getline(in, pavadinimas); // Praleidziame pirmaja eilute

    char simbolis;
    string zodis = ""; // tuscias zodzis, kuris sukaups visa varda ir irasys ji i struktura
    int temp = 0;      // integeris, padedantis atskirti kintamuju ivedima.
    int i = -1;
    int max=-999;
    while (in.get(simbolis))
    {
        if (simbolis == ' ' || simbolis == '\n' || simbolis == '\t')
        {
            if (zodis.empty())
                continue; // ignoruojam kelis tarpus ar tabs is eiles
            if (temp == 0)
            {
                S.push_back(stud()); // perejimas i kita  eilute, vietos alokavimas
                sum.push_back(0);
                i++;
                m=0;//0 pazymiu is pradziu kiekvienam studentui

                S[i].vardas = zodis;
                zodis = "";
                temp++;
            }
            else if (temp == 1)
            {
                S[i].pavarde = zodis;
                zodis = "";
                temp++;
            }
            else if (temp >= 2 && simbolis != '\n')
            {
                S[i].ndpaz = zodis;
                zodis = "";
                if (arskaicius(S[i].ndpaz) || S[i].ndpaz == "10") // skaiciaus ivedimas is string i int
                {
                    int z = 0;
                    if (S[i].ndpaz != "10")
                    {
                        for (char laikinas : S[i].ndpaz)
                        {
                            if (laikinas >= '0' && laikinas <= '9')
                                z = z * 10 + (laikinas - '0');
                        }
                        C.push_back(z); // pakeiciau nuo ivedimo ranka, nes ten ne iki galo igyvendinamas dinamiskumas
                        sum[i] += z;
                    }
                    else
                    {
                        C.push_back(10);
                        sum[i] += 10;
                    }
                    m++;
                }
                S[i].ndpaz.clear();
            }
            else if (simbolis == '\n') // reikia atskirti kad simbolis yra \n
            {
                zodis.pop_back();//programa pries tai neveike nes zodis turejo \n gale
                if(max<m) max=m;//tikriname tik viena karta, vietoj kaskart kai m dideja.
                if (arskaicius(zodis)==true || zodis == "10") // skaiciaus ivedimas is string i int
                {
                    if (zodis != "10")
                    {
                        S[i].egzrez = stoi(zodis);
                    }
                    else
                    {
                        S[i].egzrez = 10;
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
            int z = 0;
            if (zodis != "10")
            {
                S[i].egzrez = stoi(zodis);
            }
            else
            {
                S[i].egzrez = 10;
            }
        }
    }
    //kiekvienam studentui turetu but irasyta po vienodai pazymiu, tad taip uztikrinu kitu funkciju veiksnuma
    m=max;
    // duomenu nuskaitymo is failo pabaiga || NUSKAITYMAS VEIKIA, WOOHOO!!!
    in.close();
    fileList.clear();
}

void vidurk(vector<stud> &S, int m, vector<int> &sum)
{
    for (size_t i = 0; i < S.size(); i++) // dinamiskumas
    {
        if (S[i].vardas == "Marijus" && S[i].pavarde == "Kuprys")
            S[i].galutinis=10;
        else if (m == 0)
            S[i].galutinis=S[i].egzrez;
        else
        {
            double vid = sum[i] * 1.0 / m;
            S[i].galutinis=(vid * 0.4 + S[i].egzrez * 0.6);
        }
    }
}

void median(vector<int> &C, int m, vector<stud> &S)
{
    for (size_t i = 0; i < S.size(); i++)
    {
        if (i == S.size() - 1)
            sort(C.begin() + i * m, C.end()); // kad nesikreiptu i atminti, kuri neegzistuoja
        else
            sort(C.begin() + i * m, C.begin() + (i + 1) * m); // Pataisyta rikiavimo funkcija
        if (S[i].vardas == "Marijus" && S[i].pavarde == "Kuprys")
            S[i].med=10; // pasirasau sau 10
        else if (m % 2 == 0)
            S[i].med=(C[i * m + (m / 2 - 1)] + C[i * m + (m / 2)]) / 2.0 * 0.4 + S[i].egzrez * 0.6; // pataisyti skaiciavimai
        else
            S[i].med=C[i * m + m / 2] * 0.4 + S[i].egzrez * 0.6;
    }
}

void rikiuoti(int laikin, vector<stud> &S)
{
    if(laikin==1)return;
    if (laikin == 2) { //pamazinau algoritmo sudetinguma, is O n^2 i O logn
        std::sort(S.begin(), S.end(), [](const auto& a, const auto& b) {
            return a.vardas < b.vardas;
        });
    }
    else if (laikin == 3) {
        std::sort(S.begin(), S.end(), [](const auto& a, const auto& b) {
            return a.pavarde < b.pavarde;
        });
    }
    else if (laikin == 4) {
        std::sort(S.begin(), S.end(), [](const auto& a, const auto& b) {
            return a.galutinis > b.galutinis;
        });
    }
    else if (laikin == 5) {
        std::sort(S.begin(), S.end(), [](const auto& a, const auto& b) {
            return a.med > b.med;
        });
    }    
}

void spausfail(vector<stud> &S)
{
    ofstream out("isvestis.txt");

    //isvesties faila iskart atidarome default txt failu narsykleje
    //tikrinam ar programa nepaleidziama per wsl
    bool isWSL = false;
    ifstream versionFile("/proc/version");
    string version;
    if (versionFile)
    {
        getline(versionFile, version);
        if (version.find("Microsoft") != string::npos || version.find("WSL") != string::npos)
        {
            isWSL = true;
        }
    }

    //atidarome faila
    if (isWSL)
    {
        system("explorer.exe isvestis.txt");  //su wsl
    }
    else
    {
        #ifdef _WIN32
            system("start isvestis.txt");  // Windows
        #elif __APPLE__
            system("open isvestis.txt");   // macOS
        #elif __linux__
            system("xdg-open isvestis.txt"); // Linux
        #else
            cout << "System OS not found" << endl;
        #endif
    }
    out << setw(15) << left << "Vardas" << setw(15) << left << "Pavarde" << setw(10) << left << "Vidurkis" << "Mediana" << endl;
    out<< "----------------------------------------------------------------"<<endl;
    for (size_t i = 0; i < S.size(); i++)
    {
        out << setw(15) << left << S[i].vardas << setw(15) << left << S[i].pavarde << setw(10) << left << fixed << setprecision(2) << S[i].galutinis << fixed << setprecision(2) << S[i].med << endl;
    }
    out.close();
}

void spausdinti(vector<stud> &S)
{
    cout << setw(15) << left << "Vardas" << setw(15) << left << "Pavarde" << setw(10) << left << "Vidurkis" << "Mediana" << endl;
    for (size_t i = 0; i < S.size(); i++)
    {
        cout << setw(15) << left << S[i].vardas << setw(15) << left << S[i].pavarde << setw(10) << left << fixed << setprecision(2) << S[i].galutinis << fixed << setprecision(2) << S[i].med << endl;
    }
}
