// Feral Faith | Niklas Mosbach | AwesomeProjectCharacter.cpp
// Earlier version 2f224af | Source/AwesomeProject/AwesomeProjectCharacter.cpp
// Shared file. Other contributors in this revision: BigMoneyMichael, MichaelB-afk.
// Early player prototype. Includes shared setup and projectile integration.
// Other developers’ standalone methods are omitted. See gaps marked below.

// Copyright Epic Games, Inc. All Rights Reserved.

#include "AwesomeProjectCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/Material.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"
#include "Items/FF_Item.h"
#include "Items/FF_Inventory.h"

AAwesomeProjectCharacter::AAwesomeProjectCharacter()
{
	// Set size for player capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	// Create the camera boom component
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));

	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	// Create the camera component
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));

	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	//Deactivate camera boom and top down camrea to evade following camrea
	CameraBoom->SetActive(false);
	TopDownCameraComponent->SetActive(false);

	// Setup Item Pickup
	GetCapsuleComponent()->OnComponentHit.AddDynamic(this, &AAwesomeProjectCharacter::HandleComponentHit);
	InventoryComponent = CreateDefaultSubobject<UFF_Inventory>(TEXT("Inventory"));

	// Setup Stats Component
	if (StatsComponent == nullptr)
	{
		StatsComponent = CreateDefaultSubobject<UFF_StatsComponent>(TEXT("Stats"));
		StatsComponent->ResetToDefault();
	}
}

bool AAwesomeProjectCharacter::Initialize(int32 InPlayerID)
{
	PlayerID = InPlayerID;
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, PlayerID);

	if(!PlayerController)
	{
		PlayerController = UGameplayStatics::CreatePlayer(this, -1, true);

		if (PlayerID == UGameplayStatics::GetNumPlayerControllers(this))
		{
			PlayerController = UGameplayStatics::CreatePlayer(this, -1, true);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Player %d missing but not next in sequence!"), PlayerID);
			return false;
		}
	}

	if (!PlayerController)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create PlayerController for player %d"), PlayerID);
		return false;
	}

	PlayerController->Possess(this);

	//Niklas goated Code
	PlayerController = UGameplayStatics::GetPlayerController(this, PlayerID);
	if (PlayerController)
	{
		StatUIInstance = CreateWidget<UFF_StatUI>(PlayerController, StatUIClass);
		UE_LOG(LogTemp, Warning, TEXT("Created a widget"));
		UE_LOG(LogTemp, Warning, TEXT("Character BeginPlay PlayerID = %d"), PlayerID);
		StatUIInstance->SetPlayerID(PlayerID);
		if (StatUIInstance)
		{
			StatUIInstance->AddToPlayerScreen();
		}
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		if (MappingContext)
		{
			Subsystem->AddMappingContext(MappingContext, 0);
		}
	}

	return true;
}

void AAwesomeProjectCharacter::BeginPlay()
{
	Super::BeginPlay();

	StatsComponent = GetComponentByClass<UFF_StatsComponent>();
	StatsComponent->HealthChangeDelegate.AddUniqueDynamic(this, &AAwesomeProjectCharacter::OnHealthChanged);

	bIsCurrentlyOpen = false;

	//Allow instant first shot
	FireTimer = StatsComponent->GetStatValue(EFF_Stats::FireRate);


}

/// <summary>
/// Convert 2D input vector into world space movements of the character.
/// </summary>
/// <param name="Value">Value for the input vector</param>
void AAwesomeProjectCharacter::Move(const FInputActionValue& Value)
{
	GetCharacterMovement()->MaxWalkSpeed = StatsComponent->GetStatValue(EFF_Stats::Speed);

	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{

		//Move forward/backward
		AddMovementInput(FVector::ForwardVector, MovementVector.Y);

		//Move left/right
		AddMovementInput(FVector::RightVector, MovementVector.X);
	}
}

/// <summary>
/// Bind the input actions accordingly.
/// </summary>
/// <param name="PlayerInputComponent"></param>
void AAwesomeProjectCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//Movement action
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAwesomeProjectCharacter::Move);

		//Shooting actions
		EnhancedInput->BindAction(ShootAction, ETriggerEvent::Triggered, this, &AAwesomeProjectCharacter::Shoot);
		EnhancedInput->BindAction(ShootAction, ETriggerEvent::Completed, this, &AAwesomeProjectCharacter::StopShooting);

		//Pause action
		EnhancedInput->BindAction(PauseAction, ETriggerEvent::Started, this, &AAwesomeProjectCharacter::PauseGame);
	}
}

/// <summary>
/// Handle the shooting input, by spawning a flying projectile in the according direction
/// </summary>
/// <param name="Value"></param>
void AAwesomeProjectCharacter::Shoot(const FInputActionValue& Value)
{
	FVector2D Direction = Value.Get<FVector2D>();

	//Save the shoot direction
	CurrentShootDirection = FVector(Direction.Y, Direction.X, 0.f).GetSafeNormal();

	//Player is currently shooting
	bIsShooting = true;

	//Only fire if cooldown finished
	if (FireTimer >= StatsComponent->GetStatValue(EFF_Stats::FireRate))
	{
		FireProjectile();

		//Reset cooldown timer
		FireTimer = 0.0f;
	}
}

/// <summary>
/// Stops the shooting of the player when there is no shot input.
/// </summary>
/// <param name="Value"></param>
void AAwesomeProjectCharacter::StopShooting(const FInputActionValue& Value)
{
	bIsShooting = false;
}

void AAwesomeProjectCharacter::FireProjectile()
{
	FVector SpawnLocation = GetActorLocation() + CurrentShootDirection * 50.f;

	FRotator Rotation = CurrentShootDirection.Rotation();

	AFF_Projectile* Projectile = GetWorld()->SpawnActor<AFF_Projectile>(ProjectileClass,SpawnLocation,Rotation);


	if (Projectile)
	{
		Projectile->SetOwner(this);
		Projectile->FireInDirection(CurrentShootDirection);
	}
}


// Team methods omitted from the portfolio.


void AAwesomeProjectCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	//Increase timer every frame
	FireTimer += DeltaSeconds;

	//Stop if player is not shooting
	if (!bIsShooting) return;

	//Shoot again once enough time passed
	if (FireTimer >= StatsComponent->GetStatValue(EFF_Stats::FireRate))
	{
		FireProjectile();

		//Reset timer
		FireTimer = 0.0f;
	}
}

/// <summary>
/// Pauses or unpauses the game and opens or closes the pause menu UI.
/// </summary>
/// <param name="Value"></param>
void AAwesomeProjectCharacter::TogglePause()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	if (bIsCurrentlyOpen)
	{
		UGameplayStatics::SetGamePaused(this, false);

		if (PauseMenuInstance)
		{
			PauseMenuInstance->RemoveFromParent();
		}

		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;

		bIsCurrentlyOpen = false;
	}
	else if (!bIsCurrentlyOpen)
	{
		UGameplayStatics::SetGamePaused(this, true);

		if (PauseMenuClass)
		{
			PauseMenuInstance = CreateWidget<UUserWidget>(PC, PauseMenuClass);

			if (PauseMenuInstance)
			{
				PauseMenuInstance->AddToViewport();
			}
		}

		PC->SetInputMode(FInputModeGameAndUI());
		PC->bShowMouseCursor = true;

		bIsCurrentlyOpen = true;
	}
}


// Team methods omitted from the portfolio.


/// <summary>
/// Activates the toggle that holds the actual pausing logic.
/// </summary>
/// <param name="Value"></param>
void AAwesomeProjectCharacter::PauseGame(const FInputActionValue& Value)
{
	TogglePause();
}

//void AAwesomeProjectCharacter::ApplyDamage(float Damage)
//{
//	Stats.CurrentHealth -= Damage;
//
//	if (Stats.CurrentHealth <= 0.f)
//	{
//		Stats.CurrentHealth = 0.f;
//		HandleDeath();
//	}
//
//	//OnStatsChanged.Broadcast(Stats);
//}
//
//void AAwesomeProjectCharacter::HandleDeath()
//{
//	UE_LOG(LogTemp, Warning, TEXT("Player is ded"));
//
//	GetCharacterMovement()->DisableMovement();
//}

void AAwesomeProjectCharacter::OnHealthChanged(float health)
{
	if (StatUIInstance != nullptr)
	{
	StatUIInstance->UpdateStats(StatsComponent);
	}

	if (health <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player is ded"));

		GetCharacterMovement()->DisableMovement();
	}
}
