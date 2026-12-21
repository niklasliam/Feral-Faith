// Feral Faith | Niklas Mosbach | FF_PauseMenu.h
// Project revision f3cc75a | Source/AwesomeProject/Private/FF_PauseMenu.h
// Additional contributors in the file history: AesirSkadi.
// Shared file. Other contributors in this revision: MichaelB-afk.
// Changes by teammates are identified below by original line number.
// MichaelB-afk | 10, 108

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "GameFramework/GameUserSettings.h"
#include "Components/WidgetSwitcher.h"
#include "FF_PlayerCharacter.h"
#include "FF_PauseMenu.generated.h"

class UButton;

UCLASS()
class UFF_PauseMenu : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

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
	UButton* ResumeButton = nullptr;

	/// <summary>
	/// The button for opening the options menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* OptionsButton = nullptr;

	UPROPERTY(meta = (BindWidget))
	UButton* AudioButton1 = nullptr;

	UPROPERTY(meta = (BindWidget))
	UButton* GraphicsButton2 = nullptr;

	UPROPERTY(meta = (BindWidget))
	UButton* AudioBackButton = nullptr;

	/// <summary>
	/// The button for returning to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* MainMenuButton = nullptr;

	/// <summary>
	/// The button for returning to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* BackButton = nullptr;

	/// <summary>
	/// The button for confirming to return to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* ConfirmMainMenuButton = nullptr;

	/// <summary>
	/// The button for denying to return to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* DenyMainMenuButton = nullptr;

	/// <summary>
	/// The button for confirming to return to the quit.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* ConfirmQuitButton = nullptr;

	/// <summary>
	/// The button for denying to return to the quit.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* DenyQuitButton = nullptr;

	/// <summary>
	/// The main switcher of the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* MainSwitcher = nullptr;

	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* OptionsSwitcher = nullptr;

	/// <summary>
/// The player character of the game.
/// </summary>
	UPROPERTY()
	AFF_PlayerCharacter* PlayerCharacter = nullptr;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TSoftObjectPtr<UWorld> MainMenu;


	UFUNCTION()
	void OnResumeClicked();

	UFUNCTION()
	void OnOptionsClicked();

	UFUNCTION()
	void OnAudioClicked();

	UFUNCTION()
	void OnGraphicsClicked();

	UFUNCTION()
	void OnMainMenuClicked();

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnConfirmMainMenuClicked();

	UFUNCTION()
	void OnDenyMainMenuClicked();

	UFUNCTION()
	void OnConfirmQuitClicked();

	UFUNCTION()
	void OnDenyQuitClicked();

	UFUNCTION()
	void OnBackClicked();
};
