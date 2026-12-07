using System;
using System.Runtime.InteropServices;

namespace Basketball.Services;

public static partial class EngineBridge
{
    
    private const string Dll = @"C:\Users\william\OneDrive\Documents\BasketballSimulator\BasketballEngine\cmake-build-debug\BasketballEngine.dll";

    [DllImport(Dll, CallingConvention = CallingConvention.Cdecl)]
    public static extern void hello();
    
    
    [LibraryImport(Dll)]
    [return: MarshalAs(UnmanagedType.I1)]
    public static partial bool CreateBasketballEngine();
    
    [DllImport(Dll, CallingConvention = CallingConvention.Cdecl)]
    [return: MarshalAs(UnmanagedType.I1)]
    public static extern bool DestroyBasketballEngine();
    
    [LibraryImport(Dll)]
    [return: MarshalAs(UnmanagedType.I1)]
    public static partial bool StartGame(int gameId);
    
    [LibraryImport(Dll, StringMarshalling = StringMarshalling.Utf8)]
    [return: MarshalAs(UnmanagedType.I1)]
    public static partial bool CreateLeague(string name, int teams);

    [LibraryImport(Dll, EntryPoint = "GetGameSnapshot")] 
    [return: MarshalAs(UnmanagedType.I1)]
    private static partial bool GetGameSnapshotNative(int gameId, out GameSnapshot snapshot);

    public static bool GetGameSnapshot(int gameId, out GameSnapshot snapshot)
    {
        return GetGameSnapshotNative(gameId, out snapshot);
    }
    
}

[StructLayout(LayoutKind.Sequential)]
public struct Coordinate
{
    public int X;
    public int Y;
}

[StructLayout(LayoutKind.Sequential)]
public unsafe struct PlayerSnapshot
{
    private int Id;
    private int Position;
    private byte HasCoordinate;
    private Coordinate coordinate;
    private fixed byte Name[64];

    public int PlayerId => Id;
    public int PlayerPosition => Position;
    public bool HasValidCoordinate => HasCoordinate != 0;
    public Coordinate Coordinate => coordinate;

    public string PlayerName
    {
        get
        {
            fixed (byte* ptr = Name)
            {
                return Marshal.PtrToStringAnsi((IntPtr)ptr) ?? "";
            }
        }
    }
    public void Print()
    {
        Console.WriteLine("===== PLAYER SNAPSHOT =====");
        Console.WriteLine($"Player ID: {PlayerId}");
        Console.WriteLine($"Name: {PlayerName}");
        Console.WriteLine($"Position: {PlayerPosition}");
        Console.WriteLine($"Has Coordinate: {HasValidCoordinate}");

        if (HasValidCoordinate)
        {
            Console.WriteLine($"Coordinate X: {Coordinate.X}");
            Console.WriteLine($"Coordinate Y: {Coordinate.Y}");
        }
        else
        {
            Console.WriteLine("Coordinate: None");
        }
    }
}


[StructLayout(LayoutKind.Sequential)]
public unsafe struct TeamSnapshot
{
    private int Id;
    private int Score;

    private fixed byte Name[64];

    private PlayerSnapshot Player0;
    private PlayerSnapshot Player1;
    private PlayerSnapshot Player2;
    private PlayerSnapshot Player3;
    private PlayerSnapshot Player4;

    public int GetId()
    {
        return Id;
    }
    public int GetScore()
    {
        return Score;
    }
    public string GetName()
    {
        fixed (byte* ptr = Name)
        {
            return Marshal.PtrToStringAnsi((IntPtr) ptr) ?? "";
        }
    }
    public PlayerSnapshot[] GetPlayers()
    {
        return [Player0, Player1, Player2, Player3, Player4];
    }
    public void Print()
    {
        Console.WriteLine("===== TEAM SNAPSHOT =====");
        Console.WriteLine($"Team ID: {GetId()}");
        Console.WriteLine($"Score: {GetScore()}");
        Console.WriteLine($"Name: {GetName()}");
        Console.WriteLine($"Player Count: {GetPlayers().Length}");

        int index = 0;

        foreach (PlayerSnapshot player in GetPlayers())
        {
            Console.WriteLine($"===== PLAYER {index + 1} =====");
            player.Print();
            index++;
        }
    }
}

[StructLayout(LayoutKind.Sequential, CharSet = CharSet.Ansi)]
public unsafe struct GameSnapshot {
    public int GameId;

    public fixed byte GameClock[16];
    public fixed byte ShotClock[16];
    public fixed byte Period[16];

    public byte ClockActive;

    public TeamSnapshot Home;
    public TeamSnapshot Away;

    public string GetGameClockText()
    {
        fixed (byte* ptr = GameClock)
        {
            return Marshal.PtrToStringAnsi((IntPtr) ptr) ?? "";
        }
    }
    public string GetShotClockText()
    {
        fixed (byte* ptr = ShotClock)
        {
            return Marshal.PtrToStringAnsi((IntPtr) ptr) ?? "";
        }
    } 
    public string GetPeriodText()
    {
        fixed (byte* ptr = Period)
        {
            return Marshal.PtrToStringAnsi((IntPtr) ptr) ?? "";
        }
    }
    public bool GetClockActive()
    {
        return ClockActive != 0;
    }
    public void Print()
    {
        Console.WriteLine("===== GAME SNAPSHOT =====");
        Console.WriteLine($"Game ID: {GameId}");
        Console.WriteLine($"Game Clock: {GetGameClockText()}");
        Console.WriteLine($"Shot Clock: {GetShotClockText()}");
        Console.WriteLine($"Period: {GetPeriodText()}");
        Console.WriteLine($"Clock Active: {GetClockActive()}");

        Home.Print();
        Away.Print();
    }
}