
#include <iostream>
#include <string>
#include <memory>
#include <utility>

using namespace std;

// Menentukan kondisi permainan
enum class GameState {
    Running,
    GameOver,
    Quit
};

// Menentukan jenis monster
enum class EnemyType {
    Slime,
    Goblin,
    Orc
};

class Player; // Forward declaration class Player

// ==================== ENEMY ====================

// Class induk untuk semua monster
class Enemy {
protected:
    string name;       // Nama monster
    int hp;            // HP monster
    int damage;        // Damage serangan monster
    int scoreReward;   // Hadiah skor jika monster dikalahkan

public:
    // Constructor untuk mengisi atribut monster
    Enemy(string n, int h, int d, int s)
        : name(n), hp(h), damage(d), scoreReward(s) {
    }

    virtual ~Enemy() {}

    // Pure virtual function untuk greeting setiap monster
    virtual string getGreeting() const = 0;

    // Mengurangi HP monster ketika terkena serangan
    void takeDamage(int amount) {
        hp -= amount;

        if (hp < 0)
            hp = 0;
    }

    // Mengambil informasi monster
    bool isDead() const { return hp <= 0; }
    string getName() const { return name; }
    int getHp() const { return hp; }
    int getDamage() const { return damage; }
    int getScoreReward() const { return scoreReward; }

    // Deklarasi fungsi untuk menyerang Player
    void attack(Player& target);
};

// ==================== MONSTER ====================

// Monster Slime
class Slime : public Enemy {
public:
    Slime() : Enemy("Slime", 30, 5, 10) {}

    string getGreeting() const override {
        return "Slime: *blub blub*";
    }
};

// Monster Goblin
class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin", 50, 10, 25) {}

    string getGreeting() const override {
        return "Goblin: Hehehe, serahkan hartamu!";
    }
};

// Monster Orc
class Orc : public Enemy {
public:
    Orc() : Enemy("Orc", 80, 15, 50) {}

    string getGreeting() const override {
        return "Orc: GRAAAH! Kuhancurkan kau!";
    }
};

// ==================== PLAYER ====================

// Class untuk mengatur karakter Player
class Player {
private:
    int hp;
    int maxHp;
    int attackPower;
    int healAmount;

public:
    // Constructor untuk status awal Player
    Player() : hp(100), maxHp(100), attackPower(15), healAmount(25) {}

    // Player menyerang monster
    void attack(Enemy& target) {
        target.takeDamage(attackPower);

        cout << ">> Kamu menyerang " << target.getName()
            << " sebesar " << attackPower << " damage!\n";
    }

    // Player memulihkan HP
    void heal() {
        int before = hp;

        hp += healAmount;

        if (hp > maxHp)
            hp = maxHp;

        cout << ">> Kamu memulihkan HP sebesar "
            << hp - before << ".\n";
    }

    // Player melewati giliran
    void skip() {
        cout << ">> Kamu melewati giliran.\n";
    }

    // Player menerima serangan monster
    void takeDamage(int amount) {
        hp -= amount;

        if (hp < 0)
            hp = 0;
    }

    // Mengambil informasi HP Player
    bool isDead() const { return hp <= 0; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
}; // PENTING: Class harus diakhiri dengan titik koma

// ==================== ENEMY ATTACK ====================

// Implementasi fungsi Enemy menyerang Player
void Enemy::attack(Player& target) {
    target.takeDamage(damage);

    cout << "<< " << name << " menyerang kamu sebesar "
        << damage << " damage!\n";
}

// ==================== ENEMY FACTORY ====================

// Factory Pattern untuk membuat objek monster
class EnemyFactory {
public:
    // Membuat monster berdasarkan jenis yang dipilih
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

    // Membuat monster berikutnya secara berurutan
    static unique_ptr<Enemy> createNextEnemy() {
        static int counter = 0;

        // Urutan kemunculan monster
        EnemyType order[3] = {
            EnemyType::Slime,
            EnemyType::Goblin,
            EnemyType::Orc
        };

        // Memilih monster berdasarkan urutan
        EnemyType type = order[counter % 3];

        counter++;

        // Membuat monster melalui Factory
        return createEnemy(type);
    }
};

// ==================== GAME MANAGER ====================

// Singleton Pattern untuk mengatur data permainan
class GameManager {
private:
    int score;
    int killCount;
    GameState state;
    unique_ptr<Enemy> currentMonster;

    // Constructor private agar hanya ada satu instance
    GameManager()
        : score(0), killCount(0), state(GameState::Running) {
    }

public:
    // Mencegah penyalinan objek GameManager
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    // Mengambil satu-satunya instance GameManager
    static GameManager& getInstance() {
        static GameManager instance;
        return instance;
    }

    // Menambahkan skor
    void addScore(int amount) {
        score += amount;
    }

    // Menambahkan jumlah monster yang dikalahkan
    void addKill() {
        killCount++;
    }

    // Mengambil data permainan
    int getScore() const { return score; }
    int getKillCount() const { return killCount; }

    // Mengubah kondisi permainan
    void setState(GameState s) {
        state = s;
    }

    // Mengambil kondisi permainan
    GameState getState() const {
        return state;
    }

    // Menyimpan monster yang sedang dilawan
    void setCurrentMonster(unique_ptr<Enemy> monster) {
        currentMonster = move(monster);
    }

    // Mengambil monster yang sedang aktif
    Enemy* getCurrentMonster() const {
        return currentMonster.get();
    }

    // Mengatur ulang data permainan
    void reset() {
        score = 0;
        killCount = 0;
        state = GameState::Running;
        currentMonster.reset();
    }
};

// ==================== GAME ====================

// Class utama yang mengatur jalannya permainan
class Game {
private:
    Player player;
    int choice;

    // Memunculkan monster berikutnya
    void spawnNextMonster() {
        GameManager& gm = GameManager::getInstance();

        // Membuat monster menggunakan Factory
        gm.setCurrentMonster(EnemyFactory::createNextEnemy());

        cout << "\n*** Monster baru muncul: "
            << gm.getCurrentMonster()->getName() << "! ***\n";

        // Menampilkan greeting monster
        cout << gm.getCurrentMonster()->getGreeting() << "\n";
    }

    // Menampilkan informasi permainan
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

        // Menampilkan pilihan aksi Player
        cout << "[1] Attack  [2] Heal  [3] Skip  [0] Exit\n";
        cout << "Pilihan kamu: ";
    }

    // Membaca input dari Player
    void processInput() {
        if (!(cin >> choice)) {

            // Jika input berakhir
            if (cin.eof()) {
                GameManager::getInstance().setState(GameState::Quit);
                return;
            }

            // Membersihkan input yang tidak valid
            cin.clear();
            cin.ignore(1000, '\n');

            choice = -1;
        }
    }

    // Memproses aksi Player dan monster
    void update() {
        GameManager& gm = GameManager::getInstance();

        // Memastikan permainan masih berjalan
        if (gm.getState() != GameState::Running)
            return;

        // Jika Player memilih Exit
        if (choice == 0) {
            gm.setState(GameState::Quit);
            return;
        }

        // Memeriksa pilihan Player
        if (choice < 1 || choice > 3) {
            cout << "Pilihan tidak valid!\n";
            return;
        }

        Enemy* monster = gm.getCurrentMonster();

        cout << "\n";

        // Menjalankan aksi Player
        if (choice == 1) {
            player.attack(*monster);
        }
        else if (choice == 2) {
            player.heal();
        }
        else {
            player.skip();
        }

        // Mengecek apakah monster sudah mati
        if (monster->isDead()) {

            cout << "\n** " << monster->getName()
                << " berhasil dikalahkan! **\n";

            cout << "+" << monster->getScoreReward()
                << " Score\n";

            // Menambahkan skor dan jumlah kill
            gm.addScore(monster->getScoreReward());
            gm.addKill();

            // Memunculkan monster baru
            spawnNextMonster();

            return;
        }

        // Monster menyerang Player
        monster->attack(player);

        // Mengecek apakah Player kalah
        if (player.isDead()) {
            gm.setState(GameState::GameOver);
        }
    }

public:
    // Constructor Game
    Game() : choice(0) {}

    // Menjalankan permainan
    void run() {
        GameManager& gm = GameManager::getInstance();

        // Mengatur ulang permainan
        gm.reset();

        // Memunculkan monster pertama
        spawnNextMonster();

        // Game Loop
        while (gm.getState() == GameState::Running) {
            render();        // Menampilkan informasi game
            processInput();  // Membaca input Player
            update();        // Memproses aksi dan kondisi game
        }

        // Menampilkan hasil akhir permainan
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

// ==================== MAIN ====================

// Fungsi utama program
int main() {
    cout << "====== MONSTER SPAWN MANAGER ======\n";

    // Membuat objek Game
    Game game;

    // Menjalankan permainan
    game.run();

    return 0;
}
