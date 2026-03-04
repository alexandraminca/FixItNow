#include "Cerere_reparatie.h"
using namespace std;

unsigned int Cerere_reparatie::ID_urm=1;

Cerere_reparatie::Cerere_reparatie(const string &t,const string &mar,const string &mod,int comp):tip(t),marca(mar),model(mod){
    ID=ID_urm;
    ID_urm++;
    status=IN_ASTEPTARE;
    if(comp==0) 
        status=INVALIDA;
    complexitate=comp;
}

void Cerere_reparatie::scade_durata(){
    if(status!=IN_LUCRU)
        return;
    if(durata_ramasa>0)
        durata_ramasa--;
    if(durata_ramasa==0)
        status=FINALIZATA;
}

void Cerere_reparatie::seteaza_tehnician(unsigned int id){
    if(este_valida())
    {
        ID_tehnician=id;
        status=ASIGNATA;
    }
}

void Cerere_reparatie::afisare(ostream &dev) const{
    dev<<"ID: "<<ID<<"\nTimestamp: "<<timestamp;
    if(aparat!=nullptr)
        aparat->afisare(dev);
    else 
        dev<<"Tipul aparatului: "<<tip<<"\nMarca: "<<marca<<"\nModel: "<<model<<"\nAparat nereparabil.\n";
    dev<<"Complexitate: "<<complexitate<<"\nDurata estimata de reparatie: "<<durata_estimata;
    dev<<"\nDurata ramasa: "<<durata_ramasa;
    dev<<"\nPret reparatie: "<<pret_reparatie<<"\nID tehnician: "<<ID_tehnician;
    dev<<"\nStatus: ";
    if(status==IN_ASTEPTARE) dev<<"in asteptare\n";
    else if(status==ASIGNATA) dev<<"asignata\n";
    else if(status==IN_LUCRU) dev<<"in lucru\n";
    else if(status==FINALIZATA) dev<<"finalizata\n";
    else dev<<"invalida\n";
}

ostream& operator<<(ostream &dev,const Cerere_reparatie &cr){
    cr.afisare(dev);
    return dev;
}

void Cerere_reparatie::calculeaza_detalii(shared_ptr<Electrocasnic> e,int an_curent){
    if(e==nullptr || complexitate==0)
        {
            status=INVALIDA; 
            return;
        }
    aparat=e;
    int vechime=an_curent-e->get_an_fabricatie();
    if(vechime<0) 
        {
            status=INVALIDA;
            return;
        }
    durata_estimata=vechime*complexitate;
    pret_reparatie=e->get_pret_catalog()*durata_estimata;
    durata_ramasa=durata_estimata;
}

bool Cerere_reparatie::este_valida() const{
    return status!=INVALIDA;
}

bool Cerere_reparatie::este_in_asteptare() const{
    return status==IN_ASTEPTARE;
}

bool Cerere_reparatie::este_finalizata() const{
    return status==FINALIZATA;
}

bool Cerere_reparatie::este_asignata() const{
    return status==ASIGNATA;
}

const TS& Cerere_reparatie::get_timestamp() const{
    return timestamp;
}

unsigned int Cerere_reparatie::get_id() const{
    return ID;
}

void Cerere_reparatie::porneste(){
    if (status==ASIGNATA)
        status=IN_LUCRU;
}

int Cerere_reparatie::get_durata_ramasa() const{
    return durata_ramasa;
 }

string Cerere_reparatie::get_tip() const{
    return tip;
}

string Cerere_reparatie::get_marca() const{
    return marca;
}

string Cerere_reparatie::get_model() const{
    return model;
}

unsigned int Cerere_reparatie::get_id_tehnician() const{
    return ID_tehnician;
}

float Cerere_reparatie::get_pret_reparatie() const{
    return pret_reparatie;
}

int Cerere_reparatie::get_durata_estimata() const{
    return durata_estimata;
}