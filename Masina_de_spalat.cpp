#include "Masina_de_spalat.h"
using namespace std;

Masina_de_spalat::Masina_de_spalat(const string &mar,const string &mod, unsigned int an, float pret,float capacitate):Electrocasnic(mar,mod,an,pret),capacitate_kg(capacitate){}

string Masina_de_spalat::get_tip() const{
 return "Masina de spalat";
}
void Masina_de_spalat::afisare(ostream &dev) const{
    Electrocasnic::afisare_comuna(dev);
    dev<<"Capacitatea in kilograme: "<<capacitate_kg<<"\n";
}