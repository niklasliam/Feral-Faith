// Feral Faith | Niklas Mosbach | FF_Projectile.cpp
// Earlier version 43a5a7d | Source/AwesomeProject/Private/FF_Projectile.cpp
// Shared file. Other contributors in this revision: AesirSkadi, MichaelB-afk.
// Changes by teammates are identified below by original line number.
// AesirSkadi | 5-6, 9, 17, 30-37, 40-41, 61, 105, 107, 110-111, 136-137, 139, 141-142, 156
// MichaelB-afk | 7

// Fill out your copyright notice in the Description page of Project Settings.


#include "FF_Projectile.h"
#include "FF_StatsComponent.h"
#include "AI/FF_BaseEnemyAI.h"
#include "FF_PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "FF_DebugLog.h"
#include "GameFramework/ProjectileMovementComponent.h"

/// <summary>
/// Initialize the projectile with it's mesh, speed and rotation.
/// </summary>
AFF_Projectile::AFF_Projectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Create and assign mesh
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	//Create and configure the projectile movement
	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	Movement->InitialSpeed = 1200.0f;
	Movement->MaxSpeed = 1200.0f;
	Movement->bRotationFollowsVelocity = true;
	Movement->ProjectileGravityScale = 0.0f;

	if (Hitbox == nullptr)
	{
		Hitbox = CreateDefaultSubobject<USphereComponent>(TEXT("Hitbox"));
		Hitbox->SetupAttachment(RootComponent);
	}
	if (StatsComponent == nullptr)
	{
		/*StatsComponent = CreateDefaultSubobject<UFF_StatsComponent>(TEXT("Stats Projectile"));
		StatsComponent->ResetToDefault();*/
	}
	Hitbox->OnComponentBeginOverlap.AddDynamic(this, &AFF_Projectile::OnSphereOverlap);
}

/// <summary>
/// Launch the projectile in the according direction, by setting the velocity.
/// </summary>
/// <param name="Direction">The direction where the projectile should travel to</param>
void AFF_Projectile::FireInDirection(const FVector& Direction)
{
	if (StatsComponent)
	{
		Movement->MaxSpeed = StatsComponent->GetStatValue(EFF_Stats::ProjectileSpeed);
		SetLifeSpan(LifeTime = StatsComponent->GetStatValue(EFF_Stats::Range));
		Mesh->SetWorldScale3D(FVector(StatsComponent->GetStatValue(EFF_Stats::ProjectileSize)));
	}

	Movement->Velocity = Direction * Movement->InitialSpeed;
}

void AFF_Projectile::OnSphereOverlap(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,UPrimitiveComponent* OtherComp,int32 OtherBodyIndex,bool bFromSweep,const FHitResult& SweepResult)
{
	if (!StatsComponent) return;

	bool bCanPierce = StatsComponent->GetBoolStat(EFF_BoolStats::CanPierce);
	bool bCanRecoil = StatsComponent->GetBoolStat(EFF_BoolStats::CanRecoil);

	AActor* ProjectileOwner = GetOwner();

	if (ProjectileOwner == nullptr || OtherActor == ProjectileOwner)
	{
		UE_LOG(LogTemp, Warning, TEXT("Ignored owner collision"));
		return;
	}

	auto HittedActorStats = OtherActor->GetComponentByClass<UFF_StatsComponent>();

	bool bIsWorld = OtherActor->ActorHasTag(TEXT("Surroundings"));
	bool bIsPlayer = OtherActor->ActorHasTag(TEXT("Player"));

	if (HittedActorStats)
	{
		HittedActorStats->ApplyDamage(StatsComponent->GetStatValue(EFF_Stats::Damage));
	}

	if (HittedActorStats && bCanRecoil)
	{
		APawn* HitPawn = Cast<APawn>(OtherActor);

		if (HitPawn)
		{
			UCharacterMovementComponent* MoveComp =
				HitPawn->FindComponentByClass<UCharacterMovementComponent>();

			if (MoveComp)
			{
				FVector KnockDirection = (OtherActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();


				MoveComp->AddImpulse(KnockDirection * StatsComponent->GetStatValue(EFF_Stats::KnockImpact), true);
			}
		}
	}

	if (!bCanPierce)
	{
		if (bIsWorld || bIsPlayer || HittedActorStats)
		{
			Destroy();
			return;
		}
	}
	else
	{
		if (bIsWorld)
		{
			Destroy();
			return;
		}
	}
}

void AFF_Projectile::SetProjectileOwner(AActor* ProjectileOwner)
{
	//Set unreal owner
	Super::SetOwner(ProjectileOwner);

	if (Hitbox)
	{
		Hitbox->IgnoreActorWhenMoving(ProjectileOwner, true);
	}

	if (Mesh)
	{
		Mesh->IgnoreActorWhenMoving(ProjectileOwner, true);
	}
}

void AFF_Projectile::SetStats(UFF_StatsComponent* inStatsComponent)
{
	StatsComponent = inStatsComponent;
}

// Called when the game starts or when spawned
void AFF_Projectile::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AFF_Projectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
