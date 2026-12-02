#pragma once
#include <iostream>
class Entity
{
public:
    int Health;
    int Energy;
    float EndTurnRecharge;
    int HitChance;
    int Damage;

    int TakeDmg(int dmg)
    {
        int damage = dmg;
        Health -= damage;

        if (Health <= 0)
        {
            std::cout << "died...";
        }
        
        return Health;
    }
};

