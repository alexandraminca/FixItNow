#include "Angajat.h"
using namespace std;

unsigned int Angajat::ID_urm=1;

Angajat::Angajat(const string &n,const string &p, const string &cnp,const string &oras,const Data &d):nume(n),prenume(p),CNP(cnp),oras_domiciliu(oras),data_angajare(d){
   valideaza_sir(nume);
   valideaza_sir(prenume);
   valideazaCNP(CNP);
   ID=ID_urm;
   ID_urm++;
}

void Angajat::modif_nume(const string&n){
    valideaza_sir(n);
    nume=n;
}

void Angajat::valideazaCNP(const string &CNP) const{
    if(CNP.length() != 13)
        throw invalid_argument("CNP-ul trebuia sa aiba 13 caractere!");
    
    int cif1=CNP[0]-'0';
    if(cif1!=1 && cif1!=2 && cif1!=5 && cif1!=6)
        throw invalid_argument("Prima cifra trebuie sa fie 1,2,5,6 in functie de sexul angajatului!");
    
    int an_nastere=(CNP[1]-'0')*10+(CNP[2]-'0');

    int luna=10*(CNP[3]-'0')+(CNP[4]-'0');
    if(luna<1 || luna>12)
        throw invalid_argument("Luna nasterii trebuie sa apartina intervalului [01,12]");
    
    int zi=10*(CNP[5]-'0')+(CNP[6]-'0');

    if(zi==0)
        throw invalid_argument("Zilele apartin intervalului [01,31] in functie de luna!");
    
    if(cif1==1 || cif1==2) //s a nascut intre 1900-1999
        an_nastere=1900+an_nastere;
    else if(cif1==5 || cif1==6)
        an_nastere=2000+an_nastere;

    //angajatul are minim 16 ani
    if(data_angajare.get_an()-an_nastere<16) 
        throw invalid_argument("Angajatul trebuie sa aiba minim 16 ani!");
    if(data_angajare.get_an()-an_nastere==16) 
        {
            if(data_angajare.get_luna()<luna)
                throw invalid_argument("Angajatul trebuie sa aiba minim 16 ani!");
            if(data_angajare.get_luna()==luna && data_angajare.get_zi()<zi)  
                throw invalid_argument("Angajatul trebuie sa aiba minim 16 ani!");
        }
    
    //verificare pt luna februarie in an bisect
    if(luna==2)
        {
            if((an_nastere%4==0 && an_nastere%100!=0) || an_nastere%400==0) //daca este an bisect
                {
                    if(zi>29)
                        throw invalid_argument("In anii bisecti, luna februarie are 29 de zile!");
                }
            else
                {
                    if(zi>28)
                        throw invalid_argument("In anii care nu sunt bisecti, luna februarie are 28 de zile!");
                }
        }
    //lunile cu maxim 31 de zile
    else if(luna==1 || luna==3 || luna==5 || luna==7 || luna==8 || luna==10 || luna==12) //lunile cu 31 de zile
        {
            if(zi>31)
                throw invalid_argument("Luna nasterii angajatului are 31 de zile!");
        }
    else //lunile cu max 30 zile
        if(zi>30)
                throw invalid_argument("Luna nasterii angajatului are 30 de zile!");
        
    int judet=(CNP[7]-'0')*10+(CNP[8]-'0');
    if((judet>46 && judet<51) || judet>52)
        throw invalid_argument("Codul judetului nu corespunde niciunui judet!");      
}

ostream& operator<<(ostream &dev,const Angajat &a){
    a.afisare(dev);
    return dev;
}

void Angajat::valideaza_sir(const string &sir) const{
    if(sir.length()<3 || sir.length()>30)
        throw invalid_argument("Atat numele cat si prenumele trebuie sa aiba intre 3 si 30 de caractere!");
}


//functie care verifica daca este cazul ca angajatul sa primeasca bonus de fidelitate
int Angajat::bonus_fidelitate(int an_curent) const{
    int vechime=an_curent-data_angajare.get_an();//voi apela cu 2026
    if(vechime<0) 
        { return 0;}
    int ct_bonus=vechime/3;
    int bonus=200*ct_bonus;
    return bonus;
}

string Angajat::get_CNP() const{
    return CNP;
}

unsigned int Angajat::get_ID() const{
    return ID;
}

void Angajat::dezactiveaza(){
    activ=false;
}

bool Angajat::este_activ() const{
    return activ;
}

string Angajat::get_nume() const{
    return nume;
}

string Angajat::get_prenume() const{
    return prenume;
}

Data Angajat::get_data_angajare() const{
    return data_angajare;
}

string Angajat::get_oras() const{
    return oras_domiciliu;
}