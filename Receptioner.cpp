#include "Receptioner.h"
using namespace std;

Receptioner::Receptioner(const string &n,const string &p, const string &cnp,const string &oras,const Data &d):Angajat(n,p,cnp,oras,d){}

float Receptioner::get_salariu() const{
    int bonus=bonus_fidelitate(2026);
    float salariu=4000+bonus;//salariu de baza 4000+cate bonusuri de 5%
    if(oras_domiciliu!="Bucuresti")
        salariu+=400;
    return salariu;
}

void Receptioner::afisare(ostream &dev) const{
    dev<<"Tip angajat: Receptioner\n";
    dev<<"Id: "<<ID<<"\nNume: "<<nume<<"\nPrenume: "<<prenume<<"\n";
    dev<<"CNP: "<<CNP<<"\nOras_domiciliu: "<<oras_domiciliu<<"\n";
    dev<<"Data angajarii: "<<data_angajare<<"\n";
    dev<<"Salariu: "<<get_salariu()<<" RON";
    dev<<"\nExista "<<ID_cerere_reparatie.size()<<" cereri.";
    dev<<"\nLista cu ID-urile cererilor de reparatii: ";
    set<unsigned int>::const_iterator it=ID_cerere_reparatie.begin();
    while(it!=ID_cerere_reparatie.end())
        {
            dev<<*it<<" ";
            it++;
        }
    dev<<"\n";
}

void Receptioner::adauga_cerere(unsigned int id){
    ID_cerere_reparatie.insert(id);
}

int Receptioner::get_nr_cereri_inregistrate() const{
    return ID_cerere_reparatie.size();
}