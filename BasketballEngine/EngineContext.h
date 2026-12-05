#ifndef BASKETBALLENGINE_LIBRARY_H
#define BASKETBALLENGINE_LIBRARY_H
#include "BasketballEngine.h"
#include "cpp/loggers/ShotLogger.h"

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
};
extern "C" {

    __declspec(dllexport)
    bool CreateBasketballEngine();

    __declspec(dllexport)
    bool DestroyBasketballEngine();

    __declspec(dllexport)
    bool StartGame(int gameId);

    __declspec(dllexport)
    void GetPlayerPositions(int gameID, Coordinate* positions);

    __declspec(dllexport)
    bool GetGameSnapshot(int gameId, GameSnapshot* gameSnapshot);
}
#endif // BASKETBALLENGINE_LIBRARY_H