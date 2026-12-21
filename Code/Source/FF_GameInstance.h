// Feral Faith | Niklas Mosbach | FF_GameInstance.h
// Project revision f3cc75a | Source/AwesomeProject/Private/Game/FF_GameInstance.h
// Shared file. Other contributors in this revision: MichaelB-afk.
// Changes by teammates are identified below by original line number.
// MichaelB-afk | 1-16, 42

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "FF_GameInstance.generated.h"

/**
 *
 */
UCLASS()
class UFF_GameInstance : public UGameInstance
{
	GENERATED_BODY()

public:

	/// <summary>
	/// The value for the music of the game.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite,config, Category = "Audio")
	float MusicVolume = 1.0f;

	/// <summary>
	/// The value for the speech of the game.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, config, Category = "Audio")
	float MasterVolume = 1.0f;

	/// <summary>
	/// The value for the SFX of the game.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, config, Category = "Audio")
	float SFXVolume = 1.0f;

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void SaveAudioSettings()
	{
		SaveConfig();
	}
};
