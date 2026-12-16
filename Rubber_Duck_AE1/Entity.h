#pragma once
#include <iostream>
class Entity
{
public:
    int Health;
    int MaxHealth;
    int Energy;
    int MaxEnergy;
    float EndTurnRecharge;
    int HitChance;
    int Damage;
    bool HasHealed;
    

    int TakeDmg(int dmg)
    {
        int damage = dmg;
        Health -= damage;

        //if (Health <= 0)
        //{
        //    std::cout << "\ndied...";
        //}
        
        return Health;
    }
};

