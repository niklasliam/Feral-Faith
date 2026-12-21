// Feral Faith | Niklas Mosbach | FF_ArenaTransition.h
// Project revision f3cc75a | Source/AwesomeProject/Private/Arena/FF_ArenaTransition.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "GameFramework/HUD.h"
#include "Kismet/GameplayStatics.h"
#include "FF_ArenaTransition.generated.h"

class AFF_PlayerCharacter;

UCLASS()
class UFF_ArenaTransition : public UUserWidget
{
	GENERATED_BODY()

public:

	void InitiateSequence();
	void SetBothBossBeat();
	void StopAllTimers();

protected:

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TimerText;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* SecondTimerText;

	bool bBothBossBeat = false;

private:

	void UpdateTimer();

	void UpdateSecondSequenceTimer();

	void BothBossBeatSequence();

	FTimerHandle TimerHandle;

	FTimerHandle SecondSequenceTimerHandle;

	int32 Time = 30;

	int32 SecondSequenceTime = 15;

	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* WidgetSwitcher = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> ArenaEntranceWidgetClass;

	UPROPERTY()
	AFF_PlayerCharacter* OwnerPlayer;
};
