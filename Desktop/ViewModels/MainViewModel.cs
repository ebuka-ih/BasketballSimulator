using System;
using Avalonia.Controls;
using BasketballEngine.Desktop.Views;
using BasketballEngine.Desktop.Views.Game;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;

namespace BasketballEngine.Desktop.ViewModels;

public partial class MainViewModel : ObservableObject
{
    [ObservableProperty]
    private  UserControl _currentView = new HomeView();
    [RelayCommand]
    private void NavigatePanel()
    {
        CurrentView = new GamePanelView();
    }
    [RelayCommand]
    private void NavigateGame()
    {
        CurrentView = new GameView();
    }
    [RelayCommand]
    private void NavigateHome()
    {
        CurrentView = new HomeView();
    }
}