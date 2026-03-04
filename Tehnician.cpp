#include "Tehnician.h"
using namespace std;

Tehnician::Tehnician(const string &n,const string &p, const string &cnp,const string &oras,const Data &d,const set<pair<string,string>>&spec):Angajat(n,p,cnp,oras,d),specializari(spec){}

float Tehnician::get_salariu() const{
    int bonus=bonus_fidelitate(2026);
    float salariu=4000+bonus;//salariu de baza 4000+cate bonusuri de 5%
    if(oras_domiciliu!="Bucuresti")
        salariu+=400;
    salariu+=0.02*suma_reparatii;
    return salariu;
}

void Tehnician::afisare(ostream &dev) const{
    dev<<"Tip angajat: Tehnician\n";
    dev<<"Id: "<<ID<<"\nNume: "<<nume<<"\nPrenume: "<<prenume<<"\n";
    dev<<"CNP: "<<CNP<<"\nOras_domiciliu: "<<oras_domiciliu<<"\n";
    dev<<"Data angajarii: "<<data_angajare<<"\n";
    dev<<"Salariu: "<<get_salariu()<<" RON";
    dev<<"\nAcest tehnician are "<<specializari.size()<<" specializari.";
    dev<<"\nLista cu perechile (tip,marca) pe care le poate repara: ";
    set<pair<string,string>>::const_iterator it=specializari.begin();
    while(it!=specializari.end())
        {
            dev<<(*it).first<<" "<<(*it).second<<" ";
            it++;
        }
    dev<<"\n";
    dev<<"Cereri active curente: "<<cereri_active<<", cu o durata de "<<durata_totala_cereri<<" secunde\n";
}

void Tehnician::adauga_specializare(const string &tip,const string &marca){
    specializari.insert({tip,marca});
}

void Tehnician::sterge_specializare(const string &tip,const string &marca){
    specializari.erase({tip,marca});
}

bool Tehnician::poate_repara(const string &tip,const string &marca) const{
    if(specializari.find({tip,marca})!=specializari.end())
        return 1;
    return 0;
}

void Tehnician::adauga_reparatie(float valoare){
    suma_reparatii+=valoare;
}

bool Tehnician::poate_prelua_cerere() const{
    return cereri_active<3;
}

void Tehnician::preia_cerere(int durata_estimata){
    
    if(poate_prelua_cerere())
        {
            cereri_active++;
            durata_totala_cereri+=durata_estimata;
        }
}

void Tehnician::finalizeaza_cerere(int durata_estimata){
    if(cereri_active<=0)
        return;
    cereri_active--;
    durata_totala_cereri-=durata_estimata;
    if(durata_totala_cereri<0)
        durata_totala_cereri=0;
}

int Tehnician::get_nr_cereri_active() const{
    return cereri_active;
}

int Tehnician::get_durata_totala_cereri() const{
    return durata_totala_cereri;
}