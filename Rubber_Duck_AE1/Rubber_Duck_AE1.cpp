// Rubber_Duck_AE1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Entity.h"
#include <string>
#include <ctime>
#include <random>

Entity Player;
Entity Computer;

bool Playerturn = true;


void SetPlayerVariable(Entity &entity)
{
    entity.Health = 100;
    entity.Energy = 1009;
    entity.EndTurnRecharge = 5;
    entity.Damage = 0;
    entity.HitChance = 0;
}

void AttackAction()
{
    Entity& target = Playerturn ? Computer : Player;
    Entity& user = Playerturn ? Player : Computer;
    std::default_random_engine re;
    re.seed(time(NULL));
    std::uniform_int_distribution<int> uni(1, 15);

   
    int DiceRoll = rand() % 101;
    int HitChance = 80;
    std::cout << "dice rolled: " << DiceRoll << '\n';
    int Damage = uni(re);
    int EnergyCost = 10;


    //Entity target;
    //// gets target

    //std::cout << "player turn: " << Playerturn;
    //if (Playerturn)
    //{
    //      target = Computer;
    //}
    //else
    //{
    //      target = Player;
    //}
    
    //target.HitChance = HitChance;
    //hit chance logic
    if ((DiceRoll <= HitChance) && (user.Energy >= EnergyCost))
    {
        user.Energy -= EnergyCost;
        target.TakeDmg(Damage);
        std::cout << "hit for: " << Damage;
        //std::cout << target.Health;
    }
    else if (DiceRoll > HitChance)
    {
        user.Energy -= EnergyCost;
        std::cout << "attack missed!";
    }
    else
    {
        std::cout << "not enough energy";
    }
}

void SpecialAttackAction()
{
    Entity& target = Playerturn ? Computer : Player; // my friend lukas told me to use this instead of the if statement below, but i dont understand it
    Entity& user = Playerturn ? Player : Computer;
    std::default_random_engine re;
    re.seed(time(NULL));
    std::uniform_int_distribution<int> uni(5, 25);
    
    int DiceRoll = rand() % 101;
    int HitChance = 50;
    std::cout << "dice rolled: " << DiceRoll << '\n';
    int Damage = uni(re);
    int EnergyCost = 25;
    //Entity& target;
    //get target

    //if (Playerturn)
    //{
    //    target = Computer;
    //    std::cout << "target: ";
    //}
    //else
    //{
    //    target = Player;
    //}

    //hit chance logic
    if ((DiceRoll <= HitChance) && (user.Energy >= EnergyCost))
    {
        user.Energy -= EnergyCost;
        target.TakeDmg(Damage);
        std::cout << "hit for: " << Damage;
        //std::cout << Damage;
    }
    else if (DiceRoll > HitChance)
    {
        user.Energy -= EnergyCost;
        std::cout << "attack missed!";
    }
    else
    {
        std::cout << "not enough energy";
    }
}

void RechargeAction()
{
    Entity& target = Playerturn ? Computer : Player;
    Entity& user = Playerturn ? Player : Computer;
    int RechargeAmount = 20;
    int HitChangeBuff = 20;

    user.Energy += RechargeAmount;
    target.HitChance += HitChangeBuff;

}


enum Actions {
    Attack = 1,
    SpecialAttack,
    Recharge,
    Defend,
    Heal
};

enum Actions PlayerAction;

void UpdatePlayerAction(Actions action)
{
    PlayerAction = action;
    switch (action) {
    case 1:
        //std::cout << "player attacks! \n";
        //Computer.TakeDmg(5);
        AttackAction();
        break;
    case 2:
        std::cout << "player special attacks! \n";
        SpecialAttackAction();
        break;
    case 3:
        RechargeAction();
        std::cout << "player recharges!";
        break;
    case 4:
        std::cout << "player defends!";
        break;
    case 5:
        std::cout << "player heals!";
        break;
        }
}

int main()
{
    srand(time(0));
    int PlayerInput;
    SetPlayerVariable(Player);
    SetPlayerVariable(Computer);

    
    //PlayerAction = Attack;
    //UpdatePlayerAction();
    //switch (PlayerAction) {
    //case 1:
    //    std::cout << "player attacks for: ";
    //    break;
    //case 2:
    //    std::cout << "player special attacks!";
    //    break;
    //case 3:
    //    std::cout << "player recharges!";
    //    break;
    //case 4:
    //    std::cout << "player defends!";
    //    break;
    //case 5:
    //    std::cout << "player heals for: ";
    //}

    while ((Player.Health > 0) && (Computer.Health > 0)) {

        std::cout << "\nPlayer health: " << Player.Health;
        std::cout << "\nPlayer energy: " << Player.Energy;

        std::cout << "\nComputer health: " << Computer.Health;
        std::cout << "\nComputer energy: " << Computer.Energy;

        std::cout << "\nChoose your action: 1. Attack, 2. Special ATk 3.Recharge, 4. Defend, 5. Heal" << std::endl;
        //std::cin >> PlayerAction;
        std::cin >> PlayerInput;
        if (PlayerInput <= 5)
        {
            UpdatePlayerAction(static_cast<Actions>(PlayerInput));
        }
        else
        {
            std::cout << "\nChoose your action: 1. Attack, 2. Special ATk 3.Recharge, 4. Defend, 5. Heal" << std::endl;
            std::cin >> PlayerInput;
            UpdatePlayerAction(static_cast<Actions>(PlayerInput));
        }



    }


    //std::cout << "\n Action: " << PlayerAction;

}
