// Feral Faith | Niklas Mosbach | FF_PlayerCharacter.cpp
// Project revision f3cc75a | Source/AwesomeProject/FF_PlayerCharacter.cpp
// Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael, MichaelB-afk.
// My work includes movement, shooting, pause, hit feedback, respawn and match outcomes.
// Shared code includes initialization, collision channels and camera integration.
// ArenaFight includes enemy cleanup by AesirSkadi. The active camera Play call is by MichaelB-afk.
// My previous zoom timer setup is commented out in the original.
// Other developers’ standalone methods are omitted. See gaps marked below.

// Copyright Epic Games, Inc. All Rights Reserved.

#include "FF_PlayerCharacter.h"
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
#include "FF_DebugLog.h"

AFF_PlayerCharacter::AFF_PlayerCharacter()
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
	//GetCapsuleComponent()->OnComponentHit.AddDynamic(this, &AFF_PlayerCharacter::HandleComponentHit);
	//GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AFF_PlayerCharacter::HandleComponentOverlap);
	ItemHitbox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Item Collection Hitbox"));
	if (ItemHitbox)
	{
		ItemHitbox->SetupAttachment(RootComponent);
		ItemHitbox->InitCapsuleSize(70.0f, 100.0f);
		ItemHitbox->OnComponentBeginOverlap.AddDynamic(this, &AFF_PlayerCharacter::HandleComponentOverlap);
	}
	else
	{
		LOG_ERROR(LogItem, "Failed to create Item hitbox!");
	}

	InventoryComponent = CreateDefaultSubobject<UFF_Inventory>(TEXT("Inventory"));

	// Setup Stats Component
	if (StatsComponent == nullptr)
	{
		StatsComponent = CreateDefaultSubobject<UFF_StatsComponent>(TEXT("Stats"));
		StatsComponent->ResetToDefault();
	}
}

void AFF_PlayerCharacter::UpdateChannel(int32 InChannel)
{
	SetChannel(InChannel);
}

bool AFF_PlayerCharacter::Initialize(int32 InChannel, AFF_GameMode* InGameMode)
{
	UpdateChannel(InChannel);
	SetGameMode(InGameMode);

	bCanRespawn = true;
	bCanShoot = true;

	APlayerController* PlayerController = GetGameMode()->GetPlayerController(InChannel);

	if (!PlayerController)
	{
		UE_LOG(LogTemp, Error, TEXT("Player %d has no controller"), InChannel);
		return false;
	}

	SetOwner(PlayerController);
	PlayerController->Possess(this);

	StatUIInstance = CreateWidget<UFF_StatUI>(PlayerController, StatUIClass);

	UE_LOG(LogTemp, Warning, TEXT("Created a widget"));
	UE_LOG(LogTemp, Warning, TEXT("Character BeginPlay PlayerID = %d"), GetChannel());
	//StatUIInstance->SetChannel(GetChannel());
	if (StatUIInstance && StatsComponent)
	{
		StatUIInstance->SetStatsComponent(StatsComponent);
		StatUIInstance->AddToPlayerScreen();
	}
	else
	{
		LOG_ERROR(LogPlayer, "StatUICreation failed!");
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		if (MappingContext)
		{
			Subsystem->AddMappingContext(MappingContext, 0);
		}
	}

	EnableSplitScreen();

	return true;
}

void AFF_PlayerCharacter::SetCollider(ECollisionChannel CollisionChannel, FName ProfileName)
{
	GetCapsuleComponent()->SetCollisionObjectType(CollisionChannel);
	GetCapsuleComponent()->SetCollisionProfileName(ProfileName);
}

void AFF_PlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	StatsComponent = GetComponentByClass<UFF_StatsComponent>();
	StatsComponent->HealthChangeDelegate.AddUniqueDynamic(this, &AFF_PlayerCharacter::OnHealthChanged);

	bIsCurrentlyOpen = false;

	//Allow instant first shot
	FireTimer = StatsComponent->GetStatValue(EFF_Stats::FireRate);

	Mesh = GetMesh();

	if (Mesh)
	{
		UMaterialInterface* BaseMat = Mesh->GetMaterial(0);

		DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMat, this);

		Mesh->SetMaterial(0, DynamicMaterial);
	}
	StatsComponent->OnHit.AddDynamic(this, &AFF_PlayerCharacter::StartFlicker);
	StatsComponent->OnInvulnerabilityEnded.AddDynamic(this, &AFF_PlayerCharacter::StopFlicker);

	bCanShoot = true;

	GetCharacterMovement()->bEnablePhysicsInteraction = false;
}

/// <summary>
/// Convert 2D input vector into world space movements of the character.
/// </summary>
/// <param name="Value">Value for the input vector</param>
void AFF_PlayerCharacter::Move(const FInputActionValue& Value)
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
void AFF_PlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//Movement action
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFF_PlayerCharacter::Move);

		//Shooting actions
		EnhancedInput->BindAction(ShootAction, ETriggerEvent::Triggered, this, &AFF_PlayerCharacter::Shoot);
		EnhancedInput->BindAction(ShootAction, ETriggerEvent::Completed, this, &AFF_PlayerCharacter::StopShooting);

		//Pause action
		EnhancedInput->BindAction(PauseAction, ETriggerEvent::Started, this, &AFF_PlayerCharacter::PauseGame);
	}
}

/// <summary>
/// Handle the shooting input, by spawning a flying projectile in the according direction
/// </summary>
/// <param name="Value"></param>
void AFF_PlayerCharacter::Shoot(const FInputActionValue& Value)
{
	if (!bCanShoot) return;

	GetCharacterMovement()->bOrientRotationToMovement = false;

	FVector2D Direction = Value.Get<FVector2D>();

	//Save the shoot direction
	CurrentShootDirection = FVector(Direction.Y, Direction.X, 0.f).GetSafeNormal();

	float DeltaTime = GetWorld()->GetDeltaSeconds();

	FQuat NewQuat = FMath::QInterpTo(GetActorRotation().Quaternion(), CurrentShootDirection.Rotation().Quaternion(), DeltaTime, InterpSpeed);

	SetActorRotation(NewQuat);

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
void AFF_PlayerCharacter::StopShooting(const FInputActionValue& Value)
{
	bIsShooting = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
}

void AFF_PlayerCharacter::FireProjectile()
{
	FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 37.f;
	FRotator Rotation = CurrentShootDirection.Rotation();

	auto projectileActor = GetGameMode()->SpawnInitializable(GetChannel(), ProjectileClass, FTransform(Rotation, SpawnLocation));
	if (auto* projectile = Cast<AFF_Projectile>(projectileActor))
	{
		projectile->SetProjectileOwner(this, GetChannel());
		projectile->SetStats(StatsComponent);
		projectile->FireInDirection(CurrentShootDirection);
		GetGameMode()->PlaySFX(FF_AudioTags::Player::Shot::Fired(), this);
	}
	else
	{
		LOG_ERROR(LogPlayer, "Failed to spawn projectile!");
		return;
	}
}


// Team methods omitted from the portfolio.


void AFF_PlayerCharacter::Tick(float DeltaSeconds)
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
void AFF_PlayerCharacter::TogglePause()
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

/// <summary>
/// Activates the toggle that holds the actual pausing logic.
/// </summary>
/// <param name="Value"></param>
void AFF_PlayerCharacter::PauseGame(const FInputActionValue& Value)
{
	TogglePause();
}

void AFF_PlayerCharacter::SetPlayDamaged()
{
	bCanPlayDamagedSound = true;
}

void AFF_PlayerCharacter::SetArenaMode()
{
	bIsArenaMode = true;

	if (!IsRaccoon && StatUIInstance)
	{
		// Disable Stat visibility for arena
		StatUIInstance->SetCanTurnVisible(false);
		StatUIInstance->SwapHealthBars();
		StatUIInstance->RemoveFromViewport();
		StatUIInstance->AddToViewport();

		UE_LOG(LogTemp, Warning, TEXT("Swapping healthbars! IsRaccoon: %s"), (IsRaccoon ? TEXT("True") : TEXT("False")));
	}
	else if (IsRaccoon && StatUIInstance)
	{
		// Disable Stat visibility for arena
		StatUIInstance->SetCanTurnVisible(false);
		UE_LOG(LogTemp, Warning, TEXT("Not Swapping healthbars! IsRaccoon: %s"), (IsRaccoon ? TEXT("True") : TEXT("False")));
	}
}

void AFF_PlayerCharacter::SetShooting()
{
	bCanShoot = false;
	bIsShooting = false;
}

void AFF_PlayerCharacter::SetOriginalChannel(int32 TheChannel)
{
	OriginalChannel = TheChannel;
}

void AFF_PlayerCharacter::OnHealthChanged(float health)
{
	if (!bIsDead)
	{
		if (StatUIInstance != nullptr)
		{
			//StatUIInstance->UpdateStats(StatsComponent);
		}

		if (bCanPlayDamagedSound)
		{
			GetGameMode()->PlaySFX(SFXTakeDamage, this, TakeDamagePitch, TakeDamageVolume);

			bCanPlayDamagedSound = false;
		}

		if (health <= 0 && !bIsDead && !bIsArenaMode)
		{
			bIsDead = true;

			UE_LOG(LogTemp, Warning, TEXT("Player is ded"));

			GetCharacterMovement()->DisableMovement();

			bIsShooting = false;

			bCanShoot = false;

			if (DeathMontage)
			{
				PlayAnimMontage(DeathMontage);

				APlayerController* PC = Cast<APlayerController>(GetController());

				if (PC && RespawnWidgetClass && bCanRespawn)
				{
					RespawnWidget = CreateWidget<UFF_RespawnUI>(PC, RespawnWidgetClass);

					if (RespawnWidget)
					{
						RespawnWidget->AddToPlayerScreen();
						RespawnWidget->StartSequence();
					}
				}
			}
		}

		else if (health <= 0 && !bIsDead && bIsArenaMode)
		{
			bIsDead = true;

			UE_LOG(LogTemp, Warning, TEXT("Passt Prefekt"));

			GetCharacterMovement()->DisableMovement();

			bIsShooting = false;

			bCanShoot = false;

			if (DeathMontage)
			{
				PlayAnimMontage(DeathMontage);
			}

			UE_LOG(LogTemp, Warning, TEXT("My Channel: %d"), GetChannel());

			if (AFF_PlayerCharacter* OtherPlayer = Cast<AFF_PlayerCharacter>(GetGameMode()->GetOtherPlayer(OriginalChannel)))
			{
				SetActorRotation(FRotator(0.f, 90.f, 0.f));
				OtherPlayer->SetActorRotation(FRotator(0.f, 90.f, 0.f));
				OtherPlayer->RegainHealth();
				OtherPlayer->StartZoomToPlayer();
				OtherPlayer->GetCharacterMovement()->DisableMovement();
				OtherPlayer->SetShooting();
				OtherPlayer->PlayAnimMontage(VictoryMontage);

				if (EndSequenceClass)
				{
					if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
					{
						CreateWidget<UUserWidget>(PC, EndSequenceClass)->AddToPlayerScreen();
					}
				}
			}
		}
	}
}

void AFF_PlayerCharacter::InitiateRespwan()
{
	StopAnimMontage(DeathMontage);

	bIsDead = false;

	AFF_GameMode* GameModus = Cast<AFF_GameMode>(UGameplayStatics::GetGameMode(GetWorld()));

	if (GameModus)
	{
		GameModus->HandlePlayerDeath(GetChannel());
	}

	if (RespawnWidget)
	{
		RespawnWidget->RemoveFromParent();
	}

	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	bCanShoot = true;

	StatsComponent->ChangeStat(EFF_StatChangeMode::SetToValue, EFF_Stats::CurrentHealth, StatsComponent->GetStatValue(EFF_Stats::MaxHealth));
}

void AFF_PlayerCharacter::InitiateArenaSequnece()
{
	APlayerController* PC = Cast<APlayerController>(GetController());

	if (PC && ArenaWidgetClass)
	{
		ArenaWidget = CreateWidget<UFF_ArenaTransition>(PC, ArenaWidgetClass);

		if (ArenaWidget)
		{
			ArenaWidget->AddToViewport();
			ArenaWidget->InitiateSequence();
		}
	}
}

void AFF_PlayerCharacter::SetSecondBoss()
{
	if (ArenaWidget)
	{
		ArenaWidget->RemoveFromParent();
		ArenaWidget = nullptr;
	}

	APlayerController* PC = Cast<APlayerController>(GetController());

	if (PC && ArenaWidgetClass)
	{
		ArenaWidget = CreateWidget<UFF_ArenaTransition>(PC, ArenaWidgetClass);

		if (ArenaWidget)
		{
			ArenaWidget->AddToViewport();
		}
	}
}

void AFF_PlayerCharacter::RegainHealth()
{
	StatsComponent->ChangeStat(EFF_StatChangeMode::SetToValue, EFF_Stats::CurrentHealth, StatsComponent->GetStatValue(EFF_Stats::MaxHealth));
}


void AFF_PlayerCharacter::ArenaFight()
{
	bArenaFightStarted = true;

	UE_LOG(LogTemp, Warning, TEXT("The Fight started"));

	GetWorld()->GetGameViewport()->SetForceDisableSplitscreen(true);

	TArray<AActor*> Actors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AFF_BaseEnemyAI::StaticClass(), Actors);
	for (AActor* Actor : Actors)
	{
		if (IsValid(Actor))
		{
			Actor->Destroy();
		}
	}
}

void AFF_PlayerCharacter::DisablePlayerMovement()
{
	APlayerController* PC = Cast<APlayerController>(GetController());

	bCanShoot = false;
	bIsShooting = false;

	if (PC)
	{
		DisableInput(PC);
	}

	GetWorldTimerManager().SetTimer(EnableMovementTimer, this, &AFF_PlayerCharacter::EnablePlayerMovement, 3.0f, false);
}

void AFF_PlayerCharacter::EnablePlayerMovement()
{
	APlayerController* PC = Cast<APlayerController>(GetController());

	if (PC)
	{
		EnableInput(PC);
	}

	bCanShoot = true;
}

void AFF_PlayerCharacter::CancelRespawn()
{
	bCanRespawn = false;

	if (RespawnWidget)
	{
		RespawnWidget->CancelRespawn();
		RespawnWidget = nullptr;
	}
}

void AFF_PlayerCharacter::StartFlicker()
{
	if (!bIsDead)
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(FlickerHandle))
			return;

		GetWorld()->GetTimerManager().SetTimer(FlickerHandle, this, &AFF_PlayerCharacter::ToggleFlicker, 0.1f, true);

	}
}

void AFF_PlayerCharacter::ToggleFlicker()
{
	bFlashOn = !bFlashOn;

	GetMesh()->SetVisibility(bFlashOn);
}

void AFF_PlayerCharacter::StopFlicker()
{
	UE_LOG(LogTemp, Warning, TEXT("Stop Flicker was called"));

	GetWorld()->GetTimerManager().ClearTimer(FlickerHandle);

	GetMesh()->SetVisibility(true);

}

void AFF_PlayerCharacter::EnableSplitScreen()
{
	if (UGameViewportClient* Viewport = GetWorld()->GetGameViewport())
	{
		Viewport->SetForceDisableSplitscreen(false);
		Viewport->UpdateActiveSplitscreenType();
	}
}

void AFF_PlayerCharacter::StartZoomToPlayer()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	AFF_Camera* Camera = Cast<AFF_Camera>(PC->GetViewTarget());
	if (!Camera) return;

	Camera->Play();
	/*
	StartFOV = Camera->GetCameraComponent()->FieldOfView;
	TargetFOV = 70.0f;

	ZoomElapsed = 0.0f;
	ZoomDuration = 2.0f;


	StartLocation = Camera->GetActorLocation();
	StartRotation = Camera->GetActorRotation();


	FVector CameraDirection = (StartLocation - GetActorLocation()).GetSafeNormal();


	TargetLocation = GetActorLocation()
		+ CameraDirection * 700.f;

	FVector LookAtLocation = GetActorLocation() + FVector(0.f, 0.f, 100.f);

	TargetRotation = (LookAtLocation - TargetLocation).Rotation();


	GetWorld()->GetTimerManager().SetTimer(
		ZoomTimer,
		this,
		&AFF_PlayerCharacter::UpdateCameraZoom,
		0.01f,
		true
	);
	*/
}

void AFF_PlayerCharacter::UpdateCameraZoom()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	ACameraActor* Camera = Cast<ACameraActor>(PC->GetViewTarget());
	if (!Camera) return;

	ZoomElapsed += 0.01f;

	float Alpha = FMath::Clamp(ZoomElapsed / ZoomDuration, 0.0f, 1.0f);
	Alpha = FMath::InterpEaseInOut(0.0f, 1.0f, Alpha, 2.0f);


	float NewFOV = FMath::Lerp(StartFOV, TargetFOV, Alpha);

	Camera->GetCameraComponent()->SetFieldOfView(NewFOV);


	FVector NewLocation = FMath::Lerp(StartLocation, TargetLocation, Alpha);

	Camera->SetActorLocation(NewLocation);


	FRotator NewRotation = FMath::Lerp(StartRotation, TargetRotation, Alpha);

	//Camera->SetActorRotation(NewRotation);

	if (Alpha >= 1.0f)
	{
		Camera->GetCameraComponent()->SetFieldOfView(TargetFOV);
		Camera->SetActorLocation(TargetLocation);
		//Camera->SetActorRotation(TargetRotation);

		GetWorld()->GetTimerManager().ClearTimer(ZoomTimer);
	}
}
