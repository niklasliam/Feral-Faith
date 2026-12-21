// Feral Faith | Niklas Mosbach | FF_PlayerCharacter.h
// Project revision f3cc75a | Source/AwesomeProject/FF_PlayerCharacter.h
// Shared file. Other contributors in this revision: BigMoneyMichael, MichaelB-afk.
// My work includes movement, shooting, pause, hit feedback, respawn and match outcomes.
// Shared code includes initialization, collision channels and camera integration.
// Changes by teammates are identified below by original line number.
// BigMoneyMichael | 13, 29-30, 39, 49-50, 52-53, 62-73, 79-89, 91, 130-133, 136-156, 159-166, 173, 177, 220-228
// MichaelB-afk | 1-4, 6, 8, 23-26, 31, 34, 36-38, 40-48, 51, 54-55, 57-61, 112-119, 135, 171-172, 174-176, 178-179, 299-300

// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "InputActionValue.h"
#include "CoreMinimal.h"
#include "Player/FF_PlayerStats.h"
#include "GameFramework/Character.h"
#include "Blueprint/UserWidget.h"
#include "Math/UnrealMathUtility.h"
#include "Animation/AnimMontage.h"
#include "FF_Projectile.h"
#include "Items/FF_ItemCollector.h"
#include "Game/FF_Gamemode.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraComponent.h"
#include "Engine/GameViewportClient.h"
#include "Arena/FF_ArenaTransition.h"
#include "Initializable.h"
#include "RespawnUI/FF_RespawnUI.h"
#include "StatUI/FF_StatUI.h"
#include "Private/FF_StatsComponent.h"
#include "FF_PlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputMappingContext;
class UInputAction;
class UFF_Inventory;
class UFF_StatsComponent;

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStatsChanged, const FF_PlayerStats&, UpdatedStats);

UCLASS(abstract)
class AFF_PlayerCharacter : public ACharacter, public IInitializable
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "SFX TEST")
	FGameplayTag AudioTestTag;

	UFUNCTION(CallInEditor, Category = "SFX TEST")
	void TestSFX()
	{
		PlaySFX(AudioTestTag);
	}

	/** Constructor */
	AFF_PlayerCharacter();
	virtual void BeginPlay() override;

	/** Initialization */
	bool Initialize(int32 InChannel, AFF_GameMode* InGameMode) override;
	void SetCollider(ECollisionChannel CollisionChannel, FName ProfileName) override;

	UFUNCTION(BlueprintCallable)
	bool IsAlive() const
	{
		return !bIsDead;
	}

	/** Update */
	virtual void Tick(float DeltaSeconds) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Returns the camera component **/
	UCameraComponent* GetTopDownCameraComponent() const { return TopDownCameraComponent.Get(); }

	/** Returns the Camera Boom component **/
	USpringArmComponent* GetCameraBoom() const { return CameraBoom.Get(); }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	TObjectPtr<ACameraActor> ArenaCamera;

	void UpdateChannel(int32 InChannel);

	//Makes it possible for the pause menu to toggle pause status
	void TogglePause();

	//UPROPERTY(BlueprintAssignable)
	//FOnStatsChanged OnStatsChanged;

	void ApplyDamage(float Damage);

	UFUNCTION()
	void OnHealthChanged(float health);

	void InitiateRespwan();

	void InitiateArenaSequnece();

	void SetSecondBoss();

	void ArenaFight();

	void CancelRespawn();

	void RegainHealth();

	void DisablePlayerMovement();

	void SetPlayDamaged();

	void SetArenaMode();

	void SetShooting();

	void SetOriginalChannel(int32 TheChannel);

	void PlaySfx(FGameplayTag Tag, float Pitch, float Volume)
	{
		if (AFF_GameMode* GM = GetGameMode())
		{
			GM->PlaySFX(Tag, this);
		}
	}

	UFF_ArenaTransition* GetArenaWidget() const
	{
		return ArenaWidget;
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsShooting = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
	UAnimMontage* DeathMontage;

protected:
	UPROPERTY(EditDefaultsOnly)
	bool IsRaccoon = true;

private:
	//To execute movement
	void Move(const FInputActionValue& Value);

	//To shot projectiles
	void Shoot(const FInputActionValue& Value);

	//Stop shooting projectiles
	void StopShooting(const FInputActionValue& Value);

	//Stop shooting projectiles
	void PauseGame(const FInputActionValue& Value);

	void FireProjectile();

	// Callback to handle Collisions with other Actors. Currently only used to pick up items.
	UFUNCTION()
	void HandleComponentHit(UPrimitiveComponent* inHitComp, AActor* inOtherActor, UPrimitiveComponent* inOtherComp, FVector inNormalImpulse, const FHitResult& inHit);

	UFUNCTION()
	void HandleComponentOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void EnablePlayerMovement();

	UFUNCTION()
	void StartFlicker();

	void ToggleFlicker();

	UFUNCTION()
	void StopFlicker();

	void EnableSplitScreen();

	//int32 PlayerID = 0;
	TObjectPtr<UMeshComponent> Mesh;

	/** Top down camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> TopDownCameraComponent;

	/** Camera boom positioning the camera above the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> MappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ShootAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AFF_Projectile> ProjectileClass;

	//Pause menu class
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> PauseMenuClass;

	//Reference for widget
	UUserWidget* PauseMenuInstance;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> RespawnWidgetClass;

	UPROPERTY()
	UFF_RespawnUI* RespawnWidget;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> ArenaWidgetClass;

	UPROPERTY()
	UFF_ArenaTransition* ArenaWidget;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> EndSequenceClass;

	//Vector for current shoot direction
	FVector CurrentShootDirection;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UFF_Inventory> InventoryComponent = nullptr;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UFF_StatsComponent> StatsComponent = nullptr;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCapsuleComponent> ItemHitbox = nullptr;

	//Control the amount of fired shots
	float FireTimer = 0.0f;

	//Tracks if pause menu is currently open
	bool bIsCurrentlyOpen = false;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UFF_StatUI> StatUIClass;

	UPROPERTY()
	UFF_StatUI* StatUIInstance = nullptr;

	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;

	bool bFlashOn = false;

	FTimerHandle FlickerHandle;

	FTimerHandle EnableMovementTimer;

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	FGameplayTag SFXTakeDamage;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* VictoryMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	float TakeDamagePitch = 1.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	float TakeDamageVolume = 1.0f;

	float InterpSpeed = 10.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float ZoomValue = 500.0f;

	UPROPERTY()
	bool bIsDead = false;

	bool bCanShoot = false;

	bool bCanRespawn = false;

	bool bShouldStop = false;

	bool bArenaFightStarted = false;

	bool bCanPlayDamagedSound = false;

	bool bIsArenaMode = false;

	int32 OriginalChannel;

	FTimerHandle ZoomTimer;

	FVector StartLocation;
	FVector TargetLocation;

	FRotator StartRotation;
	FRotator TargetRotation;

	float StartFOV;
	float TargetFOV;
	float ZoomElapsed;
	float ZoomDuration;

	void StartZoomToPlayer();
	void UpdateCameraZoom();
};
