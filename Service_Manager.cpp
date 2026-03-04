#include "Service_Manager.h"
using namespace std;


//verifica daca service ul are destui angajati
bool Service_Manager::poate_functiona() const{
    int nr_supervizori{0},nr_receptioneri{0},nr_tehnicieni{0};

    for(auto it=angajati.begin(); it!=angajati.end();it++){
        //functia get() doar imi da adresa obiectului gestionat de unique_ptr
        Angajat* a=it->second.get();//cu .get() ca sa imi returneze Angajat*, altfel returna unique_ptr<Angajat> pe care dynamic_casst nu functioneaza 
        if(a->este_activ())
        {
            if(dynamic_cast<Supervizor*>(a))
                nr_supervizori++;
            else if(dynamic_cast<Receptioner*>(a))
                nr_receptioneri++;
            else if(dynamic_cast<Tehnician*>(a))
                nr_tehnicieni++;
        }
    }   

    if(nr_receptioneri>=1 && nr_supervizori>=1 && nr_tehnicieni>=3)
        return true;
    else
        return false;
}


//functiile pt gestiunea angajatilor
void Service_Manager::adauga_angajat(unique_ptr<Angajat> a){
    if(a==nullptr)
        return;
    string cnp=a->get_CNP();
    if(angajati.find(cnp)!=angajati.end())//daca l a gasit inainte sa ajunga la final
        {
            cout<<"Eroare: Exista deja un angajat cu acest CNP: "<<cnp<<"\n";
            return;
        }
    angajati[cnp]=move(a);//transfer resursele obiectului a(care este temporar/nu mai e necesar) in loc sa copiez inutil
    //cnp e cheia, el va face o intrare noua cu acea cheie si va muta angajatul a la acel cnp
    cout<<"Angajatul a fost adaugat cu succes!\n";
}

void Service_Manager::demisie_angajat(const string &cnp){
    auto it=angajati.find(cnp);
    if(it==angajati.end())
        {
            cout<<"Nu exista niciun angajat cu acest CNP!\n";
            return;
        }
    Angajat *a=it->second.get();
    if(a->este_activ())
    {
        a->dezactiveaza();
        cout<<"Demisia a fost inregistrata. Angajatul nu va mai primi sarcini noi.\n";
    }
    else
    {
        cout<<"Angajat deja inactiv.\n";
        return;
    }

    Tehnician *t=dynamic_cast<Tehnician*>(a);
    if(t && t->get_nr_cereri_active()>0)
        {
            cout<<"Angajatul care demisioneaza este tehnician, avand "<<t->get_nr_cereri_active()<<" cereri active.\n";
            cout<<"Va fi sters dupa finalizarea acestora.\n";
        } 
    else
        cout<<"Angajatul cu CNP "<<cnp<<" a demisionat si poate fi sters definitiv folosind comanda de stergere.\n";

    if(!poate_functiona())
        cout<<"Atentie! Service-ul nu mai poate functiona dupa aceasta demisie!\n";
    
}

void Service_Manager::sterge_angajat_definitiv(const string &cnp){
    Angajat *a=cauta_angajat(cnp);
    if(a==nullptr)
        return;
    if(a->este_activ()){
        cout<<"Angajatul inca este activ! Trebuie sa il dezactivati intai prin comanda pentru demisie!\n";
        return;
    }
    Tehnician *t=dynamic_cast<Tehnician*>(a);
    if(t&& t->get_nr_cereri_active()>0)
        {
            cout<<"Angajatul care demisioneaza este tehnician, avand "<<t->get_nr_cereri_active()<<" cereri active.\n";
            cout<<"Va fi sters automat dupa finalizarea acestora.\n";
            return;
        }
    
    auto it=angajati.find(cnp);
    if(it==angajati.end()){
        cout<<"Angajatul a fost sters deja\n";
        return;
    }
    angajati.erase(it);
    cout<<"Angajatul cu CNP "<<cnp<<" a fost sters cu succes!\n";
}

void Service_Manager::modif_nume_angajat(const string &cnp,const string &nume_nou){
    auto it=angajati.find(cnp);
    if(it==angajati.end())
        {
            cout<<"Nu exista niciun angajat cu acest CNP pentru a-i putea modifica numele!\n";
            return;
        }
    try{
        it->second->modif_nume(nume_nou);
        cout<<"Numele a fost modificat cu succes!\n";
    }catch(const exception &e){
        cout<<"Eroare la modificarea numelui: "<<e.what()<<"\n";
    }
}

Angajat* Service_Manager::cauta_angajat(const string &cnp) const{
    auto it=angajati.find(cnp);
    if(it==angajati.end())
    {
        cout<<"Nu exista niciun angajat cu acest CNP!\n";
        return nullptr;
    }
    return it->second.get();
}

void Service_Manager::afiseaza_angajat(const string &cnp) const{
    auto it=angajati.find(cnp);
    if(it==angajati.end())
        {
            cout<<"Nu exista niciun angajat cu acest CNP!\n";
            return;
        }
    Angajat* a=it->second.get();
    cout<<*a<<"\n";
}

void Service_Manager::afiseaza_toti_angajatii() const{
    cout<<"Lista cu toti "<<angajati.size()<<" angajatii: \n";

    vector<Angajat*> vec_sortat;
    vec_sortat.reserve(angajati.size());
    for(auto it=angajati.begin();it!=angajati.end();it++)
        {   
            Angajat *a=it->second.get();
            if(a)
                vec_sortat.push_back(a);
        }
    sort(vec_sortat.begin(),vec_sortat.end(),[](Angajat*a1,Angajat*a2){
        return a1->get_ID()<a2->get_ID();
    });

    for(Angajat* a:vec_sortat)
        cout<<*a<<"\n";
}



//functiile pt gestiunea electrocasnicelor
void Service_Manager::adauga_electrocasnic(shared_ptr<Electrocasnic> aparat){
    if(aparat==nullptr)
        {
            cout<<"Eroare: Electrocasnic nul.\n";
            return;
        }
    string tip=aparat->get_tip();
    string marca=aparat->get_marca();
    string model=aparat->get_model();

    auto cheie=make_tuple(tip,marca,model);
    if(catalog.find(cheie)!=catalog.end()){
        cout<<"Eroare: Acest electrocasnic exista deja in catalog: "<<tip<<" "<<marca<<" "<<model<<"\n";
        return;
    }
    catalog[cheie]=aparat;
    cout<<"Aparatul a fost adaugat in catalog cu succes!\n";
}

void Service_Manager::sterge_electrocasnic(const string &tip,const string &marca,const string &model){
    auto cheie=make_tuple(tip,marca,model);
    auto it=catalog.find(cheie);
    if(it==catalog.end())
        {
            cout<<"Eroare: Aparatul nu exista in catalog"<<tip<<" "<<marca<<" "<<model<<"\n";
            return;
        }
    catalog.erase(it);
    cout<<"Aparatul a fost sters din catalog cu succes!\n";
}

shared_ptr<Electrocasnic> Service_Manager::cauta_electrocasnic(const string&tip,const string&marca,const string&model) const{
    auto cheie=make_tuple(tip,marca,model);
    auto it=catalog.find(cheie);

    if(it==catalog.end())
        return nullptr;
    return it->second;
}

void Service_Manager::afiseaza_catalog() const{
    cout<<"Catalog complet electrocasnice reparabile : "<<catalog.size()<<"\n";
    for(auto it=catalog.begin();it!=catalog.end();it++)
       cout<<*(it->second)<<"\n";
}


void Service_Manager::afiseaza_aparate_reparate() const{
    if(cereri_finalizate.empty()){
        cout<<"Nu exista aparate reparate.\n";
        return;
    }
    auto v=cereri_finalizate;
    sort(v.begin(),v.end(),[](const shared_ptr<Cerere_reparatie>& a,const shared_ptr<Cerere_reparatie> &b){
        return a->get_timestamp()<b->get_timestamp();
    });

    for(const auto& c:v){
        cout<<*c<<"\n";
    }
}

void Service_Manager::afiseaza_aparate_nereparabile() const{
    if(cereri_invalide.empty())
        {
            cout<<"Nu exista cereri invalide.\n";
            return;
        }
    
    unordered_map<string, int> aparitii;//cheia e string format din tip+marca+model,int=nr_aparitii

    for(auto cerere=cereri_invalide.begin();cerere!=cereri_invalide.end();cerere++)
    {
        //(*cerere) este shared_ptr<Cerere_reparatie>, iar cerere e iterator, daca faceam for(auto cerere:cereri_invalide) cerere era direct elemnt din vector adica shared_ptr
        string cheie=(*cerere)->get_tip()+" "+(*cerere)->get_marca()+" "+(*cerere)->get_model();
        aparitii[cheie]++;
    }

    vector<pair<string,int>> vector_sortat;//transfer in vector
    vector_sortat.reserve(aparitii.size());
    for(auto it:aparitii) //copie a fiecarui element pair<string,int> din unordered map pe care o punem in vector
        vector_sortat.push_back(it);

    //in sort am si apelul functiei si regula de ordonare definita cu returnuri-lambda
    sort(vector_sortat.begin(), vector_sortat.end(), [](const pair<string,int>& ap1, const pair<string,int>& ap2){
        if (ap1.second!=ap2.second) 
            return ap1.second>ap2.second; // desc după apariții-daca true => ap1 adica pair<string,int> trebuie inainte de ap2 alt pair<string,int>, dar nu face swap
        return ap1.first<ap2.first; // alfabetic la egalitate
    });

    cout<<"Total cereri invalide "<<cereri_invalide.size()<<"\n";
    cout<<"Aparate nereparabile (tip marca model) sortate descrescator dupa aparitii:\n";
    for (auto ap:vector_sortat)
        {
            cout<<ap.first<<" - "<<ap.second;
            if(ap.second==1)
                cout<<" aparitie\n";
            else cout<<" aparitii\n";    
        }
}


//pentru cereri si simulare
void Service_Manager::proceseaza_cerere_noua(shared_ptr<Cerere_reparatie> cerere){
    if(cerere==nullptr)
        return;

    toate_cererile.push_back(cerere);
    Receptioner *r=alege_receptioner_optim();
    if(r)
        r->adauga_cerere(cerere->get_id());

    string tip=cerere->get_tip();
    string marca=cerere->get_marca();
    string model=cerere->get_model();

    auto aparat=cauta_electrocasnic(tip,marca,model);
    if(aparat==nullptr)
        {
            cereri_invalide.push_back(cerere);
            cerere->calculeaza_detalii(aparat,an_curent);
            cout<<"Aparatul nu a fost gasit in catalog => cerere invalida.\n";
            return;
        }

    cerere->calculeaza_detalii(aparat,an_curent);
    if(!cerere->este_valida())
        {
            cereri_invalide.push_back(cerere);
            return;
        }
    cereri_in_asteptare.push(cerere);
}

bool Service_Manager::incearca_alocare(){
    bool alocat=false;
    while(!cereri_in_asteptare.empty())
    {
        auto cerere=cereri_in_asteptare.front();
        if(cerere==nullptr)
            {
                cereri_in_asteptare.pop();
                continue;
            }
        Tehnician *t=alege_tehnician_optim(cerere->get_tip(),cerere->get_marca());
        if(t==nullptr)
            break;
        cereri_in_asteptare.pop();
        asigneaza_cerere(cerere,t);
        alocat=true;
    }
    return alocat;
}


void Service_Manager::asigneaza_cerere(shared_ptr<Cerere_reparatie> cerere,Tehnician* tehnician){
    if(cerere==nullptr || tehnician==nullptr)
        return;
    cerere->seteaza_tehnician(tehnician->get_ID());
    tehnician->preia_cerere(cerere->get_durata_estimata());
    cereri_active.push_back(cerere);

    cout<<"[Timp "<<Timp<<"] Tehnician (ID "<<tehnician->get_ID()<<") primeste cererea cu id "<<cerere->get_id()<<"\n";
}

bool Service_Manager::secunda(){
    Timp++;

    for(auto it=cereri_active.begin();it!=cereri_active.end();++it)
        {   auto cerere=*it;
            if(cerere)
                {   
                    if(cerere->este_asignata())
                        cerere->porneste();//devine din asignata in in lucru
                    if(cerere->get_durata_ramasa()>0)
                            {
                                cerere->scade_durata();
                                if(cerere->get_durata_ramasa()>0)
                                {
                                        cout<<"[Timp "<<Timp<<"] Tehnician (ID "<<cerere->get_id_tehnician()<<") proceseaza cererea cu id "<<cerere->get_id();
                                        cout<<", raman "<<cerere->get_durata_ramasa()<<" secunde\n";
                                } 
                            }
                    }
        }
        if(!cereri_active.empty())
            for(int i=cereri_active.size()-1;i>=0;i--)
            {
                auto cerere=cereri_active[i];
                if(cerere && cerere->este_finalizata())
                {
                    unsigned int id=cerere->get_id_tehnician();
                    Tehnician* t1=nullptr;
                    for(auto it=angajati.begin();it!=angajati.end();it++)
                        {
                            Angajat* a=it->second.get();
                            Tehnician* t2=dynamic_cast<Tehnician*>(a);
                            if(t2 && t2->get_ID()==id)
                            {
                                t1=t2;
                                break;
                            }
                        }
                    string cnp_de_sters="";
                    bool trebuie_sters=false;
                    if(t1)
                        {
                            t1->finalizeaza_cerere(cerere->get_durata_estimata());
                            t1->adauga_reparatie(cerere->get_pret_reparatie());

                            if(!t1->este_activ() && t1->get_nr_cereri_active()==0)
                            {
                                cnp_de_sters=t1->get_CNP();
                                trebuie_sters=true;
                            }
                        }
                    cout <<"[Timp "<<Timp<<"] Tehnician (ID "<<id<<") finalizeaza cererea cu id "<<cerere->get_id()<<"\n";
                    cereri_finalizate.push_back(cerere);
                    cereri_active.erase(cereri_active.begin()+i);

                    //stergere definitiva (doar dupa ce am terminat cu t1 si am scos cererea)
                    if(trebuie_sters) 
                    {
                        angajati.erase(cnp_de_sters);
                        cout<<"[Timp "<<Timp<<"] Tehnicianul cu CNP "<<cnp_de_sters<<" a fost sters definitiv dupa finalizarea tuturor cererilor.\n";
                    }
                }
            }
    bool alocat=incearca_alocare();
    afiseaza_coada_asteptare(cereri_in_asteptare);

    //daca nu mai sunt cereri active, mai sunt in asteptare, dar nu putem aloca tehnicieni pt ele
    if(cereri_active.empty() && !cereri_in_asteptare.empty() && !alocat){
        cout<<"[Timp "<<Timp<<"] Oprire simulare: exista cereri in asteptare care nu au tehnicieni specializati, desi exista in catalog.\n";
        return false;
    }
    return true;
}

void Service_Manager::simulare(){
    while(!cereri_active.empty() || !cereri_in_asteptare.empty())
       {
        this_thread::sleep_for(chrono::seconds(1));
        if(!secunda())
            break;
       }
}

void Service_Manager::afiseaza_coada_asteptare(queue<shared_ptr<Cerere_reparatie>> q){
    if(q.empty()){
        cout<<"Cereri in asteptare: -\n";
        return;
    }
    cout<<"Cereri in asteptare: ";
    while(!q.empty())  {
        auto c=q.front();
        q.pop();
        if(c)
            cout<<c->get_id()<<" ";
    }
    cout<<"\n";
}

Tehnician* Service_Manager::alege_tehnician_optim(const string&tip,const string&marca) const{
    Tehnician* liber=nullptr;
    for(auto it=angajati.begin();it!=angajati.end();it++){
        Angajat *a=it->second.get();
        Tehnician* t=dynamic_cast<Tehnician*>(a);
        if(t && t->este_activ() && t->poate_repara(tip,marca) && t->poate_prelua_cerere())
        {
            if(liber==nullptr)
                liber=t;
            else
            {
                if(t->get_durata_totala_cereri()<liber->get_durata_totala_cereri())
                    liber=t;
                else if(t->get_durata_totala_cereri()==liber->get_durata_totala_cereri())
                {
                    if(t->get_nr_cereri_active()<liber->get_nr_cereri_active())
                        liber=t;
                    else if(t->get_nr_cereri_active()==liber->get_nr_cereri_active()&& t->get_ID()>liber->get_ID())
                        liber=t;
                }
            }
        }
    }
    return liber;
}

Receptioner* Service_Manager::alege_receptioner_optim() const{
    Receptioner* liber=nullptr;
    for(auto it=angajati.begin();it!=angajati.end();it++)
    {
        Angajat* a=it->second.get();
        Receptioner *r=dynamic_cast<Receptioner*>(a);
        if(r && r->este_activ())
            {
                if(liber==nullptr)
                    liber=r;
                else
                    if(r->get_nr_cereri_inregistrate()<liber->get_nr_cereri_inregistrate())
                        liber=r;
            }
    }
    return liber;
}

void Service_Manager::afiseaza_toate_cererile() const{
    if(toate_cererile.empty()){
        cout<<"Nu exista cereri.\n";
        return;
    }

    auto v=toate_cererile;//v este vector<shared_ptr<Cerere_reparatie>>
    sort(v.begin(),v.end(),[](const shared_ptr<Cerere_reparatie>& a,const shared_ptr<Cerere_reparatie> &b){//const & pt a evita copiere inutila a shared_ptr
        return a->get_timestamp()<b->get_timestamp();
    });

    for(const auto& c:v){//const & pt ca afisarea e definita pt const Cerere_reparatie & si fara copii inutile
        cout<<*c<<"\n";
    }
}



//pt raportari
void Service_Manager::top3_salarii(ofstream &fisier_csv) const{
    if(!fisier_csv.is_open()){
        cout<<"Eroare: fisierul CSV nu este deschis!\n";
        return;
    }

    fisier_csv<<"Pozitie,tip,ID,nume,prenume,CNP,salariu\n";

    vector<Angajat*> vec;
    vec.reserve(angajati.size());

    for(const auto &elem:angajati){//cu const & pentru ca elem contine unique_ptr<Angajat> care nu se poate copia deci trebuie cu referinta
        Angajat *a=elem.second.get();//elem e de tipul pair<string, unique_ptr<Angajat>>
        if(a && a->este_activ())
            vec.push_back(a);
    }

    sort(vec.begin(),vec.end(),[](Angajat *a1,Angajat *a2){
        if(a1->get_salariu()!=a2->get_salariu())
            return a1->get_salariu()>a2->get_salariu();
        else
            if(a1->get_nume()!=a2->get_nume())
                return a1->get_nume()<a2->get_nume();
            else
                return a1->get_prenume()<a2->get_prenume();
    });

    int poz=0;
    int nr_afisari=min(3,(int)vec.size());
    for(int i=0;i<nr_afisari;i++)
    {
        Angajat *a=vec[i];
        string tip="Angajat";
        if(dynamic_cast<Supervizor*>(a)) 
            tip="Supervizor";
        else if(dynamic_cast<Receptioner*>(a))
            tip="Receptioner";
        else if(dynamic_cast<Tehnician*>(a))
            tip="Tehnician";

        poz=i+1;
        fisier_csv<<poz<<","<<tip<<","<<a->get_ID()<<","<<a->get_nume()<<","<<a->get_prenume()<<","<< a->get_CNP() <<","<<a->get_salariu()<<"\n";
    }
}

void Service_Manager::tehnician_reparatie_max(ofstream &fisier_csv) const{
    if(!fisier_csv.is_open()){
        cout<<"Eroare: fisierul CSV nu este deschis!\n";
        return;
    }

    if(cereri_finalizate.empty())
    {
        fisier_csv<<"Nu exista cereri finalizate.\n";
        return;
    }

    //caut cea mai de durata cerere
    shared_ptr<Cerere_reparatie> cerere_max=nullptr;
    int durata_maxima=0;
    for(auto cerere:cereri_finalizate)
        if(cerere_max==nullptr || cerere->get_durata_estimata()>durata_maxima)
            {
                durata_maxima=cerere->get_durata_estimata();
                cerere_max=cerere;
            }

    //gasesc tehnicianul in functie de id ul tehnicianului cererii max
    Tehnician *tmax=nullptr;
    shared_ptr<Cerere_reparatie> cerere_aleasa=nullptr;

    //exista 2 cazuri:daca tehnicianul care s a ocupat de acea cerere a fost sters sau nu
    //daca sunt 2 tehnicieni cu aceeasi reparatie maxima, unul sters si altul activ va incerca sa gaseasca pe cel activ intai
    for(auto cerere:cereri_finalizate){
        if(cerere->get_durata_estimata()==durata_maxima){
            unsigned int id_tehnician=cerere->get_id_tehnician();
        
            for(const auto& e:angajati)
            {
                Angajat *a=e.second.get();
                Tehnician *t=dynamic_cast<Tehnician*>(a);
                if(t && t->get_ID()==id_tehnician && t->este_activ())
                {
                    tmax=t;
                    cerere_aleasa=cerere;
                    break;//am gasit primul activ cu durata maxima
                }
            }
            if(tmax!=nullptr) 
                break;
        }
    }

    //tehnicianul a fost sters complet
    if(tmax==nullptr)
    {
        fisier_csv<<"Tehnicianul care s-a ocupat de cea mai de durata reparatie nu mai exista in lista de angajati.\n";
        fisier_csv<<"Nu ii mai putem accesa datele, dar ID ul sau era "<<cerere_max->get_id_tehnician()<<"\n";
        fisier_csv<<"ID_cerere,"<<cerere_max->get_id()<<"\n";
        fisier_csv<<"Durata_estimata,"<<cerere_max->get_durata_estimata()<<"\nTip,"<<cerere_max->get_tip()<<"\n";
        fisier_csv<<"Marca,"<<cerere_max->get_marca()<<"\nModel,"<<cerere_max->get_model()<<"\n";
        return;
    }

    //tehnicianul inca exista in baza de date
    fisier_csv<<"Camp,Valoare\n";
    fisier_csv<<"Tip,Tehnician\n";
    fisier_csv<<"Status,Activ\n";
    fisier_csv<<"ID,"<<tmax->get_ID()<<"\n";
    fisier_csv<<"Nume,"<<tmax->get_nume()<<"\nPrenume,"<<tmax->get_prenume()<<"\nCNP,"<<tmax->get_CNP()<<"\n";
    fisier_csv<<"Oras,"<<tmax->get_oras()<<"\n";
    Data data=tmax->get_data_angajare();
    fisier_csv<<"Data_angajarii,"<<data.get_zi()<<","<<data.get_luna()<<","<<data.get_an()<<"\n";
    fisier_csv<<"Salariu,"<<tmax->get_salariu()<<"\n\n";
    fisier_csv<<"Cerere_maxima_ID,"<<cerere_aleasa->get_id()<<"\nCerere_maxima_Durata_estimata,"<<cerere_aleasa->get_durata_estimata()<<"\n";
    fisier_csv<<"Cerere_maxima_Tip,"<<cerere_aleasa->get_tip()<<"\nCerere_maxima_Marca,"<<cerere_aleasa->get_marca()<<"\nCerere_maxima_Model,"<<cerere_aleasa->get_model()<<"\n";
}

void Service_Manager::cereri_asteptare_grupate(ofstream &fisier_csv) const{
    if(!fisier_csv.is_open()){
        cout<<"Eroare: fisierul CSV nu este deschis!\n";
        return;
    }

    fisier_csv<<"Tip,Marca,Model,Nr_cereri,ID\n";

    queue<shared_ptr<Cerere_reparatie>> q=cereri_in_asteptare;
    
    //pt sortare alfabetica automata
    map<tuple<string,string,string>,vector<unsigned int>> asocieri;

    while(!q.empty())
    {
        auto cerere=q.front();
        q.pop();

        string tip=cerere->get_tip();
        string marca=cerere->get_marca();
        string model=cerere->get_model();
        auto cheie=make_tuple(tip,marca,model);
        unsigned int id=cerere->get_id();
        asocieri[cheie].push_back(id);
    }

    if(asocieri.empty()){
        fisier_csv<<"Nu exista astfel de asocieri pentru cererile in asteptare\n";
        return;
    }

    for(const auto &e:asocieri)
    {
        const auto &cheie=e.first;
        const auto& id_uri=e.second;
        string tip=get<0>(cheie);
        string marca=get<1>(cheie);
        string model=get<2>(cheie);

        fisier_csv<<tip<<","<<marca<<","<<model<<","<<id_uri.size()<<",";
        for(int i=0;i<id_uri.size();i++)
        {
            fisier_csv<<id_uri[i];
            if(i<id_uri.size()-1)
                fisier_csv<<" ";
        }
        fisier_csv<<"\n";
    }
}

//ca sa incarc datele din fisier
void Service_Manager::incarca_din_fisier(const string &nume_fisier){
    ifstream f(nume_fisier);
    if(!f.is_open()){
        cout<<"Eroare: Fisierul "<<nume_fisier<<" nu poate fi deschis.\n";
        return;
    }

    string linie;
    int nr_linie=0;
    while(getline(f,linie)){
        nr_linie++;
        linie=curata(linie);
        if(linie.empty()) continue;
        try{
            proceseaza_linie(linie);
        }catch(const exception& e){
            cout<<"Eroare la citire: linia "<<nr_linie<<", cauza: "<<e.what()<<" ("<<linie<<")\n";
        }
        }
}

string Service_Manager::curata(const string& linie) {
    string rez=linie;
    //elimina \r
    rez.erase(remove(rez.begin(),rez.end(),'\r'),rez.end());//sterge caracterele \r mutate la final

    //inceput
    while(!rez.empty() && isspace((unsigned char)rez.front()))
        rez.erase(rez.begin());//daca gaseste vreun spatiu \t \n \r la inceput il sterge

    //final
    while(!rez.empty() && isspace((unsigned char)rez.back()))
        rez.pop_back();//la fel doar ca de la final

    return rez;
}

vector<string> Service_Manager::desparte_cuv(const string& linie){
    vector<string> rez;
    string cuv;
    stringstream ss(linie);//input de stream dintr un string, pot citi din el bucati nu caractere
    while(getline(ss,cuv,','))//citeste din ss pana la , apoi pune in cuv
        rez.push_back(curata(cuv)); //apoi pe cuv il punem in vectorul de string uri rez
    return rez;
}

void Service_Manager::proceseaza_linie(const string& linie_init) {
    string linie=curata(linie_init);
    if(linie.empty())
        return;

    if(linie[0]=='#') {
        if(linie.find("ANGAJATI")!=string::npos)
            sectiune_curenta="ANGAJATI";
        else if(linie.find("CATALOG")!=string::npos)
            sectiune_curenta="CATALOG";
        else if(linie.find("CERERI")!=string::npos)
            sectiune_curenta="CERERI";
        return;
    }

    vector<string> campuri = desparte_cuv(linie);

    //sectiunea angajati 
    if(sectiune_curenta=="ANGAJATI") {
        if(campuri.size() < 8)
            throw runtime_error("Angajat: prea putine campuri");

        string tip=campuri[0];
        string nume=campuri[1];
        string prenume=campuri[2];
        string cnp=campuri[3];
        string oras=campuri[4];
        int zi=stoi(campuri[5]);
        int luna=stoi(campuri[6]);
        int an=stoi(campuri[7]);
        Data data_ang(zi, luna, an);

        if(tip=="Supervizor")
        {
            adauga_angajat(make_unique<Supervizor>(nume,prenume,cnp,oras,data_ang));
            return;
        }

        if(tip=="Receptioner") 
        {
            adauga_angajat(make_unique<Receptioner>(nume,prenume,cnp,oras,data_ang));
            return;
        }

        if(tip=="Tehnician") 
        {
            if(campuri.size() < 9)
                throw runtime_error("Tehnician fara specializari");

            set<pair<string,string>> spec;
            string s=campuri[8];

            string specializare;
            stringstream ss(s);//s este tot string ul cu specializari,ss e ca o copie
            while(getline(ss, specializare, ';')) {//ia fiecare bucata din ss pana la ; adica tip:marca si o pune in specializare
                specializare=curata(specializare);
                if(specializare.empty()) continue;

                size_t pos=specializare.find(':');//pozitia lui : dintre tip si marca
                if(pos==string::npos)
                    throw runtime_error("Specializare invalida (lipseste ':'): " + specializare);

                string tip_ap=curata(specializare.substr(0,pos));//de la pozitia 0 la pos
                string marca=curata(specializare.substr(pos+1));//de la indexul urm : pana la final
                spec.insert({tip_ap, marca});
            }
            adauga_angajat(make_unique<Tehnician>(nume,prenume,cnp,oras,data_ang, spec));
            return;
        }
    }

    //catalog
    if(sectiune_curenta=="CATALOG") {
        if(campuri.size() < 6)
            throw runtime_error("Catalog: format invalid");

        string tip=campuri[0];
        string marca=campuri[1];
        string model=campuri[2];
        int an_fab=stoi(campuri[3]);
        double pret=stod(campuri[4]);

        if(tip=="Frigider") {
            string congelator=campuri[5];
            adauga_electrocasnic(make_shared<Frigider>(marca,model,an_fab,pret,congelator));
            return;
        }

        if(tip=="Masina de spalat") {
            float capacitate=stof(campuri[5]);
            adauga_electrocasnic(make_shared<Masina_de_spalat>(marca,model,an_fab,pret,capacitate));
            return;
        }

        if(tip=="Televizor"){
            if(campuri.size()<7) 
                throw runtime_error("Televizor: lipseste unitatea (cm/inch)");
            float diagonala=stof(campuri[5]);
            string unit=campuri[6];
            adauga_electrocasnic(make_shared<Televizor>(marca,model,an_fab,pret,diagonala,unit));
            return;
        }
    }

    //cereri
    if(sectiune_curenta=="CERERI") {
        if(campuri.size()!=4)
            throw runtime_error("Cerere: format invalid");

        string tip=campuri[0];
        string marca=campuri[1];
        string model=campuri[2];
        int complex=stoi(campuri[3]);

        auto cerere=make_shared<Cerere_reparatie>(tip,marca,model,complex);
        proceseaza_cerere_noua(cerere);
        return;
    }
}

void Service_Manager::afiseaza_rezumat_import() const {
    cout<<"Import finalizat:\n";
    cout<<"  Angajati: "<<angajati.size()<<"\n";
    cout<<"  Electrocasnice in catalog: "<<catalog.size()<<"\n";
    cout<<"  Cereri invalide: "<<cereri_invalide.size()<<"\n";
    cout<<"  Cereri in asteptare: "<<cereri_in_asteptare.size()<<"\n";
}
