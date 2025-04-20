#include "mylib.h"
#include "structs.h"
#include "programaMasyvai.cpp"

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
