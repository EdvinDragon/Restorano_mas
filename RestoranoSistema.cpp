#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

const char CDfv[] = "menu.txt";
const char CRfv[] = "recipt.txt";

struct menuItemType{
    string menuItem;
    double price;
};

int getData(menuItemType menuList[]);
void showMenu(menuItemType menuList[]);
void printCheck(menuItemType menuList[]);

int main()
{
    cout << "Sveiki atvyke i Restorana 'Apelsinas' " << endl;
    menuItemType menuList[10];
    getData(menuList);

    int n = -1;
    while ( n != 0 )
    {
        cout << "Pasirinkite: " << endl;
        cout << "1. Perziureti meniu ir uzsakiti" << endl;
        cout << "2. " << endl;
        cout << "0. Iseiti is programos" << endl;
        cin >> n;

        switch (n)
        {
            case 1:
                showMenu(menuList);
                int p, k; // produktas, kiekis
                cout << "Iveskite patiekalo Id(Skaicius pries pavadinimo) ir nustatykite norima kieki" << endl;
                for (p = 0; p < 8; p++) {
                    cin >> p;
                    cin >> k;
                }
                break;
            case 2:

                break;
            case 0:
                cout << "Aciu, kad apsilankete musu restorane!" << endl;
                break;
            default:
                cout << "Neteisingas pasirinkimas, bandykite dar karta." << endl;
                break;
        }
    }
    
    return 0;
}
// ------ ------ Duomenu nuskaiciavimas is txt failo ------ ------
int getData(menuItemType menuList[]) {
    ifstream fd(CDfv);
    int i = 0;
    while ( fd >> menuList[i].menuItem >> menuList[i].price && i < 8 ) {
        i++;
    }
    fd.close();
    return i;
}
// ------ ------ Parodo meniu ------ ------
void showMenu(menuItemType menuList[]) {
    cout << "_-_-_-_ MENIU _-_-_-_" << endl;
    for (int i = 0; i < 8; i++) {
        cout << i+1 << " " << menuList[i].menuItem << menuList[i].price << " Eur" << endl;
    }
    cout << "_-_-_-_-_-_-_-_-_-_-_-_-_- " << endl;
}
void printCheck(menuItemType menuList[], int p[], int k[]) {
    ofstream fr(CRfv);
    double PVM = 0.21;
    double s = 0;

    for (int i=0; i<8; i++) {
        int id = p[i];
        double temp = menuList[id].price * k[i];
        s = s + temp;

        fr << k[i] << "  " << left << setw(35) << menuList[id].menuItem << fixed << setprecision(2) << temp << "Eur" << endl;
    }
    double mokesciai = s * PVM;
    double ss = s * PVM;

    fr << "Mokesciai (21%) " << setw(24) << right << fixed << setprecision(2) << mokesciai << "Eur." <<  endl;
    fr << "Galutine suma " << setw(26) << right << fixed << setprecision(2) << ss << "Eur." << endl;

    fr.close();
 }