// My widget bindings and navigation. MichaelB-afk also worked on this menu.
// Feral Faith | Niklas Mosbach | Unreal Engine 5.7
// Selected methods from FF_MainMenu.cpp at f3cc75a. Requires the team project.

void UFF_MainMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	//Safety check
	if (MainSwitcher)
	{
		//The default panel is the first one to be displayed
		MainSwitcher->SetActiveWidgetIndex(0);
	}

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC)
	{
		return;
	}

	//Set the input mode
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	//Bind the start button to the fitting action
	if (StartButton)
	{
		StartButton->OnClicked.AddDynamic(this, &UFF_MainMenu::OnStartClicked);
	}

	//Bind the options button to the fitting action
	if (OptionsButton)
	{
		OptionsButton->OnClicked.AddDynamic(this, &UFF_MainMenu::OnOptionsClicked);
	}

	if (AudioButton1)
	{
		AudioButton1->OnClicked.AddDynamic(this, &UFF_MainMenu::OnAudioClicked);
	}

	if (GraphicsButton2)
	{
		GraphicsButton2->OnClicked.AddDynamic(this, &UFF_MainMenu::OnGraphicsClicked);
	}

	//Bind the credits button to the fitting action
	if (CreditsButton)
	{
		CreditsButton->OnClicked.AddDynamic(this, &UFF_MainMenu::OnCreditsClicked);
	}

	//Bind the quit button to the fitting action
	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UFF_MainMenu::OnQuitClicked);
	}

	//Bind the back button to the fitting action
	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &UFF_MainMenu::OnBackClicked);
	}

	//Bind the second back button to the fitting action
	if (SecondBackButton)
	{
		SecondBackButton->OnClicked.AddDynamic(this, &UFF_MainMenu::OnBackClicked);
	}

	//Bind the second back button to the fitting action
	if (AudioBackButton)
	{
		AudioBackButton->OnClicked.AddDynamic(this, &UFF_MainMenu::OnBackClicked);
	}
}

void UFF_MainMenu::OnOptionsClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//Display the options panel
		MainSwitcher->SetActiveWidgetIndex(1);
	}
}

void UFF_MainMenu::OnAudioClicked()
{
	if (OptionsSwitcher)
	{
		OptionsSwitcher->SetActiveWidgetIndex(1);
	}
}

void UFF_MainMenu::OnGraphicsClicked()
{
	if (OptionsSwitcher)
	{
		OptionsSwitcher->SetActiveWidgetIndex(0);
	}
}
