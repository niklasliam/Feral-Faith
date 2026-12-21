// Feral Faith | Niklas Mosbach | FF_ArenaTransition.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/Arena/FF_ArenaTransition.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.


#include "Arena/FF_ArenaTransition.h"
#include "FF_PlayerCharacter.h"
#include "Game/FF_Gamemode.h"



void UFF_ArenaTransition::InitiateSequence()
{

	if (WidgetSwitcher)
	{
		//The default panel is the first one to be displayed
		WidgetSwitcher->SetActiveWidgetIndex(0);
	}

	Time = 30;

	if (TimerText)
	{
		TimerText->SetText(FText::AsNumber(Time));
	}

	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UFF_ArenaTransition::UpdateTimer, 1.0f, true);

	if (AFF_GameMode* GameMode = GetWorld()->GetAuthGameMode<AFF_GameMode>())
	{
		GameMode->CancelAllRespawns();
	}
}

void UFF_ArenaTransition::SetBothBossBeat()
{
	bBothBossBeat = true;

	auto world = GetWorld();

	if (world)
	{
		world->GetTimerManager().ClearTimer(TimerHandle);
	}

	BothBossBeatSequence();
}

void UFF_ArenaTransition::UpdateTimer()
{
	if (!bBothBossBeat)
	{
		Time--;

		if (TimerText)
		{
			TimerText->SetText(FText::AsNumber(Time));
		}

		if (Time <= 0 && !bBothBossBeat)
		{
			GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
			//Load Arena
			UE_LOG(LogTemp, Warning, TEXT("Sequence 1!"));

			if (AFF_GameMode* GameMode = GetWorld()->GetAuthGameMode<AFF_GameMode>())
			{
				if (AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(GetOwningPlayerPawn()))
				{
					GameMode->SetGameState(EFF_GameState::GS_Fight);

					if (ArenaEntranceWidgetClass)
					{
						if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
						{
							CreateWidget<UUserWidget>(PC, ArenaEntranceWidgetClass)->AddToViewport();
							Player->ArenaFight();
							if (this)
							{
								RemoveFromParent();
							}
						}
					}
				}

			}
		}

	}
}

void UFF_ArenaTransition::BothBossBeatSequence()
{
	if (WidgetSwitcher)
	{
		WidgetSwitcher->SetActiveWidgetIndex(1);
	}

	SecondSequenceTime = 15;

	if (SecondTimerText)
	{
		SecondTimerText->SetText(FText::AsNumber(SecondSequenceTime));
	}

	GetWorld()->GetTimerManager().SetTimer(SecondSequenceTimerHandle, this, &UFF_ArenaTransition::UpdateSecondSequenceTimer, 1.0f, true);
}

void UFF_ArenaTransition::UpdateSecondSequenceTimer()
{
	SecondSequenceTime--;

	if (SecondTimerText)
	{
		SecondTimerText->SetText(FText::AsNumber(SecondSequenceTime));
	}

	if (SecondSequenceTime <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(SecondSequenceTimerHandle);
		//Load Arena
		UE_LOG(LogTemp, Warning, TEXT("Sequence 2!"));

		if (AFF_GameMode* GameMode = GetWorld()->GetAuthGameMode<AFF_GameMode>())
		{

			if (AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(GetOwningPlayerPawn()))
			{
				GameMode->SetGameState(EFF_GameState::GS_Fight);

				if (ArenaEntranceWidgetClass)
				{
					if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
					{
						CreateWidget<UUserWidget>(PC, ArenaEntranceWidgetClass)->AddToViewport();
						Player->ArenaFight();
						if (this)
						{
							RemoveFromParent();
						}
					}
				}
			}
		}
	}
}

void UFF_ArenaTransition::StopAllTimers()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
		GetWorld()->GetTimerManager().ClearTimer(SecondSequenceTimerHandle);
	}
}
