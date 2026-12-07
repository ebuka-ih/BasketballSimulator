//
// Created by william on 12/4/2026.
//

#ifndef BASKETBALLENGINE_PERSISTENTOBJECT_H
#define BASKETBALLENGINE_PERSISTENTOBJECT_H
class PersistentObject {
    int id = -1;
protected:
    explicit PersistentObject(const int id = -1) : id(id) {};
public:

    [[nodiscard]] int getId() const { return id; }
    [[nodiscard]] bool hasId() const { return id >= 0; }

private:
    void setId(const int newId) {id = newId;}
    friend class PlayerRepository;
    friend class LeagueRepository;
    friend class TeamRepository;
};
#endif //BASKETBALLENGINE_PERSISTENTOBJECT_H