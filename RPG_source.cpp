// dungeon.cpp
// 던전 RPG - 3 스테이지 / 각 스테이지 보스
// C++ 콘솔 게임 (Windows)

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>

using namespace std;

// === 잠시 멈추기 ===
void wait(int ms) {
    this_thread::sleep_for(chrono::milliseconds(ms));
}

// === 화면 지우기 ===
void cls() {
    system("cls");
}

// === ANSI 색상 ===
const string RESET = "\033[0m";
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN = "\033[36m";
const string BOLD = "\033[1m";

// === HP 막대 그리기 ===
void drawHp(int hp, int maxHp, int len = 20) {
    int n = (hp * len) / maxHp;
    cout << "[";
    for (int i = 0; i < len; i++) {
        if (i < n) cout << "#";
        else       cout << "-";
    }
    cout << "]";
}

// =================================================
//  캐릭터 베이스 클래스
// =================================================
class Character {
public:
    string name;
    int hp, maxHp;
    int atk, def;

    Character(string n, int h, int a, int d) {
        name = n;
        hp = maxHp = h;
        atk = a;
        def = d;
    }

    bool alive() { return hp > 0; }

    virtual void getHit(int dmg) {
        int real = dmg - def;
        if (real < 1) real = 1;
        hp -= real;
        if (hp < 0) hp = 0;
    }
};

// =================================================
//  플레이어
// =================================================
class Player : public Character {
public:
    int potions;
    int level;
    int exp;
    bool defending;

    Player(string n) : Character(n, 100, 20, 5) {
        potions = 3;
        level = 1;
        exp = 0;
        defending = false;
    }

    void heal(int amt) {
        hp += amt;
        if (hp > maxHp) hp = maxHp;
    }

    bool usePotion() {
        if (potions <= 0) return false;
        potions--;
        heal(50);
        return true;
    }

    // 방어 상태면 피해 절반
    void getHit(int dmg) override {
        int real = dmg - def;
        if (real < 1) real = 1;
        if (defending) real = real / 2;
        if (real < 1) real = 1;
        hp -= real;
        if (hp < 0) hp = 0;
    }

    void gainExp(int e) {
        exp += e;
        while (exp >= level * 50) {
            exp -= level * 50;
            level++;
            maxHp += 20;
            hp = maxHp;
            atk += 5;
            def += 2;
            cout << YELLOW << "*** 레벨업! Lv." << level << " ***" << RESET << endl;
        }
    }
};

// =================================================
//  몬스터 베이스
// =================================================
class Monster : public Character {
public:
    int expReward;
    int turn;

    Monster(string n, int h, int a, int d, int exp) : Character(n, h, a, d) {
        expReward = exp;
        turn = 0;
    }

    virtual int doAttack() {
        turn++;
        return atk + (rand() % 5) - 2;
    }

    virtual string attackName() {
        return "공격";
    }

    virtual void drawArt() {
        cout << "    ,--.    " << endl;
        cout << "   ( oo )   " << endl;
        cout << "    \\--/    " << endl;
    }

    virtual bool isBoss() { return false; }
};

// === 일반 몬스터 ===
class Goblin : public Monster {
public:
    Goblin() : Monster("고블린", 30, 10, 1, 20) {}
    void drawArt() override {
        cout << "    ,--.    " << endl;
        cout << "   ( oo )   " << endl;
        cout << "    \\^^/    " << endl;
        cout << "    /||\\    " << endl;
    }
};

class Bat : public Monster {
public:
    Bat() : Monster("박쥐", 25, 8, 0, 15) {}
    void drawArt() override {
        cout << "  /\\___/\\   " << endl;
        cout << " ( =o.o= )  " << endl;
        cout << "   > ^ <    " << endl;
    }
};

class Zombie : public Monster {
public:
    Zombie() : Monster("좀비", 50, 15, 2, 35) {}
    void drawArt() override {
        cout << "    .--.    " << endl;
        cout << "   /xxxx\\   " << endl;
        cout << "   | uu |   " << endl;
        cout << "   /----\\   " << endl;
    }
};

class Ghost : public Monster {
public:
    Ghost() : Monster("유령", 40, 18, 1, 30) {}
    void drawArt() override {
        cout << "   .---.    " << endl;
        cout << "  /o   o\\   " << endl;
        cout << "  |  -  |   " << endl;
        cout << "  \\~~~~~/   " << endl;
    }
};

class FireSpirit : public Monster {
public:
    FireSpirit() : Monster("화염정령", 70, 22, 3, 60) {}
    void drawArt() override {
        cout << "    (*)     " << endl;
        cout << "   (***)    " << endl;
        cout << "  ( *** )   " << endl;
        cout << "   \\***/    " << endl;
    }
};

class Drake : public Monster {
public:
    Drake() : Monster("드레이크", 80, 20, 5, 70) {}
    void drawArt() override {
        cout << "   /\\__/\\   " << endl;
        cout << "  ( o  o )  " << endl;
        cout << "   \\----/   " << endl;
        cout << "   /|  |\\   " << endl;
    }
};

// =================================================
//  보스들 (패턴 공격)
// =================================================
class GoblinKing : public Monster {
public:
    GoblinKing() : Monster("고블린 킹", 80, 15, 3, 60) {}

    // 3턴마다 강타
    int doAttack() override {
        turn++;
        if (turn % 3 == 0) return atk * 2;
        return atk + (rand() % 5) - 2;
    }

    string attackName() override {
        if (turn % 3 == 0) return "강타!!!";
        return "도끼 휘두르기";
    }

    bool isBoss() override { return true; }

    void drawArt() override {
        cout << "    ,--.--.    " << endl;
        cout << "   /  WWW  \\   " << endl;
        cout << "  | () () |  " << endl;
        cout << "   \\  __  /    " << endl;
        cout << "   /|####|\\    " << endl;
        cout << "  d |####| b   " << endl;
    }
};

class SkeletonMage : public Monster {
public:
    SkeletonMage() : Monster("스켈레톤 메이지", 120, 20, 5, 100) {}

    // 4턴마다 회복, 짝수턴 파이어볼
    int doAttack() override {
        turn++;
        if (turn % 4 == 0) {
            hp += 25;
            if (hp > maxHp) hp = maxHp;
            return 0; // 공격 안 함
        }
        if (turn % 2 == 0) return atk + 10;
        return atk + (rand() % 5) - 2;
    }

    string attackName() override {
        if (turn % 4 == 0) return "회복 마법";
        if (turn % 2 == 0) return "파이어볼!!";
        return "암흑 마법";
    }

    bool isBoss() override { return true; }

    void drawArt() override {
        cout << "    .---.     " << endl;
        cout << "   / O O \\    " << endl;
        cout << "  |   ^   |   " << endl;
        cout << "   \\ \\_/ /    " << endl;
        cout << "  /|MAGIC|\\   " << endl;
        cout << "   |#####|    " << endl;
    }
};

class Dragon : public Monster {
public:
    bool enraged;

    Dragon() : Monster("고대 용", 200, 25, 8, 200) {
        enraged = false;
    }

    // HP 50% 이하시 분노, 3턴마다 브레스
    int doAttack() override {
        turn++;
        if (!enraged && hp < maxHp / 2) {
            enraged = true;
            atk += 10;
            return -1; // 분노 신호
        }
        if (turn % 3 == 0) return atk + 15;
        return atk + (rand() % 7) - 2;
    }

    string attackName() override {
        if (turn % 3 == 0) return "화염 브레스!!!";
        return "발톱 강타";
    }

    bool isBoss() override { return true; }

    void drawArt() override {
        cout << "     _-====-_      " << endl;
        cout << "   /  ( ~~ )  \\    " << endl;
        cout << "  |   ######   |   " << endl;
        cout << "   \\__######__/    " << endl;
        cout << "   /|\\######/|\\    " << endl;
        cout << "  ~~~  ####  ~~~   " << endl;
    }
};

// =================================================
//  전투
// =================================================
bool battle(Player& p, Monster* m) {
    bool boss = m->isBoss();

    // 보스 등장
    if (boss) {
        cls();
        cout << "\n\n";
        cout << RED << BOLD << "       !!! 보스 출현 !!!" << RESET << endl;
        cout << "\n     " << m->name << "이(가) 나타났다!" << endl;
        wait(1500);
    }

    while (p.alive() && m->alive()) {
        cls();

        // 적 표시
        cout << "================================" << endl;
        if (boss) cout << RED << BOLD;
        else      cout << YELLOW;
        m->drawArt();
        cout << RESET;
        cout << "        " << m->name << endl;
        cout << "  HP ";
        drawHp(m->hp, m->maxHp);
        cout << " " << m->hp << "/" << m->maxHp << endl;
        cout << "================================" << endl;

        // 플레이어 상태
        cout << "\n" << p.name << " Lv." << p.level << "  HP ";
        drawHp(p.hp, p.maxHp);
        cout << " " << p.hp << "/" << p.maxHp;
        cout << "  포션:" << p.potions << endl;

        // 메뉴
        cout << "\n1. 공격" << endl;
        cout << "2. 강공격 (2배, 적중 50%)" << endl;
        cout << "3. 방어 (피해 절반)" << endl;
        cout << "4. 포션 (HP +50)" << endl;
        if (!boss) cout << "5. 도망" << endl;
        cout << ">> ";

        int sel;
        cin >> sel;

        p.defending = false;
        bool acted = true;

        if (sel == 1) {
            // 일반 공격 (15% 크리)
            int dmg = p.atk + (rand() % 5) - 2;
            bool crit = (rand() % 100) < 15;
            if (crit) dmg = (int)(dmg * 1.5);
            m->getHit(dmg);
            if (crit) cout << YELLOW << ">> 크리티컬! " << RESET;
            else      cout << ">> 공격! ";
            cout << m->name << "에게 " << dmg << " 데미지!" << endl;
            wait(700);
        }
        else if (sel == 2) {
            if ((rand() % 100) < 50) {
                int dmg = p.atk * 2;
                m->getHit(dmg);
                cout << YELLOW << ">> 강공격 명중! " << dmg << " 데미지!" << RESET << endl;
            }
            else {
                cout << RED << ">> 강공격 빗나감!" << RESET << endl;
            }
            wait(700);
        }
        else if (sel == 3) {
            p.defending = true;
            cout << CYAN << ">> 방어 자세!" << RESET << endl;
            wait(500);
        }
        else if (sel == 4) {
            if (p.usePotion()) {
                cout << GREEN << ">> 포션 사용! HP +50" << RESET << endl;
            }
            else {
                cout << ">> 포션이 없습니다." << endl;
                acted = false;
            }
            wait(700);
        }
        else if (sel == 5 && !boss) {
            if ((rand() % 100) < 50) {
                cout << ">> 도망 성공!" << endl;
                wait(700);
                return true;
            }
            else {
                cout << RED << ">> 도망 실패!" << RESET << endl;
                wait(700);
            }
        }
        else {
            cout << "잘못된 입력!" << endl;
            wait(500);
            continue;
        }

        if (!m->alive()) break;

        // === 몬스터 턴 ===
        if (acted) {
            int dmg = m->doAttack();

            if (dmg == -1) {
                // 드래곤 분노
                cout << "\n" << RED << BOLD;
                cout << ">>> 고대 용이 분노했다! (공격력 +10) <<<" << RESET << endl;
                wait(1200);
            }
            else if (dmg == 0) {
                // 회복 마법
                cout << "\n>> " << m->name << "이(가) 회복 마법! (+25 HP)" << endl;
                wait(1000);
            }
            else {
                cout << "\n";
                string an = m->attackName();
                // 공격명에 ! 있으면 강공격으로 표시
                bool heavy = an.find('!') != string::npos;
                if (heavy) {
                    cout << RED << BOLD << ">>>  " << an << "  <<<" << RESET << endl;
                    wait(700);
                }
                else {
                    cout << ">> " << m->name << "의 " << an << "!" << endl;
                    wait(400);
                }

                int before = p.hp;
                p.getHit(dmg);
                int taken = before - p.hp;

                cout << RED << ">> " << taken << " 데미지!";
                if (p.defending) cout << " (방어로 절반)";
                cout << RESET << endl;
                wait(1000);
            }
        }
    }

    // 결과
    if (p.alive()) {
        cout << "\n" << GREEN << BOLD;
        cout << ">>> " << m->name << " 처치! (+" << m->expReward << " EXP)" << RESET << endl;
        p.gainExp(m->expReward);
        if ((rand() % 100) < 30) {
            p.potions++;
            cout << GREEN << ">>> 포션 획득! (+1)" << RESET << endl;
        }
        wait(1500);
        return true;
    }
    return false;
}

// =================================================
//  화면들
// =================================================
void gameOver() {
    cout << "\n\n";
    cout << RED << BOLD;
    cout << "================================" << endl;
    cout << "        G A M E   O V E R" << endl;
    cout << "================================" << RESET << endl;
}

void victory(Player& p) {
    cout << "\n\n";
    cout << YELLOW << BOLD;
    cout << "================================" << endl;
    cout << "     *** ALL  CLEAR ***" << endl;
    cout << "   당신은 진정한 영웅이다!" << endl;
    cout << "   최종 레벨: " << p.level << endl;
    cout << "================================" << RESET << endl;
}

void stageClear(Player& p, int n) {
    cout << "\n" << YELLOW << BOLD;
    cout << ">>> STAGE " << n << " CLEAR! <<<" << RESET << endl;
    p.heal(p.maxHp / 2);
    p.potions += 2;
    cout << "체력 절반 회복, 포션 +2 획득" << endl;
    cout << "엔터로 계속...";
    cin.ignore();
    cin.get();
}

// =================================================
//  메인
// =================================================

int main() {
    system("chcp 65001 > nul");   // 콘솔을 UTF-8 모드로
    srand((unsigned)time(0));

    cls();
    cout << CYAN << BOLD;
    cout << "================================" << endl;
    cout << "        던 전   R P G" << endl;
    cout << "================================" << RESET << endl;

    cout << "\n영웅의 이름: ";
    string name;
    getline(cin, name);
    if (name.empty()) name = "용사";

    Player p(name);
    cout << "\n" << name << ", 3개의 던전을 클리어하라!" << endl;
    cout << "엔터로 시작...";
    cin.get();

    // === STAGE 1 ===
    cls();
    cout << CYAN << "\n*** STAGE 1: 어두운 동굴 ***" << RESET << endl;
    wait(1500);

    Goblin g;
    if (!battle(p, &g)) { gameOver(); return 0; }
    Bat bat;
    if (!battle(p, &bat)) { gameOver(); return 0; }
    GoblinKing gk;
    if (!battle(p, &gk)) { gameOver(); return 0; }
    stageClear(p, 1);

    // === STAGE 2 ===
    cls();
    cout << CYAN << "\n*** STAGE 2: 저주받은 묘지 ***" << RESET << endl;
    wait(1500);

    Zombie z;
    if (!battle(p, &z)) { gameOver(); return 0; }
    Ghost gh;
    if (!battle(p, &gh)) { gameOver(); return 0; }
    SkeletonMage sm;
    if (!battle(p, &sm)) { gameOver(); return 0; }
    stageClear(p, 2);

    // === STAGE 3 ===
    cls();
    cout << CYAN << "\n*** STAGE 3: 용의 둥지 ***" << RESET << endl;
    wait(1500);

    FireSpirit fs;
    if (!battle(p, &fs)) { gameOver(); return 0; }
    Drake d;
    if (!battle(p, &d)) { gameOver(); return 0; }
    Dragon dr;
    if (!battle(p, &dr)) { gameOver(); return 0; }

    victory(p);
    return 0;
}