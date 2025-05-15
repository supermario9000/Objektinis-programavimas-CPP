// pagrindine funkcija, kuri jungia visus kitus failus
//ja galima vadinti ir misria programa
#include "Mmain.cpp"
#include "Vmain.cpp"

int main() // is esmes pagrindinio meniu funkcija
{
    cout << "Pazymiu surasymo studentams programa (PSSP)" << endl;
    cout << "-----------------------------------------------------------------------------------" << endl;
    cout << "Produkta kure Marijus Kuprys" << endl;
    cout << "Kopijuoti ar plagijuoti draudziama" << endl;
    cout << "Isbandant koda uz jusu duomenis ir failus kurejai neatsako" << endl;
    cout << "Tokiu atveju jei jusu irenginys bus uzkrestas virusu, kurejai neatsako"<<endl;
    cout << "-----------------------------------------------------------------------------------" << endl;
    cout << '\n'
         << endl;
    cout << "Kokia versija norite pasirinkti?" << endl;
    cout << "1-pasirinkti versija su masyvais" << endl;
    cout << "2-pasirinkti versija su vektoriais" << endl;
    int temp;
    cin >> temp;//isskirstau programa i 2 dalis
    if (temp == 1)
    {
        if (temp != 1 || temp != 2)
            cout << "Ivedete klaidinga pasirinkimo numeri, aktyvuosime pirmaja versija" << endl;
        pasirinkimai();
        cin >> temp;
        masyvai(temp);
    }
    else if (temp == 2)
    {
        pasirinkimai();
        cout<<"4 - duomenu ivestis ir isvedimas is failu"<<endl;
        cout<<"5 - failu su studentu rezultatais generavimas"<<endl;
        cin >> temp;
        vektoriai(temp);
    }
    cout << '\n'
         << endl;
    cout << "Aciu, kad naudojotes mano programa" << endl;
    cout << "Ar patiko?[y/n]:";
    char temporarinis;
    cin >> temporarinis;//kad programa iskart neuzsidarytu
    return 0;
}