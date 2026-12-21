// Feral Faith | Niklas Mosbach | FF_StatUI.h
// Earlier version cd37f68 | Source/AwesomeProject/Private/StatUI/FF_StatUI.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Player/FF_PlayerStats.h"
#include "FF_StatUI.generated.h"


UCLASS()
class UFF_StatUI : public UUserWidget
{
	GENERATED_BODY()

protected:

	virtual void NativeConstruct() override;

	UFUNCTION()
	void UpdateStats(const FF_PlayerStats& UpdatedStats);

private:

	UPROPERTY(meta = (BindWidget))
	UProgressBar* PlayerOneHealthBar;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DamageText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* FireRateText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* SpeedText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* RangeText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ProjectileSpeedText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ProjectileSizeText;
};
