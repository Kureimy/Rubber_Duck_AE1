// Rubber_Duck_AE1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Entity.h"
#include <string>
Entity Player;
Entity Computer;

void SetPlayerVariable(Entity &entity)
{
    entity.Health = 100;
    entity.Energy = 100;
    entity.EndTurnRecharge = 5;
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
        std::cout << "player attacks for: ";
        break;
    case 2:
        std::cout << "player special attacks!";
        break;
    case 3:
        std::cout << "player recharges!";
        break;
    case 4:
        std::cout << "player defends!";
        break;
    case 5:
        std::cout << "player heals for: ";
        break;
        }
}

int main()
{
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

    //std::cout << "\n Action: " << PlayerAction;

}
