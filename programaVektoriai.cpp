#include "mylib.h"

struct studs
{
    string vardas, pavarde, ndpaz;
    int egzrez;
};
//Sis kodas gan panasus i masyvu koda, bet as taip supratau, kad sitaip turi gautis
void vektoriaiRanka(vector<studs> &S, int n, int m, vector<int> &C, vector<int> &sum)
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
            cin >> S[i].ndpaz;
            if (arskaicius(S[i].ndpaz) || S[i].ndpaz == "10")
            {
                int z = 0;
                if (S[i].ndpaz != "10")
                {
                    for (char laikinas : S[i].ndpaz)
                    {
                        if (laikinas >= '0' && laikinas <= '9')
                            z = z * 10 + (laikinas - '0');
                    }
                    C[i * m + j] = z;
                }
                else
                {
                    C[i * m + j] = 10;
                }
                sum[i] += C[i * m + j];
            }
            else
            {
                cout << "Ivedete klaidingus duomenis, ar norite baigti namu darbu pazymiu ivedima?[y/n]: ";
                string temp;
                cin >> temp;
                if (temp == "y")
                    break;
                else
                {
                    cout << "Galite testi ivedima" << endl;
                    j--; // jei blogai ivede gali sugrizti
                }
            }
        }

        // Egzamino rezultato ivedimas
        cout << "Iveskite studento egzamino rezultata:" << endl;
        string egzrez;
        cin >> egzrez;
        while (true)
        {
            if (arskaicius(egzrez) || egzrez == "10")
            {
                int z = 0;
                if (egzrez != "10")
                {
                    for (char laikinas : egzrez)
                    {
                        if (laikinas >= '0' && laikinas <= '9')
                            z = z * 10 + (laikinas - '0');
                    }
                    S[i].egzrez = z;
                }
                else
                {
                    S[i].egzrez = 10;
                }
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

void pusRandVek(vector<studs> &S, int n, int m, vector<int> &C, vector<int> &sum)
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

void visRandVek(vector<studs> &S, int n, int m, vector<int> &C, vector<int> &sum)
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

void vidurk(vector<studs> &S, int m, vector<int> &sum, vector<double> &galutinis)
{
    for (size_t i = 0; i < S.size(); i++)
    {
        if (m == 0)
            galutinis.push_back(S[i].egzrez);
        else
        {
            double vid = sum[i] * 1.0 / m;
            galutinis.push_back(vid * 0.4 + S[i].egzrez * 0.6);
        }
    }
}

void median(vector<int> &C, int m, vector<double> &med, vector<studs> &S)
{
    for (size_t i = 0; i < C.size(); i++)
    {
        sort(C.begin(), C.end());
        if (m % 2 == 0)
            med.push_back((C[i * (m / 2 - 1)] + C[i * (m / 2)]) / 2.0 * 0.4 + S[i].egzrez * 0.6);
        else
            med.push_back(C[i * m / 2] * 0.4 + S[i].egzrez * 0.6);
    }
}

void spausdinti(vector<studs> &S, vector<double> &galutinis, vector<double> &med)
{
    cout << setw(15) << left << "Vardas" << setw(15) << left << "Pavarde" << setw(7) << left << "Vidurkis" << setw(7) << left << "Mediana" << endl;
    for (size_t i = 0; i < S.size(); i++)
    {
        cout << setw(15) << left << S[i].vardas << setw(15) << left << S[i].pavarde << setw(7) << left << fixed << setprecision(2) << galutinis[i] << setw(9) << left << med[i] << endl;
    }
}

int vektoriai(int TEMP)
{
    int n, m;
    cout << "Kiek studentu turite?: ";
    cin >> n;
    if (n == 0)
    {
        cout << "Tai ka jus cia veikiate?" << endl;
        return 0;
    }
    vector<studs> S;
    cout << "Po kiek namu darbu pazymiu noresite suvesti studentams?: ";
    cin >> m;
    if (m == 0)
        cout << "Bus isvedamas vidurkis tik is egzamino (egzamino rezultatas = vidurkis). Mediana neskaiciuojama." << endl;
    vector<int> C; // dvimatis vektorius, jam priskirsiu daugiau vietos
    vector<int> sum;
    S.resize(n);
    C.resize(n * m);
    sum.resize(n);
    if (TEMP == 1)
        vektoriaiRanka(S, n, m, C, sum);
    else if (TEMP == 2)
        pusRandVek(S, n, m, C, sum);
    else
    {
        if (TEMP != 3)
            cout << "Pasirinkote klaidingai, aktyvuosime visu duomenu generavima..." << endl;
        visRandVek(S, n, m, C, sum);
    }
    vector<double> galutinis;
    vidurk(S, m, sum, galutinis);
    vector<double> med;
    if (m != 0)
        median(C, m, med, S);
    spausdinti(S, galutinis, med);
    S.clear();
    C.clear();
    sum.clear();
    return 1;
}
