// Feral Faith | Niklas Mosbach | FF_RespawnUI.h
// Project revision f3cc75a | Source/AwesomeProject/Private/RespawnUI/FF_RespawnUI.h
// Shared file. Other contributors in this revision: BigMoneyMichael.
// Changes by teammates are identified below by original line number.
// BigMoneyMichael | 9

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidgetBlueprint.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "FF_RespawnUI.generated.h"

UCLASS()
class UFF_RespawnUI : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	void StartSequence();

	void CancelRespawn();

protected:

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* RespawnTimerText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RespawnTime = 15;

private:

	FTimerHandle RespawnTimerHandle;

	void UpdateTimer();
};
