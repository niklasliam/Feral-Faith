// Feral Faith | Niklas Mosbach | FF_RespawnUI.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/RespawnUI/FF_RespawnUI.cpp
// Shared file. Other contributors in this revision: BigMoneyMichael.
// Changes by teammates are identified below by original line number.
// BigMoneyMichael | 5

// Fill out your copyright notice in the Description page of Project Settings.


#include "RespawnUI/FF_RespawnUI.h"
#include "FF_PlayerCharacter.h"

void UFF_RespawnUI::NativeConstruct()
{
	Super::NativeConstruct();
}

void UFF_RespawnUI::StartSequence()
{
	if (RespawnTimerText)
	{
		RespawnTimerText->SetText(FText::AsNumber(RespawnTime));
	}

	GetWorld()->GetTimerManager().SetTimer(RespawnTimerHandle, this, &UFF_RespawnUI::UpdateTimer, 1.0f, true);

	UpdateTimer();
}

void UFF_RespawnUI::UpdateTimer()
{
	RespawnTime--;

	if (RespawnTimerText)
	{
		RespawnTimerText->SetText(FText::AsNumber(RespawnTime));
	}

	if (RespawnTime <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(RespawnTimerHandle);

		if (APlayerController* PC = GetOwningPlayer())
		{
			if (AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(PC->GetPawn()))
			{
				Player->InitiateRespwan();
			}
		}
	}
}

void UFF_RespawnUI::CancelRespawn()
{
	GetWorld()->GetTimerManager().ClearTimer(RespawnTimerHandle);

	RemoveFromParent();

	UE_LOG(LogTemp, Warning, TEXT("Respawn cancelled"));
}
