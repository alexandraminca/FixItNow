#include "Frigider.h"
using namespace std;

Frigider::Frigider(const string &mar,const string &mod, unsigned int an, float pret,const string &con):Electrocasnic(mar,mod,an,pret),congelator(con){}

string Frigider::get_tip() const{
    return "Frigider";
}

void Frigider::afisare(ostream &dev) const{
    Electrocasnic::afisare_comuna(dev);
    dev<<"Are congelator? ";
    if(are_congelator()) 
        dev<<"Da\n";
    else 
        dev<<"Nu\n";
}
bool Frigider::are_congelator() const{
    if(congelator=="Da")
        return 1;
    else return 0;
}