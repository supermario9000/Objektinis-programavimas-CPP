#include "mylib.h"
#include "programaVektoriai.cpp"

int vektoriai(int TEMP)
{
    int n, m;
    vector<stud> S;
    vector<int> C; // dvimatis vektorius, jam priskirsiu daugiau vietos
    vector<int> sum;
    if (TEMP != 4)
    {
        cout << "Kiek studentu turite?: ";
        cin >> n;
        if (n == 0)
        {
            cout << "Tai ka jus cia veikiate?" << endl;
            return 1; // kad programa is karto neuzsidarytu
        }
        cout << "Po kiek namu darbu pazymiu noresite suvesti studentams?: ";
        cin >> m;
        if (m == 0)
            cout << "Bus isvedamas vidurkis tik is egzamino (egzamino rezultatas = vidurkis). Mediana neskaiciuojama." << endl;
        S.resize(n);
        C.resize(n * m); // nedarau vektoriu vektoriaus, nes toks vietos priskyrimas paprasciau suprantamas
        sum.resize(n);
    }

    if (TEMP == 1)
        vektoriaiRanka(S, n, m, C, sum);
    else if (TEMP == 2)
        pusRandVek(S, n, m, C, sum);
    else if (TEMP == 4)
        skaityk(S, C, sum,m);
    else
    {
        if (TEMP != 3)
            cout << "Pasirinkote klaidingai, aktyvuosime visu duomenu generavima..." << endl;
        visRandVek(S, n, m, C, sum);
    }
    vidurk(S, m, sum);
    if (m != 0)
        median(C, m, S);
    cout<<"Kaip noresite surikiuoti duomenis?:"<<endl;
    cout<<"1 - nerikiuoti"<<endl;
    cout<<"2 - pagal varda"<<endl;
    cout<<"3 - pagal pavarde"<<endl;
    cout<<"4 - pagal Vid galutini rezultata"<<endl;
    cout<<"5 - pagal Med galutini rezultata"<<endl;
    int laikin;
    cin>>laikin;
    if(laikin>5||cin.fail()) 
    {
        cout<<"Pasirinkote klaidingai, duomenys nebus rikiuojami"<<endl;
        laikin=1;
    }
    rikiuoti(laikin, S);
    if(TEMP!=4)spausdinti(S);
    else spausfail(S);
    S.clear();
    C.clear();
    sum.clear();
    return 0; //grazinu 0, nes neleidzia nieko negrazinti (veikia ir su kitais vienetais)
}