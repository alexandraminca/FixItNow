#include "Televizor.h"
using namespace std;

class Masina_de_spalat:public Electrocasnic{
    float capacitate_kg=0;
public:
Masina_de_spalat()=default;
Masina_de_spalat(const string &,const string &, unsigned int, float,float);
string get_tip() const override;
void afisare(ostream &) const override;
};