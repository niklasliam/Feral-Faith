// Feral Faith | Niklas Mosbach | FF_PauseMenu.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/FF_PauseMenu.cpp
// Shared file. Other contributors in this revision: MichaelB-afk.
// Changes by teammates are identified below by original line number.
// MichaelB-afk | 4, 119


#include "FF_PauseMenu.h"
#include "Components/Button.h"
#include "FF_PlayerCharacter.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

void UFF_PauseMenu::NativeConstruct()
{
	Super::NativeConstruct();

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

	//Bind the resume button to the fitting action
	if (ResumeButton)
	{
		ResumeButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnResumeClicked);
	}

	//Bind the options button to the fitting action
	if (OptionsButton)
	{
		OptionsButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnOptionsClicked);
	}

	if (AudioButton1)
	{
		AudioButton1->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnAudioClicked);
	}

	if (GraphicsButton2)
	{
		GraphicsButton2->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnGraphicsClicked);
	}

	//Bind the main menu button to the fitting action
	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnMainMenuClicked);
	}

	//Bind the quit button to the fitting action
	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnQuitClicked);
	}

	if (ConfirmMainMenuButton)
	{
		ConfirmMainMenuButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnConfirmMainMenuClicked);
	}

	if (DenyMainMenuButton)
	{
		DenyMainMenuButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnDenyMainMenuClicked);
	}

	if (ConfirmQuitButton)
	{
		ConfirmQuitButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnConfirmQuitClicked);
	}

	if (DenyQuitButton)
	{
		DenyQuitButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnDenyQuitClicked);
	}

	//Bind the back button to the fitting action
	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnBackClicked);
	}

	//Bind the second back button to the fitting action
	if (AudioBackButton)
	{
		AudioBackButton->OnClicked.AddDynamic(this, &UFF_PauseMenu::OnBackClicked);
	}
}

/// <summary>
/// The game will end after the quit button was clicked.
/// </summary>
void UFF_PauseMenu::OnQuitClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//Display the main menu confirmation panel
		MainSwitcher->SetActiveWidgetIndex(3);
	}
}

/// <summary>
/// The game will load the first level when the start button was clicked.
/// </summary>
void UFF_PauseMenu::OnResumeClicked()
{
	//Get the player character
	PlayerCharacter = Cast<AFF_PlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));

	//If possible unpause game
	if (PlayerCharacter)
	{
		PlayerCharacter->TogglePause();
	}
}

/// <summary>
/// The game will load the main menu level when the main menu button was clicked.
/// </summary>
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

/// <summary>
///
/// </summary>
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


/// <summary>
/// When clicking the back button, the main menu will be displayed again.
/// </summary>
void UFF_PauseMenu::OnBackClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//The default panel is the first one to be displayed
		MainSwitcher->SetActiveWidgetIndex(0);
	}
}
