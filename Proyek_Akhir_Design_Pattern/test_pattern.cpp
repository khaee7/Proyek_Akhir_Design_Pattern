
#define main game_main
#include "main_komentar.cpp"
#undef main

int main() {

    cout << "=== UJI FACTORY PATTERN ===\n";

    // Membuat tiga jenis monster
    unique_ptr<Enemy> a =
        EnemyFactory::createEnemy(EnemyType::Slime);

    unique_ptr<Enemy> b =
        EnemyFactory::createEnemy(EnemyType::Goblin);

    unique_ptr<Enemy> c =
        EnemyFactory::createEnemy(EnemyType::Orc);

    // Menampilkan informasi setiap monster
    cout << "Dibuat: " << a->getName()
        << " (HP " << a->getHp()
        << ", Damage " << a->getDamage() << ")\n";

    cout << "Dibuat: " << b->getName()
        << " (HP " << b->getHp()
        << ", Damage " << b->getDamage() << ")\n";

    cout << "Dibuat: " << c->getName()
        << " (HP " << c->getHp()
        << ", Damage " << c->getDamage() << ")\n";

    // Menguji urutan monster yang dibuat Factory
    cout << "Urutan createNextEnemy(): ";

    for (int i = 0; i < 6; i++) {

        unique_ptr<Enemy> monster =
            EnemyFactory::createNextEnemy();

        cout << monster->getName();

        if (i < 5)
            cout << " -> ";
    }

    cout << "\n\n";

    cout << "=== UJI SINGLETON PATTERN ===\n";

    // Mengambil dua referensi GameManager
    GameManager& g1 = GameManager::getInstance();
    GameManager& g2 = GameManager::getInstance();

    // Menampilkan alamat kedua instance
    cout << "Alamat g1 : " << &g1 << "\n";
    cout << "Alamat g2 : " << &g2 << "\n";

    // Mengecek apakah kedua referensi mengarah ke objek yang sama
    cout << "g1 dan g2 objek yang sama? "
        << (&g1 == &g2 ? "YA" : "TIDAK") << "\n";

    // Menguji apakah data dapat diakses melalui kedua referensi
    g1.reset();
    g1.addScore(50);

    cout << "g1.addScore(50) -> score lewat g2 = "
        << g2.getScore() << "\n";

    return 0;
}