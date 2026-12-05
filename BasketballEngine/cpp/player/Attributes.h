//
// Created by william on 9/10/2026.
//

#ifndef BASKETBALLENGINE_ATTRIBUTES_H
#define BASKETBALLENGINE_ATTRIBUTES_H
#include <algorithm>
#include <stdexcept>


class Attributes {
    int finishing;
    int midrange;
    int threePoint;
    int fourPoint;
    int ballHandling;
    int passing;

    int physicalDefense;
    int perimeterDefense;
    int stealing;
    int blocking;
    int rebounding;

    int speed;
    int stamina;

    int clutch;
    int consistency;
    int confidence;

    static int validate(const int value) {
        return ranges::clamp(value, 0, 100);
    }
    public:
    Attributes() : finishing(0), midrange(0), threePoint(0), fourPoint(0),
              ballHandling(50), passing(50),
              physicalDefense(50), perimeterDefense(50), stealing(50),
              blocking(50), rebounding(50),
              speed(50), stamina(50),
              clutch(50), consistency(0), confidence(50) {}
    explicit Attributes(const int (&stats)[16]) : finishing(validate(stats[0])), midrange(validate(stats[1])), threePoint(validate(stats[2])),
                                             fourPoint(validate(stats[3])), ballHandling(validate(stats[4])), passing(validate(stats[5])),
                                             physicalDefense(validate(stats[6])), perimeterDefense(validate(stats[7])), stealing(validate(stats[8])),
                                             blocking(validate(stats[9])), rebounding(validate(stats[10])),speed(validate(stats[11])),
                                             stamina(validate(stats[12])), clutch(validate(stats[13])), consistency(validate(stats[14])), confidence(validate(stats[15])) {}
    [[nodiscard("finishing ignored")]]int getFinishing() const { return finishing; }
    [[nodiscard("midrange ignored")]]int getMidrange() const { return midrange; }
    [[nodiscard("three point ignored")]]int getThreePoint() const { return threePoint; }
    [[nodiscard("four point ignored")]]int getFourPoint() const { return fourPoint; }
    [[nodiscard("ball handling ignored")]]int getBallHandling() const { return ballHandling; }
    [[nodiscard("passing ignored")]]int getPassing() const { return passing; }
    [[nodiscard("physical defense ignored")]]int getPhysicalDefense() const { return physicalDefense; }
    [[nodiscard("perimeter defense ignored")]]int getPerimeterDefense() const { return perimeterDefense; }
    [[nodiscard("stealing ignored")]]int getStealing() const { return stealing; }
    [[nodiscard("blocking ignored")]]int getBlocking() const { return blocking; }
    [[nodiscard("rebounding ignored")]]int getRebounding() const { return rebounding; }
    [[nodiscard("speed ignored")]]int getSpeed() const { return speed; }
    [[nodiscard("stamina ignored")]]int getStamina() const { return stamina; }
    [[nodiscard("clutch ignored")]]int getClutch() const { return clutch; }
    [[nodiscard("consistency ignored")]]int getConsistency() const { return consistency; }
    [[nodiscard("confidence ignored")]]int getConfidence() const { return confidence; }
    void setConsistency(const int value) {
        this->consistency = value;
    }
    void setFinishing(const int value) { this->finishing = validate(value); }
    void setMidrange(const int value) { this->midrange = validate(value); }
    void setThreePoint(const int value) { this->threePoint = validate(value); }
    void setFourPoint(const int value) { this->fourPoint = validate(value); }
    void setBallHandling(const int value) { this->ballHandling = validate(value); }
    void setPhysicalDefense(const int value) { this->physicalDefense = validate(value); }
    void setPerimeterDefense(const int value) { this->perimeterDefense = validate(value); }
    void setStealing(const int value) { this->stealing = validate(value); }
    void setSpeed(const int value) { this->speed = validate(value); }
    void setStamina(const int value) { this->stamina = validate(value); }
    void setClutch(const int value) { this->clutch = validate(value); }
    void setBlocking(const int value) { this->blocking = validate(value); }
    void setPassing(const int value) { this->passing = validate(value); }
    void setRebounding(const int value) { this->rebounding = validate(value); }
    void setConfidence(const int value) { this->confidence = validate(value); }

    [[nodiscard]] int getShootingStat(const ShotZone zone) const {
        switch (zone) {
            case ShotZone::CLOSE_RANGE:
                return finishing;

            case ShotZone::MID_RANGE:
            case ShotZone::DEEP_TWO:
                return midrange;

            case ShotZone::THREE_POINT:
            case ShotZone::DEEP_THREE:
                return threePoint;

            case ShotZone::FOUR_POINT:
            case ShotZone::DEEP_FOUR:
                return fourPoint;
        }
        throw std::invalid_argument("Invalid shot zone");
    }
};


#endif //BASKETBALLENGINE_ATTRIBUTES_H