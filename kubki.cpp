#include <iostream>
#include <vector>

#include "TSubstance.h"
#include "TCup.h"

using namespace std;

main()
{   
    cout << endl;

    cout << "------------ Kubek 1 ------------" << endl;
    TCup kubek1;
    kubek1.add(substancje[0], 100);
    kubek1.add(substancje[1], 50);
    kubek1.show();

    cout << "------------ Kubek 2 ------------" << endl;
    TCup kubek2;
    kubek2.add("mleko",90);
    kubek2.add("oliwa",70);
    kubek2.show();

    cout << "------------ Kubek 3 ------------" << endl;
    TCup kubek3(300);
    kubek3.show();

    cout << "--- Wlewanie po 50% kubka 1 i 2 do kubka 3 ---" << endl;

    kubek3.mix(&kubek1, 50, &kubek2, 50);

    cout << "------------ Kubek 3 ------------" << endl;
    kubek3.show();

    cout << "--------- Dodanie mleka do 30% masy ---------" << endl;
    kubek3.perc_to_mass("oliwa",30);

    cout << "------------ Kubek 3 ------------" << endl;
    kubek3.show();

    cout << "--------- Dodanie wody do 35% objetosci ---------" << endl;
    kubek3.perc_to_volume(substancje[1],35);

    cout << "------------ Kubek 3 ------------" << endl;
    kubek3.show();

        cout << "--------- Dodanie wody do 35% objetosci ---------" << endl;
    kubek3.perc_to_volume(substancje[1],35);

    cout << "-------- Przelanie Kubka 3 --------" << endl;
    kubek3.add("mleko",180);
    cout << "------------ Kubek 3 ------------" << endl;
    kubek3.show();

    return 0;
}
