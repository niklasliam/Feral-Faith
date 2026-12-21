// Feral Faith | Niklas Mosbach | FF_BearTrap.h
// Project revision f3cc75a | Source/AwesomeProject/Private/Traps/FF_BearTrap.h
// Shared file. Other contributors in this revision: MichaelB-afk.
// Changes by teammates are identified below by original line number.
// MichaelB-afk | 23

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "Player/FF_PlayerStats.h"
#include "Initializable.h"
#include "Private/FF_StatsComponent.h"
#include "FF_BearTrap.generated.h"


UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))

class AFF_BearTrap : public AActor, public IInitializable
{
	GENERATED_BODY()

public:

	AFF_BearTrap();

	bool Initialize(int32 InPlayerID, AFF_GameMode* InGameMode) override;
	void SetCollider(ECollisionChannel CollisionChannel, FName ProfileName) override;


protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage = 10;

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnTrapOverlap(UPrimitiveComponent* OverlappedComponent,AActor* OtherActor,UPrimitiveComponent* OtherComp,int32 OtherBodyIndex,bool bFromSweep,const FHitResult& SweepResult);

	void TriggerTrap(AActor* HitActor);

	UPROPERTY()
	TSet<AActor*> TriggeredPlayers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USphereComponent> SphereCollision;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* TrapMesh;

	UPROPERTY(EditAnywhere)
	UStaticMesh* OpenMesh;

	UPROPERTY(EditAnywhere)
	UStaticMesh* ClosedMesh;
};
