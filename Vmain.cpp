#include "programaVektoriai.cpp"

int vektoriai(int TEMP)
{
    vector<stud> S, nuskriaustieji, rimtuoliai;

    if (TEMP == 1)
        vektoriaiRanka(S);
    else if (TEMP == 2)
        pusRandVek(S);
    else if (TEMP == 4)
        skaityk(S);
    else if (TEMP == 5)
        generuotif();//failu generavimas, kuriam nereikalingas jokio studento ivedimas
    else
    {
        if (TEMP != 3)
            cout << "Pasirinkote klaidingai, aktyvuosime visu duomenu generavima..." << endl;
        visRandVek(S);
    }
    if (TEMP!=5) //jei nepasirinktas failu generavimas, programa vykdoma kaip iprasta
    {
        vidurk(S);
        median(S);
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
        padalinti(S, nuskriaustieji, rimtuoliai);
        if(TEMP!=4)spausdinti(S);
        else spausfail(nuskriaustieji, rimtuoliai);
    }
    S.clear();
    return 0; //kazka grazinu, nes reikia kazka grazinti. Manau su 0 bus maziausia problemu.
}