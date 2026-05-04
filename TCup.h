#pragma once
#include <iostream>
#include <vector>

#include "TSubstance.h"

class TCup
{
    std::vector<TSubstance> substances;
    std::vector<double> volumes;
    int cup_volume;

public:
    TCup();
    TCup(int volume_in_ml);
    void add(TSubstance substance, double volume_in_ml);
    void add(std::string name,double volume_in_ml);
    void show();
    void mix(TCup* kubek2, double percentage);
    void mix(TCup* kubek2, double percentage2, TCup* kubek3, double percentage3);
    void perc_to_volume(TSubstance substance, double percetnage);
    void perc_to_volume(std::string name, double percetnage);
    void perc_to_mass(TSubstance substance, double percetnage);
    void perc_to_mass(std::string name, double percetnage);
    

private:
    int get_substance_id(std::string name);
    void print_coe_vol();
    void print_coe_mass();
    bool check_if_in_cup(TSubstance substance);
    void empty(double percentage);
    double volume_sum();
    double mass_sum();

    void act_if_overfilled();
};