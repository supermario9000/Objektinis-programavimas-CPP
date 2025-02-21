#include "mylib.h"

struct stud
{
    string vardas, pavarde, ndpaz; // ndpaz saugau kaip string, kad galima butu patogiai nutraukti cikla
    int egzrez;
};

void masyvaiRanka(stud S[], int n, int m, int C[], int sum[])
{
    int i = 0;
    cout << "Iveskite studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
    cin >> S[i].vardas;                  // reikia saugoti vector tipo atmintyje, nuskaitome strukturoje
    while (S[i].vardas != "n" && i != n) // kol nevirsytas ivedimu limitas arba nenutrauktas ciklas
    {
        if (i > 0)
        {
            cout << "Iveskite kito studento varda (arba n, jei ivedete visus studentu duomenis):" << endl;
            cin >> S[i].vardas; // reikia saugoti vector tipo atmintyje, nuskaitome strukturoje
        }
        if (S[i].vardas == "n")
            break;
        cout << "Iveskite studento pavarde" << endl;
        cin >> S[i].pavarde; // reikia saugoti vector tipo atmintyje, nuskaitome strukturoje
        if (m != 0)
            cout << "Iveskite studento namu darbu pazymius, po kiekvieno spauskite enter, jei studentas negavo visu pazymiu, ivedus visus iveskite n:" << endl; // neisvedama eilute jei studentams nebuvo rasomi namu darbu pazymiai
        sum[i] = 0;
        for (int j = 0; j < m; j++) // nereikia loop su i kintamuoju, nes tai tvarko while loopas
        {
            cin >> S[i].ndpaz;
            if (arskaicius(S[i].ndpaz) == true || S[i].ndpaz == "10") // jei skaicius ivestas teisingai, jis ivedamas i pazymiu masyva
            {
                int z = 0;
                if (S[i].ndpaz != "10")
                {
                    for (char laikinas : S[i].ndpaz) // char kintamasis eina per string kintamaji
                    {
                        if (laikinas >= '0' && laikinas <= '9')
                            z = z * 10 + (laikinas - '0');
                    }
                    C[i * m + j] = z; // pazymiu masyvas (i-studento indeksas, j-pazymio indeksas)
                }
                else
                    C[i * m + j] = 10;  // apsauga kad char nenuskaitytu "10" kaip 1 ir 0
                sum[i] += C[i * m + j]; // iskart skaiciuojame pazymiu suma, kuria naudosime vidurkio skaiciavime
            }
            else
            {
                cout << "Ivedete klaidingus duomenis, ar norite baigti namu darbu pazymiu ivedima?[y/n]:";
                string temp;
                cin >> temp;
                if (temp == "y")
                    break;
                else
                {
                    cout << "Galite testi ivedima" << endl;
                    j--; // grazinam indeksa vienu atgal, kad ivestu teisinga skaiciu is naujo
                }
            }
        }
        // egzamino rezultatu ivedimas
        cout << "Iveskite studento egzamino rezultata:";
        string egzrez; // laikinas kintamasis nuskaitymui, kad butu ivesti teisingi simboliai
        cin >> egzrez;
        while (true) // nesibaigiantis ciklas, kad ivedus klaidingai galima butu vest is naujo
        {
            if (arskaicius(egzrez) == true || egzrez == "10")
            {
                int z = 0;
                if (egzrez != "10")
                {
                    for (char laikinas : egzrez) // char kintamasis eina per string kintamaji
                    {
                        if (laikinas >= '0' && laikinas <= '9')
                            z = z * 10 + (laikinas - '0'); // konvertavimas i integeri
                    }
                    S[i].egzrez = z; // pazymiu masyvas (i-studento indeksas, j-pazymio indeksas)
                }
                else
                    S[i].egzrez = 10;
                break;
            }
            else
            {
                cout << "Ivedete neteisingo formato skaiciu, bandykite is naujo:" << endl;
                cin >> egzrez;
            }
        }
        i++;
    }
}

void puseRandMas(stud S[], int n, int m, int C[], int sum[]) // puse random sugeneruotu reiksmiu masyvine versija
{
    int i = 0; // nusinulinu indeksa
    cout << "Iveskite studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
    cin >> S[i].vardas;
    for (int i = 0; i < n; i++)
    {
        if (i != 0)
        {
            cout << "Iveskite kito studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
            cin >> S[i].vardas;
        }
        cout << "Iveskite studento pavarde:" << endl;
        cin >> S[i].pavarde;
        cout << "Sugeneruoti namu darbu pazymiai:";
        for (int j = 0; j < m; j++)
        {
            C[i * m + j] = randominis();
            cout << C[i * m + j] << " ";
            sum[i] += C[i * m + j];
        }
        cout << endl
             << "Sugeneruotas egzamino rezultato pazymys:";
        S[i].egzrez = randominis();
        cout << S[i].egzrez << endl;
    }
}

void visRandMas(stud S[], int n, int m, int C[], int sum[])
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

void vidurkis(stud S[], int n, int m, int sum[], double galutinis[]) // vidurkio suskaiciavimo funkcija
{
    for (int i = 0; i < n; i++)
    {
        if (m == 0)
            galutinis[i] = S[i].egzrez;
        else
        {
            double vid;
            vid = (sum[i] * 1.0) / m; // skaiciuoja vidurki is tiek kiek turejo gauti pazymiu net jei studentas ju negavo
            galutinis[i] = vid * 0.4 + S[i].egzrez * 0.6;
        }
    }
}

// tikrinau funkcija, mediana tikrai surandama teisingai, tik keistai skiriasi nuo vidurkio po skaiciavimu
void mediana(int C[], int n, int m, double med[], stud S[]) // medianos apskaiciavimas (pasirodo reik rezultata padaugint is 0.4 ir pridet egzo rezultata)
{
    for (int i = 0; i < n; i++)
    {
        sort(C + i * m, C + i * m + m); // isrikiuoju masyva kiekvienam studentui
        if (m % 2 == 0)
        {
            med[i] = (C[i * m + (m / 2 - 1)] + C[i * m + (m / 2)]) / 2.0; // randu mediana jei pazymiu yra lyginis sk.
            med[i] = med[i] * 0.4 + S[i].egzrez * 0.6;                    // nelogiska, bet taip reikalauja
        }
        else
        {
            med[i] = 1.0 * C[i * m + (m / 2)]; // randu mediana jei pazymiu yra nelyginis sk.
            med[i] = med[i] * 0.4 + S[i].egzrez * 0.6;
        }
    }
}

void spausdinimas(stud S[], int n, double galutinis[], double med[])
{
    cout << setw(15) << left << "Vardas " << setw(15) << left << "Pavarde " << setw(7) << left << "Vidurkis " << setw(7) << left << "Mediana" << endl;
    for (int i = 0; i < n; i++)
    {
        if (S[i].vardas == "n")
            break;
        cout << setw(15) << left << S[i].vardas << setw(15) << left << S[i].pavarde << setw(7) << left << fixed << setprecision(2) << galutinis[i] << setw(9) << left << med[i] << endl;
    }
}

int masyvai(int TEMP)
{
    int n, m;
    cout << "Kiek studentu turite?:";
    cin >> n;
    if (n == 0)
    {
        cout << "Tai ka jus cia veikiate?" << endl;
        return 0;
    }
    stud *S = new stud[n];
    cout << "Po kiek namu darbu pazymiu noresite suvesti studentams?:";
    cin >> m;
    if (m == 0)
        cout << "Bus isvedamas vidurkis tik is egzamino (egzamino rezultatas = vidurkis). Mediana neskaiciuojama." << endl;
    int *C = new int[n * m]; // m - nd pazymiu skaicius
    int *sum = new int[n];   // studentu pazymiu suma
    if (TEMP == 1)
        masyvaiRanka(S, n, m, C, sum);
    else if (TEMP == 2)
        puseRandMas(S, n, m, C, sum);
    else
    {
        if (TEMP != 3)
            cout << "Pasirinkote klaidingai, aktyvuosime visu duomenu sugeneravima" << endl;
        visRandMas(S, n, m, C, sum);
    }
    double *galutinis = new double[n]; // vidurkiui saugoti
    vidurkis(S, n, m, sum, galutinis);
    double *med = new double[n];
    if (m != 0)
        mediana(C, n, m, med, S);
    spausdinimas(S, n, galutinis, med);
    delete[] S; // atminties atlaisvinimas
    delete[] C;
    delete[] sum;
    delete[] galutinis;
    delete[] med;
    return true;
}
