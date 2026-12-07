#ifndef BASKETBALLENGINE_LIBRARY_H
#define BASKETBALLENGINE_LIBRARY_H
#include "BasketballEngine.h"

struct GameSnapshot;
class EngineContext {
    std::unique_ptr<BasketballEngine> engine;
public:
    void hello() const;
    bool CreateBasketballEngine();
    bool DestroyBasketballEngine();
    void GetPlayerPositions(int gameID, Coordinate *positions) const;
    bool GetGameSnapshot(int gameId, GameSnapshot* gameSnapshot) const;
    bool StartGame(int gameId) const;
    bool CreateLeague(const string &name, int teams) const;
};
#endif // BASKETBALLENGINE_LIBRARY_H