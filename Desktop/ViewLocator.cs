using System;
using System.Diagnostics.CodeAnalysis;
using Avalonia.Controls;
using Avalonia.Controls.Templates;
using BasketballEngine.Desktop.ViewModels;

namespace BasketballEngine.Desktop;

/// <summary>
/// Given a view model, returns the corresponding view if possible.
/// </summary>
[RequiresUnreferencedCode(
    "Default implementation of ViewLocator involves reflection which may be trimmed away.",
    Url = "https://docs.avaloniaui.net/docs/concepts/view-locator")]
public class ViewLocator : IDataTemplate
{
    public Control? Build(object? param)
    {
        if (param is null)
            return null;

        var name = param.GetType().FullName!.Replace("ViewModel", "View", StringComparison.Ordinal);
        
        if (param.GetType().Name == "GamePanelViewModel")
        {
            name = "BasketballEngine.Desktop.Views.Game.GamePanelView";
        }
        if (param.GetType().Name == "GameViewModel")
        {
            Console.WriteLine("YES IT WAS FOUND");
            name = "BasketballEngine.Desktop.Views.Game.GameView";
        }
        var type = typeof(ViewLocator).Assembly.GetType(name);
        
        if (type != null)
        {
            return (Control)Activator.CreateInstance(type)!;
        }
        return new TextBlock { Text = "Not Found: " + name };
    }

    public bool Match(object? data)
    {
        return data is ViewModelBase;
    }
}