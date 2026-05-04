#include "TCup.h"
using namespace std;

TCup::TCup()
{
    cup_volume = 250;
}

TCup::TCup(int velocity_in_ml)
{
    cup_volume = velocity_in_ml;
}

void TCup::add(TSubstance substance, double volume_in_ml)
{
    if(check_if_in_cup(substance))
    {
        volumes[get_substance_id(substance.get_name())] += volume_in_ml / 1e6;
    }
    else
    {
        substances.push_back(substance);
        volumes.push_back(volume_in_ml / 1e6);
    }

    this->act_if_overfilled();
}

void TCup::add(std::string name, double volume_in_ml)
{
    int _id  = get_substance_id(name);

    if (_id >= 0)
    {
        this->add(substancje[_id],volume_in_ml);
    }
}

void TCup::show()
{
    int count = substances.size();

    for (int i = 0; i < count; i++)
    {
        double mass = substances[i].get_ro() * volumes[i] * 1000;
        cout << substances[i].get_name()
            << "; volume: " << volumes[i] * 1e6 << " ml"
            << "; mass: " << mass << " g" << endl;
    }

    cout << endl << endl;

    print_coe_vol();
    print_coe_mass();

    double volume_sum = this->volume_sum();
    
    cout << "Objetosc kubka:  " << cup_volume << " ml" << endl;
    cout << "Wypelnienie kubka:  " << volume_sum / cup_volume * 100 << " %" << endl << endl;

};

int TCup::get_substance_id(string name)
{
    int count = substancje.size();
    int _id = -1;
    bool run = true;

    while (run)
    {
        _id += 1;
        string sub_name  = substancje[_id].get_name();

        if (sub_name == name) run = false;

        if ((_id + 1 == count) && (run == true))
        {
            cout << "Nie znaleziono plynu o podanej nazwie: \"" << name << "\"!\n";
            run = false;
            _id = -1;
        }
        
    }

    return _id;
}

void TCup::print_coe_vol()
{
    int count = substances.size();
    double total_volume = this->volume_sum()/1e6;
    
    // for (int i = 0; i < count; i++)
    // {
    //     total_volume += volumes[i];
    // }

    cout << "Volume coe: ";

    for (int i = 0; i < count; i++)
    {
        cout << volumes[i]/total_volume * 100 << " - ";
    }

    cout << endl;
};

void TCup::print_coe_mass()
{
    int count = substances.size();
    double total_mass = this->mass_sum();
    
    // for (int i = 0; i < count; i++)
    // {
    //     total_mass += volumes[i] * substances[i].get_ro();
    // }

    cout << "Mass coe: ";

    for (int i = 0; i < count; i++)
    {
        cout << (volumes[i] * substances[i].get_ro()) / total_mass * 100 << " - ";
    }

    cout << endl;
};

bool TCup::check_if_in_cup(TSubstance substance)
{
    int count = substances.size();
    bool decision = 0;
    int i = 0;

    while ( i < count & decision == 0 )
    {
        if (substances[i].get_name() == substance.get_name()) decision = 1;
        i++;
    };

    return decision;
};

void TCup::perc_to_volume(TSubstance substance, double percetnage)
{
    double total_volume = this->volume_sum()/1e6;
    double wanted_volume, prev_volume = 0;

    if(check_if_in_cup(substance)) prev_volume = volumes[get_substance_id(substance.get_name())];
    
    wanted_volume = (100 * prev_volume - percetnage * total_volume) / (percetnage - 100);

    wanted_volume *= 1e6;

    this->add(substance,wanted_volume);
};

void TCup::perc_to_volume(string name, double percetnage)
{
    int _id  = get_substance_id(name);

    if (_id >= 0)
    {
        this->perc_to_volume(substancje[_id],percetnage);
    }

};

void TCup::perc_to_mass(TSubstance substance, double percetnage)
{
    double total_mass = this->mass_sum();
    double wanted_mass, prev_mass = 0;

    int _id = get_substance_id(substance.get_name());

    if(check_if_in_cup(substance)) prev_mass = volumes[_id] * substances[_id].get_ro();
    
    wanted_mass = (100 * prev_mass - percetnage * total_mass) / (percetnage - 100);

    this->add(substance, wanted_mass / substances[_id].get_ro() * 1e6);
};

void TCup::perc_to_mass(string name, double percetnage)
{
    int _id  = get_substance_id(name);

    if (_id >= 0)
    {
        this->perc_to_mass(substancje[_id],percetnage);
    }

};

void TCup::empty(double percentage)
{
    if(percentage == 100)
    {
        this->substances.clear();
        this->volumes.clear();
    }
    else
    {
    int count  = this->substances.size();
   
    for (int i = 0; i < count; i++)
    {
        this->volumes[i] = this->volumes[i] * (1 - percentage / 100);  
    }

    }
};

void TCup::mix(TCup* kubek2, double percentage)
{
    // mix kubek1 and kubek2 in kubek1
    int count  = (*kubek2).substances.size();
   
    for (int i = 0; i < count; i++)
    {
        this->add((*kubek2).substances[i],(*kubek2).volumes[i] * 1e6 * percentage / 100);  
    }
    
    (*kubek2).empty(percentage);
    
    this->act_if_overfilled();
};

void TCup::mix(TCup* kubek2, double percentage2, TCup* kubek3, double percentage3)
{
    // mix kubek2 and kubek3 in kubek1
    int count2  = (*kubek2).substances.size();
    int count3  = (*kubek3).substances.size();
   
    for (int i = 0; i < count2; i++)
    {
        this->add((*kubek2).substances[i],(*kubek2).volumes[i] * 1e6 * percentage2 / 100);  
    }
    
    for (int i = 0; i < count3; i++)
    {
        this->add((*kubek3).substances[i],(*kubek3).volumes[i] * 1e6 * percentage3 / 100);  
    }

    (*kubek2).empty(percentage2);
    (*kubek3).empty(percentage3);

    this->act_if_overfilled();
};

double TCup::volume_sum()
{
    double volume_sum = 0;
    int count = substances.size();

    for (int i = 0; i < count; i++)
    {
        volume_sum += volumes[i] * 1e6;
    }

    return volume_sum;
};

double TCup::mass_sum()
{
    double mass_sum = 0;
    int count = substances.size();

    for (int i = 0; i < count; i++)
    {
        mass_sum += volumes[i] * substances[i].get_ro();
    }

    return mass_sum;
};

void TCup::act_if_overfilled()
{
    double volume_sum = this->volume_sum();
    if (cup_volume < volume_sum) 
    {
        cout << "\nKubek przelany!!\n";
        double percentage_to_spill = (volume_sum - cup_volume) / volume_sum * 100;
        this->empty(percentage_to_spill);
        cout << "Przelana objetosc: " << volume_sum - cup_volume << endl;
        // cout << "Procent do odlania: " << percentage_to_spill << endl << endl;
    }
};