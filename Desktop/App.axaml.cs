using System;
using Avalonia;
using Avalonia.Controls.ApplicationLifetimes;
using Avalonia.Markup.Xaml;
using Basketball.Services;
using BasketballEngine.Desktop.ViewModels;
using BasketballEngine.Desktop.Views;
using Microsoft.Extensions.DependencyInjection;

namespace BasketballEngine.Desktop;

public partial class App : Application
{
    public static IServiceProvider Services { get; private set; } = null;
    public override void Initialize()
    {
        AvaloniaXamlLoader.Load(this);
    }

    public override void OnFrameworkInitializationCompleted()
    {
        var collection = new ServiceCollection();
        collection.AddSingleton<BasketballEngineService>();
        Services = collection.BuildServiceProvider();
        var engineService = Services.GetRequiredService<BasketballEngineService>();
        engineService.Initialize();
        
        if (ApplicationLifetime is IClassicDesktopStyleApplicationLifetime desktop)
        {
            desktop.MainWindow = new MainWindow
            {
                DataContext = new MainViewModel(engineService)
            };
            // desktop.Exit += (_, _) => engineService.Shutdown();
        }
        base.OnFrameworkInitializationCompleted();
    }
}