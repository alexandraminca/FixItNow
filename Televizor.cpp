#include "Televizor.h"
using namespace std;

Televizor::Televizor(const string &mar,const string &mod, unsigned int an, float pret,float diag,const string &unit):Electrocasnic(mar,mod,an,pret),diagonala(diag),unitate(unit){}

string Televizor::get_tip() const{
    return "Televizor";
}
void Televizor::afisare(ostream &dev) const{
    Electrocasnic::afisare_comuna(dev);
    dev<<"Diagonala: "<<diagonala<<"\nUnitatea de masura: "<<unitate<<"\n";
}