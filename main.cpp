//pagrindine funkcija, kuri jungia visus kitus failus
#include "mylib.h"
#include "programaMasyvai.cpp"

int main() //is esmes pagrindinio meniu funkcija
{
    cout<<"Pazymiu surasymo studentams programa (PSSP)"<<endl;
    cout<<"-----------------------------------------------------------------------------------"<<endl;
    cout<<"Produkta kure Marijus Kuprys"<<endl;
    cout<<"Kopijuoti ar plagijuoti draudziama"<<endl;
    cout<<"Isbandant koda uz jusu duomenis kurejai neatsako"<<endl;
    cout<<"-----------------------------------------------------------------------------------"<<endl;
    cout<<'\n'<<endl;
    cout<<"Kokia versija norite pasirinkti?"<<endl;
    cout<<"1-pasirinkti versija su masyvais"<<endl;
    cout<<"2-pasirinkti versija su vektoriais"<<endl;
    cout<<"3-pasirinkti misria versija"<<endl;
    int temp;
    cin>>temp;
    if(temp==1)
    {
        pasirinkimai();
        cin>>temp;
        masyvai(temp);
    }
    else if(temp==2)
    {
        pasirinkimai();
        cin>>temp;
    }
    else
    {
        if(temp!=3) cout<<"Ivedete klaidinga pasirinkimo numeri, aktyvuosime misria versija"<<endl;
        pasirinkimai();
    }
    cout<<'\n'<<endl;
    cout<<"Aciu, kad naudojotes mano programa"<<endl;
    return 0;
}