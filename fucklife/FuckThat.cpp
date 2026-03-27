#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <ctime>

// 1. 추상 기초 클래스: 다형성의 핵심
class Entity {
protected:
    std::string name;
    int energy;

public:
    Entity(std::string n, int e) : name(n), energy(e) {}
    virtual ~Entity() = default;

    // 순수 가상 함수: 자식 클래스에서 반드시 구현해야 함
    virtual void update() = 0;
    virtual void interact(Entity* other) = 0;

    bool isAlive() const { return energy > 0; }
    std::string getName() const { return name; }
    int getEnergy() const { return energy; }
};

// 2. 식물 클래스: 스스로 에너지를 회복함
class Plant : public Entity {
public:
    Plant(std::string n) : Entity(n, 15) {}

    void update() override {
        energy += 2; // 광합성
        std::cout << "[숲] " << name << "이(가) 햇빛을 받아 성장합니다. (Energy: " << energy << ")\n";
    }

    void interact(Entity* other) override {
        // 식물은 능동적으로 상호작용하지 않음
    }
};

// 3. 초식동물 클래스: 에너지를 소비하며 식물을 먹음
class Herbivore : public Entity {
public:
    Herbivore(std::string n) : Entity(n, 30) {}

    void update() override {
        energy -= 5; // 활동으로 인한 에너지 소모
        std::cout << "[이동] " << name << "이(가) 풀을 찾아 헤맵니다. (Energy: " << energy << ")\n";
    }

    void interact(Entity* other) override {
        if (auto p = dynamic_cast<Plant*>(other)) {
            if (p->isAlive()) {
                std::cout << "[식사] " << name << "이(가) " << p->getName() << "을(를) 뜯어먹습니다!\n";
                energy += 10;
                // 실제 환경에선 식물의 에너지를 깎는 로직이 들어감
            }
        }
    }
};

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // 현대적 C++: Raw pointer 대신 스마트 포인터 관리
    std::vector<std::unique_ptr<Entity>> world;

    world.push_back(std::make_unique<Plant>("Oak Tree"));
    world.push_back(std::make_unique<Herbivore>("Rabbit"));

    std::cout << "--- 시뮬레이션 시작 ---\n";

    for (int day = 1; day <= 3; ++day) {
        std::cout << "\n[Day " << day << "]\n";

        // 모든 개체 업데이트
        for (auto& e : world) {
            if (e->isAlive()) e->update();
        }

        // 개체 간 상호작용 (간단한 예시)
        world[1]->interact(world[0].get());

        if (!world[1]->isAlive()) {
            std::cout << world[1]->getName() << "이(가) 굶어 죽었습니다...\n";
            break;
        }
    }

    return 0;
}

# 커밋 2차