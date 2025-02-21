#include "mylib.h"

struct stud
{
    string vardas, pavarde, ndpaz; //ndpaz saugau kaip string, kad galima butu patogiai nutraukti cikla
    int egzrez;
};

void nuskaitymas(stud S[], int n, int C[])
{
    cout << "Ar norite vesti visus duomenis ranka?[y/n]:" << endl;
    string temp;
    cin >> temp;
    if (temp == "y")
    {
        int i = 0;
        cout << "Iveskite studento varda (arba 'n', jei ivedete visus studentu duomenis):" << endl;
        cin >> S[i].vardas; // reikia saugoti vector tipo atmintyje, nuskaitome strukturoje
        while (S[i].vardas != "n"&&i!=n)//kol nevirsytas ivedimu limitas arba nenutrauktas ciklas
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
            cout << "Iveskite studento namu darbu pazymius, po kiekvieno spauskite enter, kai ivesite visus iveskite n:" << endl;
            for(int j=0;j<10;j++)//nereikia loop su i kintamuoju, nes tai tvarko while loopas
            {
                cin>>S[i].ndpaz;
                if(arskaicius(S[i].ndpaz)==true||S[i].ndpaz=="10") //jei skaicius ivestas teisingai, jis ivedamas i pazymiu masyva
                {
                    int z=0;
                    if(S[i].ndpaz!="10")
                    {
                        for(char laikinas:S[i].ndpaz)//char kintamasis eina per string kintamaji
                        {
                            if(laikinas>='0'&&laikinas<='9') z = z * 10 + (laikinas - '0');
                        } 
                        C[i*j]=z; //pazymiu masyvas (i-studento indeksas, j-pazymio indeksas)
                    }
                    else C[i*j]=10;//apsauga kad char nenuskaitytu "10" kaip 1 ir 0
                }
                else {
                    cout<<"Ivedete klaidingus duomenis, ar norite baigti namu darbu pazymiu ivedima?[y/n]:";
                    cin>>temp;
                    if(temp=="y")break;
                    else cout<<"Galite testi ivedima"<<endl;
                }
            }
            //egzamino rezultatu ivedimas
            cout << "Iveskite studento egzamino rezultata:";
            string egzrez;//laikinas kintamasis nuskaitymui, kad butu ivesti teisingi simboliai
            cin >> egzrez;
            while (temp=="y")//nesibaigiantis ciklas, kad ivedus klaidingai galima butu vest is naujo
            {
                if(arskaicius(egzrez)==true||egzrez=="10")
                {
                    int z=0;
                    if(egzrez!="10")
                    {
                        for(char laikinas:egzrez)//char kintamasis eina per string kintamaji
                        {
                            if(laikinas>='0'&&laikinas<='9') z = z * 10 + (laikinas - '0');//konvertavimas i integeri
                        } 
                    S[i].egzrez=z; //pazymiu masyvas (i-studento indeksas, j-pazymio indeksas)
                    }
                    else S[i].egzrez=10;
                    break;
                }
                else cerr<<"Ivedete neteisingo formato skaiciu, bandykite is naujo:"<<endl;
            }
            i++;
        }
    }
    else
    {
        cout << "Ar noretumete sugeneruoti TIK studentu namu darbu pazymius?[y/n]:" << endl;
        cin>>temp;
        if (temp == "y")
        {
        }
        else
        {
            cout << "Ar norite sugeneruoti visus duomenis (studentu vardus, pavardes ir pazymius)?[y/n]:" << endl;
            cin>>temp;
            if (temp == "y")
            {
            }
            else
            {
                cout << "Ar norite baigti darba?[y/n]:" << endl;
                cin >> temp;
                if (temp == "y")
                    return; // uzbaigia void funkcija, grazina
                else
                    nuskaitymas(S, n, C); // rekursija, jei destytojas pasirinko ne tai, ka norejo ir noretu pakeisti
            }
        }
    }
}

int main()
{
    int n;
    cout << "Kiek studentu turite?:";
    cin >> n;
    stud *S = new stud[n];
    int *C=new int[n*10];//10 - nd pazymiu skaicius
    nuskaitymas(S, n, C);
    delete[] S;
    return 0;
}
