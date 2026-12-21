// My menu navigation and confirmation logic. MichaelB-afk also edited the pause menu.
// Feral Faith | Niklas Mosbach | Unreal Engine 5.7
// Selected methods from FF_PauseMenu.cpp at f3cc75a. Requires the team project.

void UFF_PauseMenu::OnQuitClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//Display the main menu confirmation panel
		MainSwitcher->SetActiveWidgetIndex(3);
	}
}

void UFF_PauseMenu::OnMainMenuClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//Display the main menu confirmation panel
		MainSwitcher->SetActiveWidgetIndex(2);
	}
}

/// <summary>
/// When clicking the options button, the options menu will be displayed.
/// </summary>
void UFF_PauseMenu::OnOptionsClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//Display the options panel
		MainSwitcher->SetActiveWidgetIndex(1);
	}
}

void UFF_PauseMenu::OnAudioClicked()
{
	if (OptionsSwitcher)
	{
		OptionsSwitcher->SetActiveWidgetIndex(1);
	}
}

void UFF_PauseMenu::OnGraphicsClicked()
{
	if (OptionsSwitcher)
	{
		OptionsSwitcher->SetActiveWidgetIndex(0);
	}
}

void UFF_PauseMenu::OnConfirmMainMenuClicked()
{
	//Set input mode to UI only and enable curser
	if (!PC)
	{
		return;
	}

	FInputModeUIOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	APlayerController* Player = UGameplayStatics::GetPlayerController(this, 1);

	if (Player)
	{
		UGameplayStatics::RemovePlayer(Player, true);
	}

	//Load the level
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, MainMenu);
}

/// <summary>
/// When clicking, the pause menu will be displayed again.
/// </summary>
void UFF_PauseMenu::OnDenyMainMenuClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//The default panel is the first one to be displayed
		MainSwitcher->SetActiveWidgetIndex(0);
	}
}

/// <summary>
///
/// </summary>
void UFF_PauseMenu::OnConfirmQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, true);
}

/// <summary>
/// When clicking, the pause menu will be displayed again.
/// </summary>
void UFF_PauseMenu::OnDenyQuitClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//The default panel is the first one to be displayed
		MainSwitcher->SetActiveWidgetIndex(0);
	}
}

void UFF_PauseMenu::OnBackClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//The default panel is the first one to be displayed
		MainSwitcher->SetActiveWidgetIndex(0);
	}
}
