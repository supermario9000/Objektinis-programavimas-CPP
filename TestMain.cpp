#include "programaTests.cpp"

//sis kodas skirtas testavimo uzduotims atlikti.
//kol kas jis naudojamas tik laiko skaiciavimui.

int testai(int TEMP)
{
    if(TEMP==1)
    {
        cout<<"Kiek bandymu norite atlikti?: ";
        int bandymai;
        cin>>bandymai;
        cout<<"\n"<<"Bus generuojami 5 failai: is 1,000; 10,000; 100,000; 1,000,000; 10,000,000 studentu"<<endl;
        for(int i=0; i<bandymai; i++)
        {
            int count=1;
            for(int j=0; j<5; j++)
            {
                startTimer(); // pradedame laiko skaiciavima
                autogeneruotif(1000*count); // generuojame failus
                stopTimer(); // sustabdome laiko skaiciavima
                count*=10; // kiekviena karta padidiname studentu skaiciu 10 kartu
            }
        }
    }
    else if (TEMP==2)
    {
        cout<<"Bus testuojami skirtingu tipu konteinereiai (vector, deque, list)\n";
        cout<<"Kaip noresite surikiuoti nuskaitytus duomenis?\n";
        rpasirink();// rikiavimo pasirinkimai
        int laikin;
        cin>>laikin;
        cout<<"Bus testuojami 5 failai: is 1,000; 10,000; 100,000; 1,000,000; 10,000,000 studentu\n"<<endl;
        cout<<"Testuosime failu skaitymo, rusiavimo ir paskirstymo laikus su skirtingais konteineriais."<<endl;
        for(int i=0; i<1; i++)//atliekamas tik 1 bandymas
        {
            int count=1;
            for(int j=0; j<5; j++)//bandymas atliekamas su 5 failais
            {
                cout<<"Testuojamas failas: stud"<<1000*count<<".txt"<<endl;
                cout<<"Testuojamas konteinerio tipas: vector"<<endl;
                vector<stud> S, nuskriaustieji, rimtuoliai;
                testFunc1(laikin, count, S, nuskriaustieji, rimtuoliai);//universaliu konteineriu funkcija, 
                cout<<"Testuojamas konteinerio tipas: deque"<<endl;
                deque<stud> S1, nuskriaustieji1, rimtuoliai1;
                testFunc1(laikin, count, S1, nuskriaustieji1, rimtuoliai1);
                if(count<=100)//skaitant 1,000,000 studentu faila list konteineriu uztrunkama labai daug laiko (virs 30 min.)
                {
                    cout<<"Testuojamas konteinerio tipas: list"<<endl;
                    list<stud> S2, nuskriaustieji2, rimtuoliai2;
                    testFunc1(laikin, count, S2, nuskriaustieji2, rimtuoliai2);
                }
                //testavimas kartosis su visais sugeneruotais failais.
                count*=10; // kiekviena karta padidiname studentu skaiciu 10 kartu
            }
        }
    }
    else if (TEMP==3)
    {
        cout<<"Bus testuojami 5 failai: is 1,000; 10,000; 100,000; 1,000,000; 10,000,000 studentu\n"<<endl;
        cout<<"Testuosime failu paskirstymo strategijas. "<<endl;
        for(int i=0; i<1; i++)//atliekamas tik 1 bandymas
        {
            int count=1;
            for(int j=0; j<5; j++)//bandymas atliekamas su 5 failais
            {
                cout<<"Testuojamas failas: stud"<<1000*count<<".txt"<<endl;
                cout<<"Testuojamas konteinerio tipas: vector"<<endl;
                vector<stud> S, nuskriaustieji, rimtuoliai;
                testFunc2(count, S, nuskriaustieji, rimtuoliai);//universaliu konteineriu funkcija, 
                cout<<"Testuojamas konteinerio tipas: deque"<<endl;
                deque<stud> S1, nuskriaustieji1, rimtuoliai1;
                testFunc2(count, S1, nuskriaustieji1, rimtuoliai1);
                if(count<=100)//skaitant 1,000,000 studentu faila list konteineriu uztrunkama labai daug laiko (virs 30 min.)
                {
                    cout<<"Testuojamas konteinerio tipas: list"<<endl;
                    list<stud> S2, nuskriaustieji2, rimtuoliai2;
                    testFunc2(count, S2, nuskriaustieji2, rimtuoliai2);
                }
                //testavimas kartosis su visais sugeneruotais failais.
                count*=10; // kiekviena karta padidiname studentu skaiciu 10 kartu
            }
        }
    }
    return 0;
}
