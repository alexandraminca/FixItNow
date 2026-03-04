#include "Electrocasnic.h"
using namespace std;

Electrocasnic::Electrocasnic(const string &mar,const string &mod, unsigned int an, float pret):marca(mar),model(mod),an_fabricatie(an),pret_catalog(pret){}

void Electrocasnic::afisare_comuna(ostream &dev) const{
    dev<<"Tip electrocasnic: "<<get_tip()<<"\n";
    dev<<"Marca: "<<marca<<"\nModel: "<<model;
    dev<<"\nAn fabricatie: "<<an_fabricatie<<"\nPretul de catalog: "<<pret_catalog<<"\n";
}
ostream& operator<<(ostream &dev,const Electrocasnic &e){
    e.afisare(dev);
    return dev;
}

unsigned int Electrocasnic::get_an_fabricatie() const{
    return an_fabricatie;
}
float Electrocasnic::get_pret_catalog() const{
    return pret_catalog;
}

string Electrocasnic::get_marca() const{
    return marca;
}

string Electrocasnic::get_model() const{
    return model;
}