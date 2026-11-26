
#include <iostream>
#include <string>
#include <memory>
#include <utility>

using namespace std;

enum class GameState {
    Running,
    GameOver,
    Quit
};

enum class EnemyType {
    Slime,
    Goblin,
    Orc
};

class Player;

class Enemy {
protected:
    string name;
    int hp;
    int damage;
    int scoreReward;

public:
    Enemy(string n, int h, int d, int s)
        : name(n), hp(h), damage(d), scoreReward(s) {
    }

    virtual ~Enemy() {}

    virtual string getGreeting() const = 0;

    void takeDamage(int amount) {
        hp -= amount;
        if (hp < 0) hp = 0;
    }

    bool isDead() const { return hp <= 0; }
    string getName() const { return name; }
    int getHp() const { return hp; }
    int getDamage() const { return damage; }
    int getScoreReward() const { return scoreReward; }

    void attack(Player& target);
};

class Slime : public Enemy {
public:
    Slime() : Enemy("Slime", 30, 5, 10) {}

    string getGreeting() const override {
        return "Slime: *blub blub*";
    }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin", 50, 10, 25) {}

    string getGreeting() const override {
        return "Goblin: Hehehe, serahkan hartamu!";
    }
};

class Orc : public Enemy {
public:
    Orc() : Enemy("Orc", 80, 15, 50) {}

    string getGreeting() const override {
        return "Orc: GRAAAH! Kuhancurkan kau!";
    }
};

class Player {
private:
    int hp;
    int maxHp;
    int attackPower;
    int healAmount;

public:
    Player() : hp(100), maxHp(100), attackPower(15), healAmount(25) {}

    void attack(Enemy& target) {
        target.takeDamage(attackPower);

        cout << ">> Kamu menyerang " << target.getName()
            << " sebesar " << attackPower << " damage!\n";
    }

    void heal() {
        int before = hp;

        hp += healAmount;
        if (hp > maxHp) hp = maxHp;

        cout << ">> Kamu memulihkan HP sebesar "
            << hp - before << ".\n";
    }

    void skip() {
        cout << ">> Kamu melewati giliran.\n";
    }

    void takeDamage(int amount) {
        hp -= amount;
        if (hp < 0) hp = 0;
    }

    bool isDead() const { return hp <= 0; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
};

void Enemy::attack(Player& target) {
    target.takeDamage(damage);

    cout << "<< " << name << " menyerang kamu sebesar "
        << damage << " damage!\n";
}

class EnemyFactory {
public:
    static unique_ptr<Enemy> createEnemy(EnemyType type) {
        switch (type) {
        case EnemyType::Slime:
            return unique_ptr<Enemy>(new Slime());

        case EnemyType::Goblin:
            return unique_ptr<Enemy>(new Goblin());

        case EnemyType::Orc:
            return unique_ptr<Enemy>(new Orc());
        }

        return nullptr;
    }

    static unique_ptr<Enemy> createNextEnemy() {
        static int counter = 0;

        EnemyType order[3] = {
            EnemyType::Slime,
            EnemyType::Goblin,
            EnemyType::Orc
        };

        EnemyType type = order[counter % 3];
        counter++;

        return createEnemy(type);
    }
};

class GameManager {
private:
    int score;
    int killCount;
    GameState state;
    unique_ptr<Enemy> currentMonster;

    GameManager()
        : score(0), killCount(0), state(GameState::Running) {
    }

public:
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    static GameManager& getInstance() {
        static GameManager instance;
        return instance;
    }

    void addScore(int amount) {
        score += amount;
    }

    void addKill() {
        killCount++;
    }

    int getScore() const { return score; }
    int getKillCount() const { return killCount; }

    void setState(GameState s) {
        state = s;
    }

    GameState getState() const {
        return state;
    }

    void setCurrentMonster(unique_ptr<Enemy> monster) {
        currentMonster = move(monster);
    }

    Enemy* getCurrentMonster() const {
        return currentMonster.get();
    }

    void reset() {
        score = 0;
        killCount = 0;
        state = GameState::Running;
        currentMonster.reset();
    }
};

class Game {
private:
    Player player;
    int choice;

    void spawnNextMonster() {
        GameManager& gm = GameManager::getInstance();

        gm.setCurrentMonster(EnemyFactory::createNextEnemy());

        cout << "\n*** Monster baru muncul: "
            << gm.getCurrentMonster()->getName() << "! ***\n";

        cout << gm.getCurrentMonster()->getGreeting() << "\n";
    }

    void render() {
        GameManager& gm = GameManager::getInstance();
        Enemy* monster = gm.getCurrentMonster();

        cout << "\n========================================\n";
        cout << " Player HP : " << player.getHp()
            << "/" << player.getMaxHp() << "\n";

        cout << " Monster   : " << monster->getName()
            << " (HP " << monster->getHp() << ")\n";

        cout << " Score     : " << gm.getScore() << "\n";
        cout << " Kill Count: " << gm.getKillCount() << "\n";
        cout << "========================================\n";

        cout << "[1] Attack  [2] Heal  [3] Skip  [0] Exit\n";
        cout << "Pilihan kamu: ";
    }

    void processInput() {
        if (!(cin >> choice)) {
            if (cin.eof()) {
                GameManager::getInstance().setState(GameState::Quit);
                return;
            }

            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }
    }

    void update() {
        GameManager& gm = GameManager::getInstance();

        if (gm.getState() != GameState::Running)
            return;

        if (choice == 0) {
            gm.setState(GameState::Quit);
            return;
        }

        if (choice < 1 || choice > 3) {
            cout << "Pilihan tidak valid!\n";
            return;
        }

        Enemy* monster = gm.getCurrentMonster();

        cout << "\n";

        if (choice == 1) {
            player.attack(*monster);
        }
        else if (choice == 2) {
            player.heal();
        }
        else {
            player.skip();
        }

        if (monster->isDead()) {
            cout << "\n** " << monster->getName()
                << " berhasil dikalahkan! **\n";

            cout << "+" << monster->getScoreReward()
                << " Score\n";

            gm.addScore(monster->getScoreReward());
            gm.addKill();

            spawnNextMonster();
            return;
        }

        monster->attack(player);

        if (player.isDead()) {
            gm.setState(GameState::GameOver);
        }
    }

public:
    Game() : choice(0) {}

    void run() {
        GameManager& gm = GameManager::getInstance();

        gm.reset();
        spawnNextMonster();

        while (gm.getState() == GameState::Running) {
            render();
            processInput();
            update();
        }

        cout << "\n========================================\n";

        if (gm.getState() == GameState::GameOver) {
            cout << "GAME OVER - HP kamu habis!\n";
        }
        else {
            cout << "Kamu mengakhiri permainan.\n";
        }

        cout << "Score akhir       : " << gm.getScore() << "\n";
        cout << "Monster dikalahkan: " << gm.getKillCount() << "\n";
        cout << "========================================\n";
    }
};

int main() {
    cout << "====== MONSTER SPAWN MANAGER ======\n";

    Game game;
    game.run();

    return 0;
}
