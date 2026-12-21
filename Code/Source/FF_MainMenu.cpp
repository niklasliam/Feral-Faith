// Feral Faith | Niklas Mosbach | FF_MainMenu.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/FF_MainMenu.cpp
// Shared file. Other contributors in this revision: MichaelB-afk.
// Changes by teammates are identified below by original line number.
// MichaelB-afk | 6, 110, 153-154, 168-169


#include "FF_MainMenu.h"
#include "Components/Button.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Audio/FF_AudioSubsystem.h"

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

/// <summary>
/// The game will end after the quit button was clicked.
/// </summary>
void UFF_MainMenu::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, true);
}

/// <summary>
/// The game will load the first level when the start button was clicked.
/// </summary>
void UFF_MainMenu::OnStartClicked()
{
	//Set input mode to game only and disable curser
	if (!PC)
	{
		return;
	}

	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = false;

	//Load the level
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, Stage);
}

/// <summary>
/// When clicking the options button, the options menu will be displayed.
/// </summary>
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

/// <summary>
/// When clicking the creditss button, the credits menu will be displayed.
/// </summary>
void UFF_MainMenu::OnCreditsClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//Display the options panel
		MainSwitcher->SetActiveWidgetIndex(2);
	}
	auto Audio = GetWorld()->GetSubsystem <UFF_AudioSubsystem>();
	Audio->SwitchMusicTo(FF_AudioTags::Music::Credits(), 3, 3);
}

/// <summary>
/// When clicking the back button, the main menu will be displayed again.
/// </summary>
void UFF_MainMenu::OnBackClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		//The default panel is the first one to be displayed
		MainSwitcher->SetActiveWidgetIndex(0);
	}
	auto Audio = GetWorld()->GetSubsystem <UFF_AudioSubsystem>();
	Audio->SwitchMusicTo(FF_AudioTags::Music::MainMenu(), 3, 3);
}
