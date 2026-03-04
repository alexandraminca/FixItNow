#include "Electrocasnic.h"
using namespace std;

class Frigider:public Electrocasnic{
    string congelator;//in fisier scriu Da sau Nu 
public:
Frigider()=default;
Frigider(const string &,const string &, unsigned int, float,const string &);
string get_tip() const override;
void afisare(ostream &) const override;
bool are_congelator() const;
};