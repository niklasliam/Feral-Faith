// Feral Faith | Niklas Mosbach | FF_PlayerStats.h
// Project revision f3cc75a | Source/AwesomeProject/Private/Player/FF_PlayerStats.h
// Shared file. Other contributors in this revision: BigMoneyMichael.
// Changes by teammates are identified below by original line number.
// BigMoneyMichael | 1-10, 12, 19, 28, 31, 34, 37, 40, 43, 49, 52-53

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FF_PlayerStats.generated.h"

USTRUCT(BlueprintType)
struct FF_PlayerStats
{
	GENERATED_BODY()

	FF_PlayerStats()
		: MaxHealth(100.f)
		, CurrentHealth(80.f)
		, Damage(10.f)
		, Range(1.f)
		, Speed(500.f)
		//Unnötig? Gaming
		, AttackSpeed(1.f)
		, FireRate(0.2f)
		, ProjectileSpeed(1200.f)
		, ProjectileSize(1.f)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Range;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FireRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ProjectileSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ProjectileSize;
};
