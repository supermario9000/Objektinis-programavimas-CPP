#include "autoTest.cpp"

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
        cout<<"Bus testuojami skirtingu tipu konteinereiai ";
        cout<<"Kiek bandymu norite atlikti?: ";
        int bandymai;
    }
    return 0;
}
