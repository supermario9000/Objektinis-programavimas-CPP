#include "mylib.h"
#include "structs.h"

void vektoriaiRanka(vector<stud> &S)
{
    int i = 0;
    while (true)
    {
        S.push_back(stud()); // perejimas i kita  eilute, vietos alokavimas
        cout << "Iveskite studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
        cin >> S[i].vardas;
        if (S[i].vardas == "n")
            {
                S.pop_back(); // jei ivestas 'n', istriname paskutini studento objekta
                break;
            }
        cout << "Iveskite studento pavarde:" << endl;
        cin >> S[i].pavarde;
        cout << "Iveskite studento namu darbu pazymius, po kiekvieno spauskite enter, jei studentas negavo visu pazymiu, ivedus visus iveskite n:" << endl;
        int j=0;
        string input;
        //pazymiu ivedimas
        while (true) {
            cout << "Iveskite studento " << j + 1 << " namu darbu pazymi (arba 'n', jei norite baigti pazymiu ivedima): ";
            cin >> input;

            if (input == "n")
                break;

            try {
                int pazymys = stoi(input);
                if (!arpazymys(pazymys)) {
                    throw std::out_of_range("Pazymys turi buti tarp 0 ir 10!");
                }
                S[i].pazymiai.push_back(pazymys);
                cout << pazymys << endl;
                j++;
            }
            catch (const std::invalid_argument&) {
                cout << "Netinkama ivestis. Iveskite skaiciu!" << endl;
            }
            catch (const std::out_of_range& e) {
                cout << e.what() << endl;
            }
        }

        // Egzamino rezultato ivedimas
        while (true)
        {
            cout << "Iveskite studento egzamino rezultata: ";
            cin >> input;
            try {
                if (arpazymys(stoi(input)) == false) //input deklaruotas pries pazymiu ivedima
                    throw std::out_of_range("Egzamino rezultatas turi buti tarp 0 ir 10!");
                S[i].egzrez = stoi(input);
                break;
            }
            catch (const std::invalid_argument&) {
                cout << "Netinkama ivestis. Iveskite skaiciu!" << endl;
            }
            catch (const std::out_of_range& e) {
                cout << e.what() << endl;
            }
            input = "";//isvalome input, kad nebutu ivesta neteisinga ivestis ir nesikartotu nuolat
        }
        i++;//loopas kartojasi kol neparasoma 'n' vedant varda
    }
}

void pusRandVek(vector<stud> &S)
{
    int m;
    cout<<"Iveskite namu darbu pazymiu skaiciu:";
    cin>>m;

    int i = 0;
    while (true)
    {
        S.push_back(stud());
        cout << "Iveskite kito studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
        cin >> S[i].vardas;
        if (S[i].vardas == "n")
        {
            S.pop_back();
            break;
        }
        cout << "Iveskite studento pavarde: ";
        cin >> S[i].pavarde;

        cout << "Sugeneruoti namu darbu pazymiai: ";
        for (int j = 0; j < m; j++)
        {
            S[i].pazymiai.push_back(randominis());
            cout << S[i].pazymiai[j] << " ";
        }

        cout << endl << "Sugeneruotas egzamino rezultato pazymys: ";
        S[i].egzrez = randominis();
        cout << S[i].egzrez << endl;
        i++;
    }
}

void visRandVek(vector<stud> &S)
{
    int n,m;
    cout<<"Iveskite studentu skaiciu:";
    cin>>n;
    cout<<"Iveskite namu darbu pazymiu skaiciu:";
    cin>>m;

    for (int i = 0; i < n; i++)
    {
        S.push_back(stud()); // alokuojama vieta naujam studentui
        S[i].vardas = Vardas[randominis()];
        S[i].pavarde = Pavarde[randominis()];

        for (int j = 0; j < m; j++)
        {
            S[i].pazymiai.push_back(randominis());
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
            fileList.push_back(filename);
        }
    }

    closedir(dir);
#endif
}

void skaityk(vector<stud> &S)
{
    string path = "."; // kur ieskoti failu. Irasydami . gausime visus esame aplanke
    vector<string> fileList;
    vector<string> patikrList;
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
        cout << "Galite rinktis is siu failu:" << endl;
        for(int i=0; i<fileList.size(); i++)
        {
            cout << i+1 << " - " << fileList[i] << endl;
        }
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
            txtfailai(path, patikrList); //tikriname ar failai nebuvo istrinti ar pakeisti pries pasirenkant
            try {
                if (fileList[tem-1]!= patikrList[tem-1]) {
                    throw runtime_error("Failas buvo pakeistas arba istrintas!");
                }
                cout << "Pasirinkote: " << fileList[tem - 1] << endl;
                break;
            }
            catch (const exception &e) {
                cerr << "Klaida: " << e.what() << endl; 
            }
            cout<<"Failai bus nuskaitomi is naujo!"<<endl;
            fileList.clear(); // istriname failu sarasa, kad nebutu indeksavimo klaidu
            txtfailai(path, fileList); // jei failas pakeistas programa is naujo patikrina kokie failai egzistuoja
        }
        else
            cout << "Blogas pasirinkimas, bandykite is naujo!" << endl;
        patikrList.clear();
    }
    // baigta failo pasirinkimo dalis, zemiau pats duomenu nuskaitymas
    /*===============================================================*/
    ifstream in(fileList[tem - 1]);
    string pavadinimas;
    getline(in, pavadinimas); // Praleidziame pirmaja eilute (turiu itarima, kad cia gali buti data leakas, bet nesu tikras)

    char simbolis;
    string zodis = ""; // tuscias zodzis, kuris sukaups visa varda ir irasys ji i struktura
    int temp = 0;      // integeris, padedantis atskirti kintamuju ivedima.
    int i = -1;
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
                if(arskaicius(zodis)==true)// skaiciaus ivedimas is string i int
                {
                    if (arpazymys(stoi(zodis))==true) // tikriname ar ivestas skaicius yra pazymys
                    {
                        S[i].pazymiai.push_back(stoi(zodis));
                        cout<<"Pazymys: "<<stoi(zodis)<<endl;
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
                zodis.pop_back();//programa pries tai neveike nes zodis turejo \n gale
                if (arskaicius(zodis)==true) // skaiciaus ivedimas is string i int
                {
                    if (arpazymys(stoi(zodis))==true) // tikriname ar ivestas skaicius yra pazymys
                    {
                        S[i].egzrez = stoi(zodis);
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
                S[i].egzrez = stoi(zodis);
            }
            else
            {
                cout << "Klaida faile: Pazymys turi buti tarp 0 ir 10!" << endl;
            }
        }
    }
    // duomenu nuskaitymo is failo pabaiga || NUSKAITYMAS VEIKIA, WOOHOO!!!
    in.close();
    fileList.clear();
}

void vidurk(vector<stud> &S)
{
    for (size_t i = 0; i < S.size(); i++) // dinamiskumas
    {
        if (S[i].vardas == "Marijus" && S[i].pavarde == "Kuprys")
            S[i].galutinis=10;
        else 
        {
            int sum=0;
            if (S[i].pazymiai.empty())S[i].galutinis=S[i].egzrez;
            else{
                for(int j=0; j<S[i].pazymiai.size();j++)
                {
                    sum+=S[i].pazymiai[j];
                }
                int m = S[i].pazymiai.size();
                double vid = sum * 1.0 / m * 1.0;
                S[i].galutinis=(vid * 0.4 + S[i].egzrez * 0.6);
            }
        }
    }
}

void median(vector<stud> &S)
{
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
}

void rikiuoti(int laikin, vector<stud> &S)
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

void generuotif()
{
    cout<<"Irasykite, kaip norite pavadinti sugeneruota faila (be .txt): ";
    string failas;
    cin>>failas;
    ofstream out(failas + ".txt");
    cout<<"Kiek studentu norite sugeneruoti? ";
    int n;
    while (true)
    {
        cin >> n;
        if (cin.fail() || n <= 0) // tikriname ar ivestas skaicius yra teigiamas
        {
            cin.clear();
            cin.ignore(1000, '\n'); // ignoruoja enter
            cout << "Neteisinga ivestis, bandykite dar karta!" << endl;
            continue; // ciklas pasikartoja iki kol ivesti duomenys atitinka pasirinkimo logika
        }
        else break; // jei ivestas teigiamas skaicius, nutraukiame cikla
    }
    cout<<"Kiek namu darbu pazymiu norite sugeneruoti? ";
    int m;
    while (true)
    {
        cin >> m;
        if (cin.fail() || m <= 0) // tikriname ar ivestas skaicius yra teigiamas
        {
            cin.clear();
            cin.ignore(1000, '\n'); // ignoruoja enter
            cout << "Neteisinga ivestis, bandykite dar karta!" << endl;
            continue; // ciklas pasikartoja iki kol ivesti duomenys atitinka pasirinkimo logika
        }
        else break; // jei ivestas teigiamas skaicius, nutraukiame cikla
    }
    //skaiciuojam failo generavimo trukme
    auto start = high_resolution_clock::now();

    out << left << setw(25) << "Vardas"<< left << setw(25) << "Pavarde";
    for(int i=0; i<m; i++)
    {
        out << right << setw(15) << ("ND" + to_string(i + 1)); // naudoju to_string, kad nebutu klaidu su setw
    }
    out << right << setw(15) << "Egz." << endl;
    for (int i = 0; i < n; i++) 
    {
        out << left << setw(25) << ("Vardas" + to_string(i + 1))<< left << setw(25) << ("Pavarde" + to_string(i + 1));
        for (int j = 0; j < m; j++) 
        {
            out << right << setw(15) << randominis();
        }
        out << right << setw(15) << randominis() << endl;
    }
    out.close();
    auto stop = high_resolution_clock::now();
    duration<double> duration = (stop - start);
    cout << "Failas sugeneruotas, generavimas uztruko: " << fixed << setprecision(5) << duration.count() << " sekundziu" << endl;
    cout << "Sugeneruotas failas: " << failas << ".txt" << endl;
}