using System;
using Avalonia.Controls;
using Avalonia.Interactivity;
using Avalonia.Threading;
using Basketball.Services;

namespace BasketballEngine.Desktop.Views.Game;

public partial class GameView : UserControl
{
    private readonly DispatcherTimer _uiTimer;
    private bool _isUpdating;
    public GameView()
    {
        InitializeComponent();
        _uiTimer = new DispatcherTimer
        {
            Interval = TimeSpan.FromMilliseconds(100)
        };
        _uiTimer.Tick += OnTimerTick;
        _uiTimer.Start();
        var started = EngineBridge.StartGame(0);
        Console.WriteLine($"Started: {started}");
        
    }

    private static void OnTimerTick(object? sender, EventArgs e)
    {
        Console.WriteLine("Before snapshot");

        var success = EngineBridge.GetGameSnapshot(0, out var snapshot);
        snapshot.Print();
        /*
        try
        {
            if (!EngineBridge.GetGameSnapshot(0, out var game))
            {
                return;
            }

            Console.WriteLine("Snapshot retrieved successfully");

            Console.WriteLine($"Game ID: {game.GameId}");
            Console.WriteLine($"Home ID: {game.Home.GetId()}");
            Console.WriteLine($"Away ID: {game.Away.GetId()}");
            Console.WriteLine("Bananas Dude!");

            Console.WriteLine("Clock: " + game.GetGameClockText());

            Console.WriteLine("Home score: " + game.Home.GetScore());

            Console.WriteLine("Away score: " + game.Away.GetScore());

            Console.WriteLine("Shot clock: " + game.GetShotClockText());

            Console.WriteLine("Period: " + game.GetPeriodText());

            Console.WriteLine("Updating UI...");
            /*
            GameTime.Text = game.GetGameClockText();
            HomeScore.Text = game.Home.GetScore().ToString();
            AwayScore.Text = game.Away.GetScore().ToString();
            ShotClock.Text = ":" + game.GetShotClockText();
            Period.Text = game.GetPeriodText();
            CourtGrid.UpdatePlayers(game.Home, game.Away);
            
        }
        catch (Exception ex) {
            Console.WriteLine($"Exception: {ex}");
        }
    */
    }
    
    private void OnUnloaded(object? sender, RoutedEventArgs e)
    {
        Console.WriteLine("Unloaded");
        _uiTimer.Stop();
    }
}