#include "Meniu.h"
#include <iostream>
using namespace std;

bool meniu_start(Service_Manager &service){
    cout<<"\n=== FIXITNOW ===\n";
    cout<<"Selecteaza scenariul de test:\n\n";

    cout<<"1) Date complete si corecte\n";
    cout<<"   tests/date_complete.csv\n";
    cout<<"   Angajati + catalog + cereri valide/invalide\n\n";

    cout<<"2) Test incarcare egala\n";
    cout<<"   tests/test_incarcare_egala.csv\n";
    cout<<"   Incarcare relativ egala\n\n";

    cout<<"3) Test demisie tehnician\n";
    cout<<"   tests/test_demisie.csv\n";
    cout<<"   Demisie tehnician in timpul procesarii cererilor\n\n";

    cout<<"4) Date invalide\n";
    cout<<"   tests/date_invalide.csv\n";
    cout<<"   CNP invalid, varsta <16, modele inexistente\n\n";

    cout<<"5) Service nefunctional \n";
    cout<<"   tests/test_service_nefunctional.csv\n";
    cout<<"   Imposibilitate procesare cereri pentru service nefunctional\n\n";

    cout<<"0) Iesire\n";

    int opt=citeste_optiune("Alegere: ", 0, 5);
    if(opt==0) {
        cout<<"Iesire...\n";
        return false;
    }

    string cale_fisier;
    switch(opt) {
        case 1: cale_fisier="tests/date_complete.csv"; break;
        case 2: cale_fisier="tests/test_incarcare_egala.csv"; break;
        case 3: cale_fisier="tests/test_demisie.csv"; break;
        case 4: cale_fisier="tests/date_invalide.csv"; break;
        case 5: cale_fisier="tests/test_service_nefunctional.csv"; break;
    }

    cout<<"\nIncarcare din: "<<cale_fisier<<"\n";
    service.incarca_din_fisier(cale_fisier);
    service.afiseaza_rezumat_import();

    if(service.poate_functiona())
        cout<<"Service-ul poate functiona.\n";
    else
        {
            cout<<"Service-ul NU poate functiona (angajati insuficienti).\n";
            cout<<"Trebuie sa existe minim 1 supervizor, 1 receptioner si 3 tehnicieni.\n";
        }
    return true;
}


int citeste_optiune(const string&text,int op_min,int op_max){
    while(true) {
        cout<<text;
        string linie;
        getline(cin,linie);

        //curat spatii si \r
        linie.erase(remove(linie.begin(), linie.end(), '\r'), linie.end());
        while(!linie.empty() && isspace((unsigned char)linie.front())) linie.erase(linie.begin());
        while(!linie.empty() && isspace((unsigned char)linie.back())) linie.pop_back();

        if(linie.empty()) {
            cout<<"Introdu o valoare.\n";
            continue;
        }

        //verific daca e cifra
        bool ok=true;
        for(char c : linie) {
            if(!isdigit((unsigned char)c)) 
            {
                ok=false;
                break; 
            }      
        }

        if(ok==false)
        {
            cout<<"Introdu doar cifre.\n";
            continue;
        }

        int val=0;
        for(char c : linie) {
            val=val*10+(c-'0');
        }

        if(val<op_min || val>op_max) {
            cout<<"Valoarea trebuie sa fie intre "<<op_min<<" si "<<op_max<<".\n";
            continue;
        }

        return val;
    }
}

string citeste_linie(const string &text){
    cout<<text;
    string s;
    getline(cin,s);
    return s;
}

void meniu_principal(Service_Manager& service){
    while(true){
        cout<<"\n=== MENIU PRINCIPAL ===\n";
        cout<<"1) Gestiune angajati\n";
        cout<<"2) Gestiune electrocasnice\n";
        cout<<"3) Procesare cereri\n";
        cout<<"4) Raportari\n";
        cout<<"0) Iesire\n";

        int opt=citeste_optiune("Alegere: ",0,4);

        if(opt==1)
            meniu_angajati(service);
        else if(opt==2)
            meniu_electrocasnice(service);
        else if(opt==3)
            meniu_simulare(service);
        else if(opt==4) 
            meniu_raportari(service);
        else if(opt==0){
            cout<<"La revedere!\n";
            return;
        }
    }
}


void meniu_angajati(Service_Manager& service){
    while(true){
        cout<<"\n=== MENIU ANGAJATI ===\n";
        cout<<"1) Adauga angajat\n";
        cout<<"2) Modifica nume angajat\n";
        cout<<"3) Demisie angajat\n";
        cout<<"4) Sterge angajat definitiv\n";
        cout<<"5) Cauta si afiseaza angajat dupa CNP\n";
        cout<<"6) Afiseaza lista cu angajatii\n";
        cout<<"0) Inapoi\n";
        

        int opt=citeste_optiune("Alegere: ",0,6);
        if(opt==0) 
            return;

        //adaug angajat
        if(opt==1){
            cout<<"Adaugare angajat:\n";
            cout<<"\nTip angajat:\n";
            cout<<"1) Supervizor\n";
            cout<<"2) Receptioner\n";
            cout<<"3) Tehnician\n";

            int tip=citeste_optiune("Alegere: ",1,3);

            string nume=citeste_linie("Nume: ");
            string prenume=citeste_linie("Prenume: ");
            string cnp=citeste_linie("CNP: ");
            string oras=citeste_linie("Oras domiciliu: ");

            int zi=citeste_optiune("Zi angajare: ", 1, 31);
            int luna=citeste_optiune("Luna angajare: ", 1, 12);
            int an=citeste_optiune("An angajare: ", 1900, 2100);

            Data d{zi,luna,an};

            try{
                if(tip==1){
                    service.adauga_angajat(make_unique<Supervizor>(nume, prenume, cnp, oras, d));
                }
                else if(tip == 2){
                    service.adauga_angajat(make_unique<Receptioner>(nume, prenume, cnp, oras, d));
                }
                else {
                    set<pair<string,string>> spec;
                    cout<<"Introdu specializarile (tip marca). Scrie STOP pentru a termina.\n";

                    while(true){
                        string tip_ap=citeste_linie("Tip aparat: ");
                        if(tip_ap=="STOP") break;
                        string marca=citeste_linie("Marca: ");
                        spec.insert({tip_ap, marca});
                    }
                    if(spec.empty()){
                        cout<<"Eroare: Tehnicianul trebuie sa aiba minim o specializare!\n";
                        continue; // revine la meniul angajati
                    }
                    service.adauga_angajat(make_unique<Tehnician>(nume, prenume, cnp, oras, d, spec));
                }
            }
            catch(const exception& e){
                cout<<"Eroare la adaugare angajat: "<<e.what()<<"\n";
            }
        }

        //modific nume
        else if(opt==2){
            string cnp=citeste_linie("CNP angajat: ");
            string nume_nou=citeste_linie("Nume nou: ");
            service.modif_nume_angajat(cnp, nume_nou);
        }

        //demisie
        else if(opt==3){
            string cnp=citeste_linie("CNP angajat: ");
            service.demisie_angajat(cnp);
        }

        //stergere definitiva
        else if(opt==4){
            string cnp=citeste_linie("CNP: ");
            service.sterge_angajat_definitiv(cnp);

            if(!service.poate_functiona()){
                cout<<"Atentie: Service-ul nu mai poate functiona.\n";
                cout<<"Cauza: angajati insuficienti (minim 1 supervizor, 1 receptioner, 3 tehnicieni activi).\n";
            }
        }

        //caut dupa cnp si afisez
        else if(opt==5){
            string cnp=citeste_linie("CNP angajat: ");
            service.afiseaza_angajat(cnp);
        }

        //afisez toti angajatii
        else if(opt==6){
            service.afiseaza_toti_angajatii();
        }
    }
}



void meniu_electrocasnice(Service_Manager &service){
    while(true){
        cout<<"\n=== MENIU ELECTROCASNICE ===\n";
        cout<<"1) Adauga electrocasnic in catalog\n";
        cout<<"2) Sterge electrocasnic din catalog\n";
        cout<<"3) Afiseaza catalog (reparabile)\n";
        cout<<"4) Afiseaza toate aparatele reparate\n";
        cout<<"5) Afiseaza aparate nereparabile (din cereri invalide)\n";
        cout<<"0) Inapoi\n";

        int opt=citeste_optiune("Alegere: ", 0, 5);
        if(opt==0) 
            return;

        if(opt==1){
        cout<<"\nAdaugare electrocasnic:\n";
        cout<<" Tip electrocasnic:\n";
        cout<<"1) Frigider\n";
        cout<<"2) Masina de spalat\n";
        cout<<"3) Televizor\n";

        int tip=citeste_optiune("Alegere: ", 1, 3);

        string marca=citeste_linie("Marca: ");
        string model=citeste_linie("Model: ");
        int an=citeste_optiune("An fabricatie: ", 1900, 2100);

        float pret;
        cout<<"Pret (RON): ";
        cin>>pret;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
            //ca sa nu mi ramana chestii in buffer

        try{
            if(tip==1){
                string congelator=citeste_linie("Are congelator? (Da/Nu): ");
                service.adauga_electrocasnic(make_shared<Frigider>(marca, model, an, pret, congelator));
            }
            else if(tip == 2){
                float capacitate;
                cout<<"Capacitate (kg): ";
                cin>>capacitate;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                service.adauga_electrocasnic(make_shared<Masina_de_spalat>(marca, model, an, pret, capacitate));
            }
            else{
                float diagonala;
                cout<<"Diagonala: ";
                cin>>diagonala;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                string unit=citeste_linie("Unitate (cm/inch): ");
                service.adauga_electrocasnic(make_shared<Televizor>(marca, model, an, pret, diagonala, unit));
            }
        }
        catch(const exception& e){
            cout<<"Eroare la adaugare electrocasnic: "<<e.what()<<"\n";
        }
    }


        else if(opt==2){
            string tip=citeste_linie("Tip (Frigider/Televizor/Masina de spalat): ");
            string marca=citeste_linie("Marca: ");
            string model=citeste_linie("Model: ");
            service.sterge_electrocasnic(tip, marca, model);
        }

        else if(opt==3){
            service.afiseaza_catalog();
        }

        else if(opt==4){
            service.afiseaza_aparate_reparate();
        }

        else if(opt==5){
            service.afiseaza_aparate_nereparabile();
        }
    }
}


void meniu_simulare(Service_Manager& service){
    if(!service.poate_functiona()){
        cout<<"Service-ul nu poate functiona: angajati insuficienti.\n";
        return;
    }

    while(true){
        cout<<"\n=== MENIU SIMULARE ===\n";
        cout<<"1) Simulare pas cu pas (ENTER pentru fiecare secunda)\n";
        cout<<"2) Simulare automata (fara pauze)\n";
        cout<<"3) Adauga cerere noua\n";
        cout<<"4) Afiseaza toate cererile\n";
        cout<<"5) Raport cereri invalide\n";
        cout<<"0) Inapoi\n";

        int opt=citeste_optiune("Alegere: ", 0, 5);
        if(opt==0) 
            return;

        //simulare pas cu pas
        if(opt==1){
            simulare_pas_cu_pas(service);
        }

        //simulare rapida 
        else if(opt==2){
            cout<<"Pornire simulare automata\n";
            service.simulare();
            cout<<"Simulare terminata.\n";
        }

        //adauga cerere
        else if(opt==3){
            string tip=citeste_linie("Tip aparat (Frigider/Televizor/Masina de spalat): ");
            string marca=citeste_linie("Marca: ");
            string model=citeste_linie("Model: ");
            int complex=citeste_optiune("Complexitate (0..5): ", 0, 5);

            auto cerere=make_shared<Cerere_reparatie>(tip, marca, model, complex);
            service.proceseaza_cerere_noua(cerere);
        }

        //afisare toate cererile
        else if(opt==4){
            service.afiseaza_toate_cererile();
        }

        //cereri invalide 
        else if(opt==5){
            service.afiseaza_aparate_nereparabile();
        }
    }
}

void simulare_pas_cu_pas(Service_Manager& service){
    cout<<"\n--- SIMULARE PAS CU PAS ---\n";
    cout<<"ENTER = continua 1 secunda\n";
    cout<<"M = submeniu actiuni\n";
    cout<<"S = stop simulare\n";

    while(true){
        cout<<"\nApasa ENTER / M / S: ";
        string cmd;
        getline(cin, cmd);

        if(cmd.empty()){
            bool ok=service.secunda();//adica enter
            if(!ok){
                cout<<"Simulare oprita automat.\n";
                return;
            }
        }
        else if(cmd=="S" || cmd=="s"){
            cout<<"Simulare oprita manual.\n";
            return;
        }
        else if(cmd=="M" || cmd=="m"){
            submeniu_simulare(service);
        }
        else{
            cout<<"Comanda invalida.\n";
        }
    }
}

void submeniu_simulare(Service_Manager& service){
    while(true){
        cout<<"\n--- MENIU SIMULARE MANUALA ---\n";
        cout<<"1) Demisie angajat\n";
        cout<<"2) Adauga cerere noua\n";
        cout<<"3) Afiseaza toate cererile\n";
        cout<<"4) Raport cereri in asteptare\n";
        cout<<"0) Inapoi la simulare\n";

        int opt=citeste_optiune("Alegere: ", 0, 4);
        if(opt==0) return;

        if(opt==1){
            string cnp=citeste_linie("CNP angajat: ");
            service.demisie_angajat(cnp);
        }
        else if(opt==2){
            string tip=citeste_linie("Tip aparat: ");
            string marca=citeste_linie("Marca: ");
            string model=citeste_linie("Model: ");
            int complex=citeste_optiune("Complexitate (0..5): ", 0, 5);

            auto cerere=make_shared<Cerere_reparatie>(tip, marca, model, complex);
            service.proceseaza_cerere_noua(cerere);
        }
        else if(opt==3){
            service.afiseaza_toate_cererile();
        }
        else if(opt==4){
            ofstream g("reports/cereri_asteptare_grupate.csv");
            service.cereri_asteptare_grupate(g);
            cout<<"Raport salvat in reports/cereri_asteptare_grupate.csv\n";
            g.close();
        }
    }
}

void meniu_raportari(Service_Manager& service){
    while(true){
        cout<<"\n=== MENIU RAPORTARI ===\n";
        cout<<"1) Top 3 salarii (CSV)\n";
        cout<<"2) Tehnician cu reparatia maxima (CSV)\n";
        cout<<"3) Cereri in asteptare grupate (CSV)\n";
        cout<<"0) Inapoi\n";

        int opt=citeste_optiune("Alegere: ", 0, 3);
        if(opt==0) return;

        if(opt==1){
            ofstream f("reports/top3_salarii.csv");
            service.top3_salarii(f);
            cout<<"Raport salvat in reports/top3_salarii.csv\n";
            f.close();
        }
        else if(opt==2){
            ofstream f("reports/tehnician_reparatie_max.csv");
            service.tehnician_reparatie_max(f);
            cout<<"Raport salvat in reports/tehnician_reparatie_max.csv\n";
            f.close();
        }
        else if(opt==3){
            ofstream f("reports/cereri_asteptare_grupate.csv");
            service.cereri_asteptare_grupate(f);
            cout<<"Raport salvat in reports/cereri_asteptare_grupate.csv\n";
            f.close();
        }
    }
}

