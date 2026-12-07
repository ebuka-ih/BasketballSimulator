namespace Basketball.Services;

public class BasketballEngineService
{
    public bool IsInitialized { get; private set; }

    public bool Initialize()
    {
        if (IsInitialized)
            return true;
        IsInitialized = EngineBridge.CreateBasketballEngine();
        return IsInitialized;
    }
    public bool CreateLeague(string name, int teamCount)
    {
        if (!IsInitialized)
            return false;

        return EngineBridge.CreateLeague(name, teamCount);
    }
}