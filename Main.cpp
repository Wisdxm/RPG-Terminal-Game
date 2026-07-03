#include <iostream>
#include <string>
#include <random>
#include <sstream>

// ============================================================================
// GLOBAL SETUP & UTILITIES
// ============================================================================

std::random_device rd;
std::mt19937 gen(rd());

int rollDice(int min, int max) {
    std::uniform_int_distribution<> dist(min, max);
    return dist(gen);
}

// Safely gets a number from the console without ever breaking std::cin
int getSafeInput() {
    std::string line;
    std::getline(std::cin, line);

    if (line.empty()) return -1;

    std::stringstream ss(line);
    int value;
    if (ss >> value) {
        return value;
    }
    return -1;
}

// ============================================================================
// GAME ENTITIES (DATA STRUCTURES)
// ============================================================================

struct Enemy {
    std::string name;
    int hp = 100;
};

struct Player {
    std::string name;
    int hp = 200;
    int maxHp = 200;
    int souls = 0;
    std::string weaponName = "Iron Sword";
    int potionCount = 2;
    bool hasWonGame = false;

    void resetPlayer() {
        hp = 200;
        souls = 0;
        weaponName = "Iron Sword";
        potionCount = 2;
        hasWonGame = false;
    }

    void handlePlayerDeath() {
        if (hp <= 0) {
            std::cout << "\n" << name << " has died! All items and souls were lost.\n";
            std::cout << "Finding A New Adventurer...\n\n";
            resetPlayer();
        }
    }

    void usePotion() {
        if (potionCount <= 0) {
            std::cout << "You don't have any Health Potions left!\n";
            return;
        }
        if (hp >= maxHp) {
            std::cout << "You are already at maximum health!\n";
            return;
        }

        hp += 25;
        if (hp > maxHp) hp = maxHp;
        potionCount--;
        std::cout << "Drank a Potion! Healed 25 HP. Current HP: " << hp << "/" << maxHp << "\n";
    }

    void printStatus() {
        std::cout << "\n========================================\n";
        std::cout << " HERO: " << name << " | HP: " << hp << "/" << maxHp << " | Souls: " << souls << "\n";
        std::cout << " EQUIPPED WEAPON: " << weaponName << "\n";
        std::cout << " INVENTORY: Health Potions x" << potionCount << "\n";
        std::cout << "========================================\n";
    }
};

// ============================================================================
// SUB-MENUS & GAME LOCATIONS
// ============================================================================

void openInventoryMenu(Player& hero) {
    bool inInventory = true;
    while (inInventory) {
        hero.printStatus();
        std::cout << "What would you like to do?\n";
        std::cout << "1. Drink a Health Potion (+25 HP)\n";
        std::cout << "2. Return to Camp (Main Menu)\n";
        std::cout << "Choice: ";

        int inventoryChoice = getSafeInput();

        switch (inventoryChoice) {
        case 1:
            hero.usePotion();
            break;
        case 2:
            std::cout << "Packing up your gear and heading back to camp...\n";
            inInventory = false;
            break;
        default:
            std::cout << "Invalid selection. Please choose 1 or 2.\n";
            break;
        }
    }
}

void openMysteryShop(Player& hero) {
    bool inShop = true;
    while (inShop) {
        std::cout << "\n--- MYSTERY MERCHANDISER ---\n";
        std::cout << "It seems you could use an elixer or two Adventurer, I've got just what you need'\n";
        std::cout << "Your Souls: " << hero.souls << " | Potions: " << hero.potionCount << "\n\n";
        std::cout << "1. Buy 1 Health Potion (Costs 3 Souls)\n";
        std::cout << "2. Buy 3 Health Potions (Costs 6 Souls)\n";
        std::cout << "3. Buy 10 Health Potions (Costs 15 Souls)\n";
        std::cout << "4. Buy the Emblem of Destiny (Costs 50 Souls) [END GAME]\n";
        std::cout << "5. Leave Shop\n";
        std::cout << "Choice: ";

        int shopChoice = getSafeInput();

        switch (shopChoice) {
        case 1:
            if (hero.souls >= 3) {
                hero.souls -= 3;
                hero.potionCount += 1;
                std::cout << "Purchased 1 Health Potion!\n";
            }
            else {
                std::cout << "'You're short on souls, Adventurer!'\n";
            }
            break;
        case 2:
            if (hero.souls >= 6) {
                hero.souls -= 6;
                hero.potionCount += 3;
                std::cout << "Purchased 3 Health Potions!\n";
            }
            else {
                std::cout << "'You're short on souls, Adventurer!'\n";
            }
            break;
        case 3:
            if (hero.souls >= 15) {
                hero.souls -= 15;
                hero.potionCount += 10;
                std::cout << "Purchased 10 Health Potions!\n";
            }
            else {
                std::cout << "'You're short on souls, Adventurer!'\n";
            }
            break;
        case 4:
            if (hero.souls >= 50) {
                hero.souls -= 50;
                hero.hasWonGame = true;
                inShop = false;
            }
            else {
                std::cout << "'That's an ancient artifact! Yours for just 50 souls!'\n";
            }
            break;
        case 5:
            std::cout << "'Safe travels, adventurer!'\n";
            inShop = false;
            break;
        default:
            std::cout << "Invalid shop option.\n";
            break;
        }
    }
}

void openCraftingBench(Player& hero) {
    std::cout << "\n--- CRAFTING BENCH ---\n";
    std::cout << "Current Souls: " << hero.souls << "\n";
    std::cout << "Upgrade to 'Soul Sword' costs 25 Souls.\n";
    std::cout << "1. Craft Upgrade\n2. Cancel\nChoice: ";

    int craftChoice = getSafeInput();

    if (craftChoice == 1) {
        if (hero.weaponName == "Soul Sword") {
            std::cout << "You already have the Soul Sword equipped!\n";
        }
        else if (hero.souls >= 25) {
            hero.souls -= 25;
            hero.weaponName = "Soul Sword";
            std::cout << "Success! Your Iron Sword transformed into the Soul Sword!\n";
        }
        else {
            std::cout << "You do not have enough souls yet!\n";
        }
    }
}

void enterDungeon(Player& hero) {
    Enemy monster;
    int enemyRoll = rollDice(1, 3);

    if (enemyRoll == 1) {
        monster.name = "Skeleton";
        monster.hp = 60;
    }
    else if (enemyRoll == 2) {
        monster.name = "Zombie";
        monster.hp = 90;
    }
    else {
        monster.name = "Ghost";
        monster.hp = 40;
    }

    std::cout << "\nA wild " << monster.name << " appeared with " << monster.hp << " HP!\n";


    bool inCombat = true;
    while (inCombat && monster.hp > 0 && hero.hp > 0) {
        std::cout << "\n--- COMBAT TURN ---\n";
        std::cout << "Monster: " << monster.name << " (HP: " << monster.hp << ")\n";
        std::cout << "Your HP: " << hero.hp << "/" << hero.maxHp << "\n";
        std::cout << "1. Attack (" << hero.weaponName << ")\n";
        std::cout << "2. Flee back to camp\n";
        std::cout << "Choice: ";

        int combatChoice = getSafeInput();

        if (combatChoice == 2) {
            std::cout << "You panic and sprint out of the dungeon back to camp!\n";
            inCombat = false;
            continue;
        }

        if (combatChoice == 1) {
            // Check if the enemy is a Ghost and rolls a successful dodge (1 in 4 chance)
            if (monster.name == "Ghost" && rollDice(1, 4) == 1) {
                std::cout << "-> You swung at the Ghost, but your sword passed cleanly through empty air! (DODGED)\n";
            }
            else {
                // Normal damage logic if it's not a ghost or if the ghost fails its dodge roll
                int playerDamage = (hero.weaponName == "Soul Sword") ? rollDice(25, 45) : rollDice(10, 25);
                monster.hp -= playerDamage;
                std::cout << "-> You slashed the " << monster.name << " for " << playerDamage << " damage!\n";
            }

            if (monster.hp <= 0) {
                // Set up the updated individual drop rates here!
                int soulsEarned = 0;
                if (monster.name == "Skeleton") soulsEarned = rollDice(1, 3);
                else if (monster.name == "Zombie") soulsEarned = rollDice(3, 6);
                else if (monster.name == "Ghost") soulsEarned = rollDice(2, 4);

                hero.souls += soulsEarned;
                std::cout << "-> You defeated the " << monster.name << " and harvested " << soulsEarned << " Souls!\n";


                int merchantSpawnRoll = rollDice(1, 100);
                if (merchantSpawnRoll <= 40) {
                    std::cout << "\n[!] A strange merchant emerges from the shadows as the monster collapses...\n";
                    openMysteryShop(hero);
                }
                inCombat = false;
                continue;
            }

            int enemyDamage = rollDice(8, 20);
            hero.hp -= enemyDamage;
            std::cout << "-> The " << monster.name << " strikes you back for " << enemyDamage << " damage!\n";

            if (hero.hp <= 0) {
                hero.handlePlayerDeath();
                inCombat = false;
                continue;
            }
        }
        else {
            std::cout << "Invalid choice! Stand your ground or run.\n";
        }
    }
}

// ============================================================================
// MAIN GAME LOOP
// ============================================================================

int main() {
    Player hero;
    std::cout << "Enter your hero's name: ";
    std::getline(std::cin, hero.name);
    if (hero.name.empty()) hero.name = "Adventurer";

    hero.resetPlayer();
    bool isPlaying = true;

    while (isPlaying && !hero.hasWonGame) {
        hero.printStatus();
        std::cout << "--- MAIN CAMP MENU ---\n";
        std::cout << "1. Enter the Dungeon\n";
        std::cout << "2. Use Crafting Bench\n";
        std::cout << "3. Open Inventory\n";
        std::cout << "4. Quit Game\n";
        std::cout << "Choice: ";

        int menuChoice = getSafeInput();

        switch (menuChoice) {
        case 1:
            enterDungeon(hero);
            break;
        case 2:
            openCraftingBench(hero);
            break;
        case 3:
            openInventoryMenu(hero);
            break;
        case 4:
            std::cout << "\nThanks for playing, " << hero.name << "!\n";
            isPlaying = false;
            break;
        default:
            std::cout << "Please select a number from 1 to 4.\n";
            break;
        }
    }if (hero.hasWonGame) { std::cout << "\n============================================================\n";std::cout << "CONGRATULATIONS! You bought the Emblem of Destiny!\n";std::cout << "You have broken the loop and saved your soul. Victory is yours!\n";std::cout << "============================================================\n"; }return 0;
}




// ============================================================================





/*
// Let's create a global variable for the bank to hold your souls
int bankSouls = 0;

// 1. Move the Bank function completely OUTSIDE of main()
// We pass (Player& hero) so the bank can see and edit the player's souls
void openBankMenu(Player& hero) {
    int bankChoice = 0;
    bool inBank = true;

    while (inBank) { // Added a loop so the menu stays open until they choose to leave
        std::cout << "\n--- SHADOW BANK ---\n";
        std::cout << "Your Souls: " << hero.souls << " | Vaulted Souls: " << bankSouls << "\n";
        std::cout << "1. Deposit 10 Souls\n";
        std::cout << "2. Withdraw Souls (+5 Interest)\n";
        std::cout << "3. Return to Main Menu\n";
        std::cout << "Choose an option (1-3): ";
        std::cin >> bankChoice;

        switch (bankChoice) {
        case 1:
            if (hero.souls >= 10) {
                hero.souls -= 10;
                bankSouls += 10; // Save them in our vault variable
                std::cout << "You deposited 10 souls into the vault!\n";
            }
            else {
                std::cout << "The banker sneers. 'Come back when you have at least 10 souls!'\n";
            }
            break; // Every case needs a break

        case 2:
            if (bankSouls >= 10) {
                bankSouls -= 10;
                hero.souls += 15; // Give back the 10 + 5 interest!
                std::cout << "You withdrew your souls plus interest! (+15 Souls)\n";
            }
            else {
                std::cout << "The vault is empty! Deposit some souls first to gain interest!\n";
            }
            break;

        case 3:
            std::cout << "Leaving the bank...\n";
            inBank = false; // Breaks the while loop to go back to main menu
            break;

        default:
            std::cout << "Invalid bank option.\n";
            break;
        }
    }
}

// 2. Your main menu function stays clean and separate
int main() {
    Player hero;
    hero.name = "Adventurer";
    hero.resetPlayer();

    int menuChoice = 0;
    bool isPlaying = true;

    // (Imagine your main menu while loop is here)
    switch (menuChoice) {
    case 1:
        enterDungeon(hero);
        break;
    case 2:
        openCraftingBench(hero);
        break;
    case 3:
        openInventoryMenu(hero);
        break;
    case 4:
        openBankMenu(hero); // Now this calls the separate function perfectly!
        break;              // Fixed: added the missing break
    case 5:
        std::cout << "Thanks for playing!\n";
        isPlaying = false;
        break;
    }
}
*/


/*#pragma once

#include "CoreMinimal.h"
#include "ItemSystem.generated.h"

// 1. Define Item Rarities for a Dark Fantasy Setting
UENUM(BlueprintType)
enum class EItemRarity : uint8
{
    Common    UMETA(DisplayName = "Scavenged"),
    Rare      UMETA(DisplayName = "Sanctified"),
    Epic      UMETA(DisplayName = "Abyssal"),
    Cursed    UMETA(DisplayName = "Cursed") // Perfect for roguelite trade-offs!
};

// 2. The Core Item Struct
USTRUCT(BlueprintType)
struct FDarkFantasyItem
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Properties")
    FString ItemName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Properties")
    EItemRarity Rarity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Combat")
    float ShadowDamageBonus;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Crafting")
    int32 RequiredSoulShards;

    // A boolean flag to handle roguelite logic
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Mechanics")
    bool bLostOnDeath;

    // Constructor to set default values
    FDarkFantasyItem()
    {
        ItemName = "Tattered Cloak";
        Rarity = EItemRarity::Common;
        ShadowDamageBonus = 0.0f;
        RequiredSoulShards = 0;
        bLostOnDeath = true; // Roguelites default to losing items on run failure
    }
};
*/