// Rubber_Duck_AE1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Entity.h"
#include <string>
#include <ctime>
#include <cstdlib>
#include <random>

Entity Player;
Entity Computer;

bool Playerturn = true;

void SetPlayerVariable(Entity &entity)
{
    entity.Health = 100;
    entity.MaxHealth = 100;
    entity.Energy = 100;
    entity.MaxEnergy = 100;
    entity.EndTurnRecharge = 5;
    entity.Damage = 0;
    entity.HitChance = 0;
    entity.HasHealed = false;
}

void EndTurnRecharge()
{
    
    if (Player.Energy < Player.MaxEnergy)
    {
        Player.Energy += Player.EndTurnRecharge;
        std::cout << "\nPlayer energy recharged!" << std::endl;
    }

    if (Computer.Energy < Computer.MaxEnergy)
    {
        Computer.Energy += Computer.EndTurnRecharge;
        std::cout << "\nComputer energy recharged!" << std::endl;
    }
}

void AttackAction()
{
    Entity& target = Playerturn ? Computer : Player;
    Entity& user = Playerturn ? Player : Computer;
    std::default_random_engine re;
    re.seed(time(NULL));
    std::uniform_int_distribution<int> uni(1, 15);

    user.HasHealed = false;
    int DiceRoll = rand() % 101;
    int HitChance = 80;
    user.HitChance = HitChance;
    //std::cout << "\ndice rolled: " << DiceRoll << '\n';
    int Damage = uni(re);
    int EnergyCost = 10;
    //std::cout << "\nhit chance: " << user.HitChance;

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
    if ((DiceRoll <= user.HitChance) && (user.Energy >= EnergyCost))
    {
        user.Energy -= EnergyCost;
        target.TakeDmg(Damage);
        std::cout << "\nhit for: " << Damage << std::endl;
        //std::cout << target.Health;
    }
    else if ((DiceRoll > HitChance) && (user.Energy >= EnergyCost))
    {
        user.Energy -= EnergyCost;
        std::cout << "\nattack missed!" << std::endl;
    }
    else
    {
        std::cout << "\nnot enough energy to attack" << std::endl;
    }
}

void SpecialAttackAction()
{
    Entity& target = Playerturn ? Computer : Player; // my friend lukas told me to use this instead of the if statement below, but i dont understand it
    Entity& user = Playerturn ? Player : Computer;
    std::default_random_engine re;
    re.seed(time(NULL));
    std::uniform_int_distribution<int> uni(5, 25);
    
    user.HasHealed = false;
    int DiceRoll = rand() % 101;
    int HitChance = 50;
    user.HitChance = HitChance;
    //std::cout << "\ndice rolled: " << DiceRoll << '\n';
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
    if ((DiceRoll <= user.HitChance) && (user.Energy >= EnergyCost))
    {
        user.Energy -= EnergyCost;
        target.TakeDmg(Damage);
        std::cout << "\nhit for: " << Damage << std::endl;
        //std::cout << Damage;
    }
    else if ((DiceRoll > HitChance) && (user.Energy >= EnergyCost))
    {
        user.Energy -= EnergyCost;
        std::cout << "\nspecial attack missed!" << std::endl;
    }
    else
    {
        std::cout << "\nnot enough energy to special attack" << std::endl;
    }
}

void RechargeAction()
{
    Entity& target = Playerturn ? Computer : Player;
    Entity& user = Playerturn ? Player : Computer;
    user.HasHealed = false;
    int RechargeMultiplier = 5;
    int HitChangeBuff = 20;

    if (user.Energy < user.MaxEnergy)
    {
        user.Energy += user.EndTurnRecharge * RechargeMultiplier;
        user.EndTurnRecharge = 5;
    }
    
    target.HitChance += HitChangeBuff;
    //std::cout << target.HitChance;
}

void DefendAction()
{
    Entity& target = Playerturn ? Computer : Player;
    Entity& user = Playerturn ? Player : Computer;
    user.HasHealed = false;
    int HitChanceDebuff = 50;
    float EnergyChargeDebuff = 0.30;

    target.EndTurnRecharge -= target.EndTurnRecharge * EnergyChargeDebuff;
    target.HitChance -= HitChanceDebuff;
}

void HealAction()
{
    Entity& target = Playerturn ? Computer : Player;
    Entity& user = Playerturn ? Player : Computer;

    float HealAmount;
    int EnergyCost = 15;

    if ((!user.HasHealed) && (user.Energy >= EnergyCost))
    {
        user.Energy -= EnergyCost;
        HealAmount = user.Energy;
        user.Energy -= HealAmount;
        user.Health += HealAmount;
        user.HasHealed = true;
    }
    else if (user.HasHealed)
    {
        std::cout << "\nuser already healed last turn!";
        Playerturn = false;
    }
    else
    {
        std::cout << "\nnot enough energy to heal";
        Playerturn = false;
    }
    

    if (user.Health > user.MaxHealth)
    {
        user.Health = user.MaxHealth;
    }

}

enum Actions {
    Attack = 1,
    SpecialAttack,
    Recharge,
    Defend,
    Heal
};

enum Actions PlayerAction;

Actions IntToEnum(int input) {
    switch (input) {
        case 1: return Attack;
        case 2: return SpecialAttack;
        case 3: return Recharge;
        case 4: return Defend;
        case 5: return Heal;
    }
}

void UpdatePlayerAction(int action)
{
    //PlayerAction = action;
    switch (action) {
    case 1:
        //std::cout << "player attacks! \n";
        //Computer.TakeDmg(5);
        AttackAction();
        break;
    case 2:
        //std::cout << "player special attacks! \n";
        SpecialAttackAction();
        break;
    case 3:
        RechargeAction();
        //std::cout << "player recharges!\n";
        break;
    case 4:
        DefendAction();
        //std::cout << "player defends!";
        break;
    case 5:
        HealAction();
        //std::cout << "player heals!";
        break;
        }
}

int main()
{
    srand(time(0));
    int PlayerInput;
    SetPlayerVariable(Player);
    SetPlayerVariable(Computer);
    int PlayerScore = 0;
    int ComputerScore = 0;
    bool GameRunning = false;
    std::string YesNoInput;
    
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
    // 
    //}
    GameRunning = true;
        while (GameRunning)
        {
            while ((Player.Health > 0) && (Computer.Health > 0)) {

                std::cout << "\nPlayer health: " << Player.Health;
                std::cout << "\nPlayer energy: " << Player.Energy << std::endl;
                //std::cout << "\nplayer hitchance: " << Player.HitChance;

                std::cout << "\nComputer health: " << Computer.Health;
                std::cout << "\nComputer energy: " << Computer.Energy;
                //std::cout << "\nComputer hitchance: " << Computer.HitChance;

                std::cout << "\nChoose your action: 1. Attack, 2. Special ATk 3.Recharge, 4. Defend, 5. Heal" << std::endl;
                //std::cin >> PlayerAction;

                std::cin >> PlayerInput;
                std::cout << "\x1B[2J\x1B[H";
                while (!(PlayerInput <= 5 && PlayerInput > 0)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "\ninvalid input, try again: ";
                    //PlayerInput = 1;
                    std::cin >> PlayerInput;
                }
                //std::cout << "input is " << PlayerInput;
                if (PlayerInput <= 5)
                {
                    UpdatePlayerAction(PlayerInput);
                    //UpdatePlayerAction(static_cast<Actions>(PlayerInput));
                    //IntToEnum(PlayerInput);
                    Playerturn = false;
                }
                else if (PlayerInput == 5)
                {
                    UpdatePlayerAction(PlayerInput);
                    //IntToEnum(PlayerInput);
                    //UpdatePlayerAction(static_cast<Actions>(PlayerInput));
                }
                else if (PlayerInput > 5)
                {
                    std::cout << "\nChoose your action: 1. Attack, 2. Special ATk 3.Recharge, 4. Defend, 5. Heal" << std::endl;
                    std::cin >> PlayerInput;
                    UpdatePlayerAction(PlayerInput);
                    //UpdatePlayerAction(static_cast<Actions>(PlayerInput));
                    Playerturn = false;
                }

                if (Playerturn == false)
                {
                    std::cout << "\nComputer turn";
                    PlayerInput = rand() % 5 + 1;
                    std::cout << "\nComputer decides to: " << static_cast<Actions>(PlayerInput) << std::endl;
                    UpdatePlayerAction(static_cast<Actions>(PlayerInput));
                    Playerturn = true;
                }
                EndTurnRecharge();
            }
            if (Player.Health <= 0)
            {
                std::cout << "\x1B[2J\x1B[H";
                ComputerScore += 1;
                std::cout << "Computer win!" << std::endl;
            }
            else if (Computer.Health <= 0)
            {
                std::cout << "\x1B[2J\x1B[H";
                PlayerScore += 1;
                std::cout << "Player win!" << std::endl;
            }
            GameRunning = false;
            std::cout << "Score: " << PlayerScore << "-" << ComputerScore << std::endl;
            std::cout << "Do you want to play again? Y/N" << std::endl;
            std::cin >> YesNoInput;

            if ((YesNoInput == "Y") || (YesNoInput == "y"))
            {
                GameRunning = true;
                SetPlayerVariable(Player);
                SetPlayerVariable(Computer);
            }
            else if ((YesNoInput == "N") || (YesNoInput == "n"))
            {
                GameRunning = false;
                exit(0);
            }
        }


    //std::cout << "\n Action: " << PlayerAction;

}
