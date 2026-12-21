// Feral Faith | Niklas Mosbach | FF_StatUI.cpp
// Earlier version cd37f68 | Source/AwesomeProject/Private/StatUI/FF_StatUI.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.


#include "StatUI/FF_StatUI.h"
#include "AwesomeProject/AwesomeProjectCharacter.h"
#include "Kismet/GameplayStatics.h"

void UFF_StatUI::NativeConstruct()
{
    UE_LOG(LogTemp, Warning, TEXT("NativeConstruct called"));

    Super::NativeConstruct();

    AAwesomeProjectCharacter* Player = Cast<AAwesomeProjectCharacter>(
        UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)
    );

    if (Player)
    {
        // Widget abonniert den Kanal
        Player->OnStatsChanged.AddDynamic(this, &UFF_StatUI::UpdateStats);

        // Einmal sofort die aktuellen Werte anzeigen
        UpdateStats(Player->Stats);
    }
}

void UFF_StatUI::UpdateStats(const FF_PlayerStats& UpdatedStats)
{
    UE_LOG(LogTemp, Warning, TEXT("UpdateStats called"));

    if (PlayerOneHealthBar)
    {
    PlayerOneHealthBar->SetPercent(UpdatedStats.CurrentHealth / UpdatedStats.MaxHealth);
    }

    if (DamageText != nullptr)
    {
    DamageText->SetText(FText::FromString(
        FString::Printf(TEXT("DMG: %.2f"), UpdatedStats.Damage)));
    }

    if (FireRateText != nullptr)
    {
    FireRateText->SetText(FText::FromString(
        FString::Printf(TEXT("FRR: %.2f"), UpdatedStats.FireRate)));
    }

    if (SpeedText != nullptr)
    {
    SpeedText->SetText(FText::FromString(
        FString::Printf(TEXT("SPD: %.2f"), UpdatedStats.Speed)));
    }

    if (RangeText != nullptr)
    {
        RangeText->SetText(FText::FromString(
            FString::Printf(TEXT("RNG: %.2f"), UpdatedStats.Range)));
    }

    if (ProjectileSpeedText != nullptr)
    {
        ProjectileSpeedText->SetText(FText::FromString(
            FString::Printf(TEXT("PSP: %.2f"), UpdatedStats.ProjectileSpeed)));
    }

    if (ProjectileSizeText != nullptr)
    {
        ProjectileSizeText->SetText(FText::FromString(
            FString::Printf(TEXT("PSZ: %.2f"), UpdatedStats.ProjectileSize)));
    }
}
