// Feral Faith | Niklas Mosbach | FF_BearTrap.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/Traps/FF_BearTrap.cpp
// Shared file. Other contributors in this revision: MichaelB-afk.
// Changes by teammates are identified below by original line number.
// MichaelB-afk | 4, 22, 70-71, 78

// Fill out your copyright notice in the Description page of Project Settings.
#include "Traps/FF_BearTrap.h"
#include "StatUI/FF_StatUI.h"
#include "FF_PlayerCharacter.h"

AFF_BearTrap::AFF_BearTrap()
{
	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	RootComponent = SphereCollision;

	SphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndProbe);
	SphereCollision->SetCollisionObjectType(ECC_WorldDynamic);


	SphereCollision->SetGenerateOverlapEvents(true);

	TrapMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrapMesh"));
	TrapMesh->SetupAttachment(RootComponent);
	TrapMesh->SetStaticMesh(ClosedMesh);
}

bool AFF_BearTrap::Initialize(int32 InPlayerID, AFF_GameMode* InGameMode)
{
	SetChannel(InPlayerID);
	SetGameMode(InGameMode);

	return true;
}

void AFF_BearTrap::SetCollider(ECollisionChannel CollisionChannel, FName ProfileName)
{

}

void AFF_BearTrap::BeginPlay()
{
	Super::BeginPlay();

	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &AFF_BearTrap::OnTrapOverlap);

	UE_LOG(LogTemp, Warning, TEXT("STEFAN"));
}

void AFF_BearTrap::OnTrapOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("BONGO"));

	AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(OtherActor);

	if (!Player)
	{
		return;
	}

	if (Player->GetChannel() != GetChannel())
	{
		return;
	}

	TriggerTrap(Player);
}

void AFF_BearTrap::TriggerTrap(AActor* HitActor)
{
	if (TriggeredPlayers.Contains(HitActor))
	{
		return;
	}

	GetGameMode()->PlaySFX(FF_AudioTags::Enemy::TrapSnap());

	TriggeredPlayers.Add(HitActor);

	UFF_StatsComponent* PlayerStats = HitActor->GetComponentByClass<UFF_StatsComponent>();

	if (PlayerStats)
	{
		GetGameMode()->PlaySFX(FF_AudioTags::Player::Shot::Fired());

		PlayerStats->ApplyDamage(Damage);

		if (ClosedMesh)
		{
			TrapMesh->SetStaticMesh(ClosedMesh);
		}
	}
}
