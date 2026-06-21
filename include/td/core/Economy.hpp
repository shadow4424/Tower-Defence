#pragma once

namespace td {

class Economy {
public:
    Economy(int startingMoney, int startingLives, int startingScore = 0)
        : money_(startingMoney), lives_(startingLives), score_(startingScore) {}

    bool canAfford(int cost)  const { return money_ >= cost; }
    bool spend(int cost)            { if (!canAfford(cost)) return false; money_ -= cost; return true; }
    void addReward(int amount)      { money_ += amount; score_ += amount; }
    void addScore(int amount)       { score_ += amount; }
    void loseLife(int n = 1)        { lives_ -= n; if (lives_ < 0) lives_ = 0; }
    bool isGameOver()         const { return lives_ <= 0; }

    int money() const { return money_; }
    int lives() const { return lives_; }
    int score() const { return score_; }

    void setMoney(int m) { money_ = m; }
    void setLives(int l) { lives_ = l; }
    void setScore(int s) { score_ = s; }

private:
    int money_;
    int lives_;
    int score_;
};

} // namespace td
