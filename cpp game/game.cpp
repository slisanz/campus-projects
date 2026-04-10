#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <limits>
#include <algorithm>

using namespace std;

struct Player {
    string name;
    int level = 1;
    int exp = 0;
    int expToNext = 50;

    int maxHp = 100;
    int hp = 100;
    int baseAttack = 15;
    int defense = 5;

    int gold = 50;
    int potions = 2;

    int weaponLevel = 1;
    int armorLevel = 1;
};

struct Enemy {
    string name;
    int hp;
    int attack;
    int defense;
    int expReward;
    int goldReward;
};

random_device rd;
mt19937 gen(rd());

int randInt(int minVal, int maxVal) {
    uniform_int_distribution<> dist(minVal, maxVal);
    return dist(gen);
}

int getIntInput(int minVal, int maxVal) {
    int choice;
    while (true) {
        cin >> choice;
        if (!cin.fail() && choice >= minVal && choice <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        cout << "Input tidak valid. Masukkan angka " << minVal << " - " << maxVal << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void showStatus(const Player& p) {
    cout << "\n=== STATUS PLAYER ===\n";
    cout << "Nama        : " << p.name << "\n";
    cout << "Level       : " << p.level << "\n";
    cout << "EXP         : " << p.exp << " / " << p.expToNext << "\n";
    cout << "HP          : " << p.hp << " / " << p.maxHp << "\n";
    cout << "Attack      : " << p.baseAttack + (p.weaponLevel - 1) * 5 << "\n";
    cout << "Defense     : " << p.defense + (p.armorLevel - 1) * 3 << "\n";
    cout << "Gold        : " << p.gold << "\n";
    cout << "Potion      : " << p.potions << "\n";
    cout << "Weapon Lv   : " << p.weaponLevel << "\n";
    cout << "Armor Lv    : " << p.armorLevel << "\n";
}

void levelUp(Player& p) {
    while (p.exp >= p.expToNext) {
        p.exp -= p.expToNext;
        p.level++;
        p.expToNext = 50 + (p.level - 1) * 30;

        p.maxHp += 20;
        p.baseAttack += 5;
        p.defense += 2;
        p.hp = p.maxHp;

        cout << "\n*** LEVEL UP! Sekarang level " << p.level << " ***\n";
        cout << "HP, Attack, dan Defense meningkat!\n";
        cout << "HP penuh dipulihkan.\n";
    }
}

Enemy generateEnemy(int playerLevel) {
    int type = randInt(1, 4);

    if (type == 1) {
        return {"Slime", 30 + playerLevel * 10, 8 + playerLevel * 2, 2 + playerLevel, 20, 15};
    } else if (type == 2) {
        return {"Goblin", 45 + playerLevel * 12, 12 + playerLevel * 3, 4 + playerLevel, 30, 25};
    } else if (type == 3) {
        return {"Wolf", 55 + playerLevel * 14, 14 + playerLevel * 3, 5 + playerLevel, 35, 30};
    } else {
        return {"Bandit", 70 + playerLevel * 15, 16 + playerLevel * 4, 6 + playerLevel, 50, 40};
    }
}

int calcDamage(int attack, int defense) {
    int dmg = attack - defense;
    if (dmg < 1) dmg = 1;
    int variation = randInt(-2, 3);
    dmg += variation;
    if (dmg < 1) dmg = 1;
    return dmg;
}

void battle(Player& p, Enemy e) {
    cout << "\n=== BATTLE START ===\n";
    cout << "Musuh muncul: " << e.name << "\n";

    bool defending = false;

    while (p.hp > 0 && e.hp > 0) {
        cout << "\n---------------------------------\n";
        cout << "Player HP: " << p.hp << "/" << p.maxHp
             << " | Potion: " << p.potions
             << " | Gold: " << p.gold << "\n";
        cout << e.name << " HP: " << e.hp << "\n";
        cout << "1. Attack\n";
        cout << "2. Defend\n";
        cout << "3. Use Potion\n";
        cout << "4. Run\n";
        cout << "Pilih aksi: ";

        int action = getIntInput(1, 4);

        if (action == 1) {
            int playerAttack = p.baseAttack + (p.weaponLevel - 1) * 5;
            int damage = calcDamage(playerAttack, e.defense);
            e.hp -= damage;
            cout << "Kamu menyerang dan memberi " << damage << " damage.\n";
        } else if (action == 2) {
            defending = true;
            cout << "Kamu bersiap bertahan. Damage musuh berkurang.\n";
        } else if (action == 3) {
            if (p.potions > 0) {
                p.potions--;
                int heal = 35;
                p.hp += heal;
                if (p.hp > p.maxHp) p.hp = p.maxHp;
                cout << "Kamu menggunakan potion dan memulihkan " << heal << " HP.\n";
            } else {
                cout << "Potion habis!\n";
                continue;
            }
        } else if (action == 4) {
            int chance = randInt(1, 100);
            if (chance <= 50) {
                cout << "Kamu berhasil kabur!\n";
                return;
            } else {
                cout << "Gagal kabur!\n";
            }
        }

        if (e.hp <= 0) break;

        int enemyAttack = e.attack;
        int playerDefense = p.defense + (p.armorLevel - 1) * 3;

        int damageToPlayer = calcDamage(enemyAttack, playerDefense);
        if (defending) {
            damageToPlayer /= 2;
            if (damageToPlayer < 1) damageToPlayer = 1;
        }

        p.hp -= damageToPlayer;
        cout << e.name << " menyerang dan memberi " << damageToPlayer << " damage.\n";

        defending = false;
    }

    if (p.hp <= 0) {
        cout << "\nKamu kalah dalam pertarungan...\n";
        return;
    }

    cout << "\nKamu menang melawan " << e.name << "!\n";
    cout << "Dapat EXP +" << e.expReward << " dan Gold +" << e.goldReward << "\n";

    p.exp += e.expReward;
    p.gold += e.goldReward;
    levelUp(p);
}

void rest(Player& p) {
    int cost = 15;
    cout << "\nIstirahat di penginapan. Biaya " << cost << gold.\n";
    if (p.gold < cost) {
        cout << "Gold tidak cukup.\n";
        return;
    }
    p.gold -= cost;
    p.hp = p.maxHp;
    cout << "HP kamu pulih penuh.\n";
}

void shop(Player& p) {
    while (true) {
        cout << "\n=== SHOP ===\n";
        cout << "Gold kamu: " << p.gold << "\n";
        cout << "1. Beli Potion (+1) - 10 gold\n";
        cout << "2. Upgrade Weapon - 40 gold\n";
        cout << "3. Upgrade Armor - 35 gold\n";
        cout << "4. Keluar\n";
        cout << "Pilih: ";

        int choice = getIntInput(1, 4);

        if (choice == 1) {
            if (p.gold >= 10) {
                p.gold -= 10;
                p.potions++;
                cout << "Potion bertambah 1.\n";
            } else {
                cout << "Gold tidak cukup.\n";
            }
        } else if (choice == 2) {
            int cost = 40 + (p.weaponLevel - 1) * 20;
            if (p.gold >= cost) {
                p.gold -= cost;
                p.weaponLevel++;
                cout << "Weapon di-upgrade ke level " << p.weaponLevel << ".\n";
            } else {
                cout << "Gold tidak cukup. Biaya upgrade: " << cost << "\n";
            }
        } else if (choice == 3) {
            int cost = 35 + (p.armorLevel - 1) * 20;
            if (p.gold >= cost) {
                p.gold -= cost;
                p.armorLevel++;
                cout << "Armor di-upgrade ke level " << p.armorLevel << ".\n";
            } else {
                cout << "Gold tidak cukup. Biaya upgrade: " << cost << "\n";
            }
        } else {
            break;
        }
    }
}

void explore(Player& p) {
    int event = randInt(1, 100);

    if (event <= 50) {
        Enemy e = generateEnemy(p.level);
        battle(p, e);
    } else if (event <= 65) {
        int goldFound = randInt(10, 30);
        p.gold += goldFound;
        cout << "\nKamu menemukan peti berisi " << goldFound << " gold.\n";
    } else if (event <= 80) {
        p.potions++;
        cout << "\nKamu menemukan 1 potion.\n";
    } else if (event <= 90) {
        int trap = randInt(8, 20);
        p.hp -= trap;
        cout << "\nKamu terkena jebakan dan kehilangan " << trap << " HP.\n";
        if (p.hp < 0) p.hp = 0;
    } else {
        int heal = randInt(10, 25);
        p.hp += heal;
        if (p.hp > p.maxHp) p.hp = p.maxHp;
        cout << "\nKamu menemukan tempat istirahat. HP pulih " << heal << ".\n";
    }

    if (p.hp <= 0) {
        cout << "Kamu tumbang saat menjelajah.\n";
    }
}

int main() {
    Player player;

    cout << "=== SIMPLE C++ RPG GAME ===\n";
    cout << "Masukkan nama karakter: ";
    getline(cin, player.name);

    if (player.name.empty()) player.name = "Hero";

    cout << "\nSelamat datang, " << player.name << "!\n";

    bool running = true;
    while (running && player.hp > 0) {
        cout << "\n=============================\n";
        cout << "1. Explore\n";
        cout << "2. Show Status\n";
        cout << "3. Shop\n";
        cout << "4. Rest\n";
        cout << "5. Quit\n";
        cout << "Pilih menu: ";

        int menu = getIntInput(1, 5);

        switch (menu) {
            case 1:
                explore(player);
                break;
            case 2:
                showStatus(player);
                break;
            case 3:
                shop(player);
                break;
            case 4:
                rest(player);
                break;
            case 5:
                running = false;
                cout << "\nKamu keluar dari game.\n";
                break;
        }

        if (player.hp <= 0) {
            cout << "\nGame Over.\n";
        }
    }

    return 0;
}