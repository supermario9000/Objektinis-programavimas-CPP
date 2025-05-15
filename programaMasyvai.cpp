#include "mylib.h"
#include "structs.h"

void masyvaiRanka(stud S[], int n, int m, int C[], int sum[])
{
    int i = 0;
    while (true)
    {
        cout << "Iveskite studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
        cin >> S[i].vardas;
        if (S[i].vardas == "n")
            {
                S[i].vardas = ""; // kad nebutu 'n' iraso
                break;
            }
        cout << "Iveskite studento pavarde:" << endl;
        cin >> S[i].pavarde;
        cout << "Iveskite studento namu darbu pazymius, po kiekvieno spauskite enter, jei studentas negavo visu pazymiu, ivedus visus iveskite n:" << endl;
        int j=0;
        //pazymiu ivedimas
        while (true)
        {
            string input;//reikia dar paziuret ar deklaravimas nesukels problemu
            cout << "Iveskite studento " << j + 1 << " namu darbu pazymi (arba 'n', jei norite baigti pazymiu ivedima): ";
            cin >> input;
            if (input == "n");
                break;
            try {
                if (arpazymys(stoi(input)) == false)
                    {
                        throw std::out_of_range("Pazymys turi buti tarp 0 ir 10!");
                        j--;
                    }
                else S[i].pazymiai[j] = stoi(input);
            }
            catch (const std::invalid_argument&) {
                cout << "Netinkama ivestis. Iveskite skaiciu!" << endl;
            }
            j++;
        }

        // Egzamino rezultato ivedimas
        while (true)
        {
            string input;
            cout << "Iveskite studento egzamino rezultata: ";
            cin >> input;
            try {
                if (arpazymys(stoi(input)) == false)
                    throw std::out_of_range("Egzamino rezultatas turi buti tarp 0 ir 10!");
                S[i].egzrez = stoi(input);
                break;
            }
            catch (const std::invalid_argument&) {
                cout << "Netinkama ivestis. Iveskite skaiciu!" << endl;
            }
        }
        i++;//loopas kartojasi kol neparasoma 'n'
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
    cout << setw(15) << left << "Vardas " << setw(15) << left << "Pavarde " << setw(10) << left << "Vidurkis " << "Mediana" << endl;
    for (int i = 0; i < n; i++)
    {
        if (S[i].vardas == "n")
            break;
        cout << setw(15) << left << S[i].vardas << setw(15) << left << S[i].pavarde << setw(10) << left << fixed << setprecision(2) << galutinis[i] << med[i] << endl;
    }
}
