#include "Frigider.h"
using namespace std;

class Televizor:public Electrocasnic{
protected:
    float diagonala=0;
    string unitate;
public:
Televizor()=default;
Televizor(const string &,const string &, unsigned int, float,float,const string &);
string get_tip() const override;
void afisare(ostream &) const override;

};