#include "Supervizor.h"
using namespace std;

Supervizor::Supervizor(const string &n,const string &p,const string &cnp,const string &oras,const Data &d):Angajat(n,p,cnp,oras,d){}

float Supervizor::get_salariu() const{
    int bonus=bonus_fidelitate(2026);
    float salariu=4000+bonus+800;//salariu de baza 4000+cate bonusuri de 5% + 20% pt spor de conducere
    if(oras_domiciliu!="Bucuresti")
        salariu+=400;
    return salariu;
}

void Supervizor::afisare(ostream &dev) const{
    dev<<"Tip angajat: Supervizor\n";
    dev<<"Id: "<<ID<<"\nNume: "<<nume<<"\nPrenume: "<<prenume<<"\n";
    dev<<"CNP: "<<CNP<<"\nOras_domiciliu: "<<oras_domiciliu<<"\n";
    dev<<"Data angajarii: "<<data_angajare<<"\n";
    dev<<"Salariu: "<<get_salariu()<<" RON\n";
}