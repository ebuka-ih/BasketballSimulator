using System;
using Avalonia.Controls;
using Basketball.Services;
using BasketballEngine.Desktop.Views;
using BasketballEngine.Desktop.Views.Game;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;

namespace BasketballEngine.Desktop.ViewModels;

public partial class MainViewModel : ObservableObject
{
    private readonly BasketballEngineService engineService; 
    public MainViewModel(BasketballEngineService engineService) {
        this.engineService = engineService;
        CurrentView = new HomeView{DataContext = this};
    }
    [ObservableProperty]
    private UserControl _currentView;
    
    [RelayCommand]
    private void NavigatePanel()
    {
        CurrentView = new GamePanelView{DataContext = this};
    }
    [RelayCommand]
    private void NavigateGame()
    {
        CurrentView = new GameView{DataContext = this};
    }
    [RelayCommand]
    private void NavigateHome()
    {
        CurrentView = new HomeView{DataContext = this};
    }
    [RelayCommand]
    private void NavigateLeagueCreator()
    {
        CurrentView = new LeagueCreatorView{DataContext = this};
    }
    
    [ObservableProperty]
    [NotifyCanExecuteChangedFor(nameof(CreateLeagueCommand))]
    private string leagueName = string.Empty;
    [ObservableProperty]
    [NotifyCanExecuteChangedFor(nameof(CreateLeagueCommand))]
    private int teamCount;
    
    [RelayCommand(CanExecute = nameof(CanCreateLeague))]
    private void CreateLeague()
    {
        engineService.CreateLeague(LeagueName, TeamCount);
    }
    private bool CanCreateLeague()
    {
        return !string.IsNullOrWhiteSpace(LeagueName) && TeamCount is >= 4 and <= 64;
    }
}