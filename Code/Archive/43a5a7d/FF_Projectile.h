// Feral Faith | Niklas Mosbach | FF_Projectile.h
// Earlier version 43a5a7d | Source/AwesomeProject/Private/FF_Projectile.h
// Shared file. Other contributors in this revision: AesirSkadi.
// Changes by teammates are identified below by original line number.
// AesirSkadi | 8, 10, 44-57

// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Player/FF_PlayerStats.h"
#include "FF_StatsComponent.h"
#include "FF_Projectile.generated.h"

UCLASS()
class AFF_Projectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AFF_Projectile();

	UPROPERTY(VisibleAnywhere)
	UProjectileMovementComponent* Movement;

	//Defines who long each projectile "lives"
	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	float LifeTime = 1.0f;

	UPROPERTY()
	float ImpactStrength = 8000.0f;

	void FireInDirection(const FVector& Direction);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats") FF_PlayerStats Stats;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* Mesh;

	void SetProjectileOwner(AActor* ProjectileOwner);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnSphereOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	ACharacter* PlayerCharacter;
	UPROPERTY(VisibleAnywhere)
	USphereComponent* Hitbox;
	UPROPERTY(VisibleAnywhere)
	UFF_StatsComponent* StatsComponent;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void SetStats(UFF_StatsComponent* inStatsComponent);

};
