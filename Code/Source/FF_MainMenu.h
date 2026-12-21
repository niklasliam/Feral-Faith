// Feral Faith | Niklas Mosbach | FF_MainMenu.h
// Project revision f3cc75a | Source/AwesomeProject/Private/FF_MainMenu.h
// Shared file. Other contributors in this revision: MichaelB-afk.
// Changes by teammates are identified below by original line number.
// MichaelB-afk | 84-86

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/GameUserSettings.h"
#include "Components/WidgetSwitcher.h"
#include "FF_MainMenu.generated.h"

class UButton;

UCLASS()
class UFF_MainMenu : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeOnInitialized() override;

private:

	/// <summary>
	/// The player controller of the game.
	/// </summary>
	UPROPERTY()
	APlayerController* PC = nullptr;

	/// <summary>
	/// The button for quitting the game.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton = nullptr;

	/// <summary>
	/// The button for starting the game.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* StartButton = nullptr;

	/// <summary>
	/// The button for opening the options menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* OptionsButton = nullptr;

	UPROPERTY(meta = (BindWidget))
	UButton* AudioButton1 = nullptr;

	UPROPERTY(meta = (BindWidget))
	UButton* GraphicsButton2 = nullptr;

	/// <summary>
	/// The button for opening the credits menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* CreditsButton = nullptr;

	/// <summary>
	/// The button for returning to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* BackButton = nullptr;

	/// <summary>
	/// The button for returning to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* SecondBackButton = nullptr;

	UPROPERTY(meta = (BindWidget))
	UButton* AudioBackButton = nullptr;

	/// <summary>
	/// The main switcher of the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* MainSwitcher = nullptr;

	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* OptionsSwitcher = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(AllowPrivateAccess = "true"))
	TSoftObjectPtr<UWorld> Stage;

	UFUNCTION()
	void OnStartClicked();

	UFUNCTION()
	void OnOptionsClicked();

	UFUNCTION()
	void OnAudioClicked();

	UFUNCTION()
	void OnGraphicsClicked();

	UFUNCTION()
	void OnCreditsClicked();

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnBackClicked();
};
