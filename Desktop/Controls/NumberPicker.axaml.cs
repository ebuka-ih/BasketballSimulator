using System;
using Avalonia;
using Avalonia.Controls;
using Avalonia.Data;
using Avalonia.Markup.Xaml;
using CommunityToolkit.Mvvm.Input;

namespace BasketballEngine.Desktop.Controls;

public partial class NumberPicker : UserControl
{
    public static readonly StyledProperty<string> TextProperty =
        AvaloniaProperty.Register<NumberPicker, string>(
            nameof(Text), "");
    public static readonly StyledProperty<int> ValueProperty =
        AvaloniaProperty.Register<NumberPicker, int>(
            nameof(Value), defaultBindingMode: BindingMode.TwoWay);

    public static readonly StyledProperty<int> MinimumProperty =
        AvaloniaProperty.Register<NumberPicker, int>(
            nameof(Minimum));

    public static readonly StyledProperty<int> MaximumProperty =
        AvaloniaProperty.Register<NumberPicker, int>(
            nameof(Maximum), 32);

    public static readonly StyledProperty<int> IncrementProperty =
        AvaloniaProperty.Register<NumberPicker, int>(
            nameof(Increment), 1);

    public string Text
    {
        get => GetValue(TextProperty); 
        set => SetValue(TextProperty, value);
    }
    public int Value
    {
        get => GetValue(ValueProperty); 
        set => SetValue(ValueProperty, value);
    }
    public int Minimum { 
        get => GetValue(MinimumProperty); 
        set => SetValue(MinimumProperty, value); 
    }

    public int Maximum
    {
        get => GetValue(MaximumProperty); 
        set => SetValue(MaximumProperty, value);
    }

    public int Increment
    {
        get => GetValue(IncrementProperty); 
        set => SetValue(IncrementProperty, value);
    }
    public NumberPicker()
    {
        InitializeComponent();
    }
    [RelayCommand]
    private void Increase()
    {
        Value = (int) Math.Min((long)Value + Increment, Maximum);
    }
    [RelayCommand]
    private void Decrease()
    {
        Value = (int) Math.Max((long)Value - Increment, Minimum);
    }
    protected override void OnPropertyChanged(
        AvaloniaPropertyChangedEventArgs change)
    {
        base.OnPropertyChanged(change);

        if (change.Property == MinimumProperty ||
            change.Property == MaximumProperty ||
            change.Property == ValueProperty)
        {
            var correctedValue = Math.Clamp(Value, Minimum, Maximum);

            if (Value != correctedValue)
                Value = correctedValue;
        }
    }
}