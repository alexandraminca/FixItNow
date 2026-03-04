#include <iostream>
#include <string>
using namespace std;

class Electrocasnic{
protected:
    string marca, model;
    unsigned int an_fabricatie=0;
    float pret_catalog=0;
public:
    Electrocasnic() = default;
    Electrocasnic(const string &,const string &, unsigned int, float);
    virtual ~Electrocasnic() {};
    virtual string get_tip() const=0;
    void afisare_comuna(ostream &) const;
    virtual void afisare(ostream &) const=0;
    friend ostream& operator<<(ostream &,const Electrocasnic &);
    unsigned int get_an_fabricatie() const;
    float get_pret_catalog() const;
    string get_marca() const;
    string get_model() const;
};