// Feral Faith | Niklas Mosbach | AwesomeProjectCharacter.h
// Earlier version a2c4411 | Source/AwesomeProject/AwesomeProjectCharacter.h
// Shared file. Other contributors in this revision: BigMoneyMichael, MichaelB-afk.
// Early player prototype. Includes shared setup and projectile integration.
// Changes by teammates are identified below by original line number.
// BigMoneyMichael | 11, 20-21, 26, 34, 38, 66-71, 95, 98-102, 133-137
// MichaelB-afk | 1-4, 6, 8, 14-17, 22, 25, 27-33, 35-37, 39-40, 103, 113-122, 125-130, 150-151

// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "InputActionValue.h"
#include "CoreMinimal.h"
#include "Player/FF_PlayerStats.h"
#include "GameFramework/Character.h"
#include "Blueprint/UserWidget.h"
#include "FF_Projectile.h"
#include "Items/FF_ItemCollector.h"
#include "StatUI/FF_StatUI.h"
#include "Private/FF_StatsComponent.h"
#include "AwesomeProjectCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputMappingContext;
class UInputAction;
class UFF_Inventory;
class UFF_StatsComponent;

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStatsChanged, const FF_PlayerStats&, UpdatedStats);

UCLASS(abstract)
class AAwesomeProjectCharacter : public ACharacter, public IFF_ItemCollector
{
	GENERATED_BODY()

private:
	int32 PlayerID = 0;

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

	//Vector for current shoot direction
	FVector CurrentShootDirection;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UFF_Inventory> InventoryComponent = nullptr;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UFF_StatsComponent> StatsComponent = nullptr;

	//Time bewteen shots
	/*float FireRate = 0.2f; */

	//Control the amount of fired shots
	float FireTimer = 0.0f;

	//Tracks if player is currently shooting
	bool bIsShooting = false;

	//Tracks if pause menu is currently open
	bool bIsCurrentlyOpen = false;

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

	void ChangeStat(EFF_BuffMode inMode, float& inStat, float inValue);


	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UFF_StatUI> StatUIClass;


	UPROPERTY()
	UFF_StatUI* StatUIInstance = nullptr;

public:
	/** Constructor */
	AAwesomeProjectCharacter();

	/** Initialization */
	bool Initialize(int32 InPlayerId);
	virtual void BeginPlay() override;

	/** Update */
	virtual void Tick(float DeltaSeconds) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Returns the camera component **/
	UCameraComponent* GetTopDownCameraComponent() const { return TopDownCameraComponent.Get(); }

	/** Returns the Camera Boom component **/
	USpringArmComponent* GetCameraBoom() const { return CameraBoom.Get(); }

	//Makes it possible for the pause menu to toggle pause status
	void TogglePause();

	// Inherited via IFF_Buffable
	void ApplyBuff(FFF_StatBuff inBuff) override;

	void ApplyPickup(FFF_Pickup inPickup) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats") FF_PlayerStats Stats;

	//UPROPERTY(BlueprintAssignable)
	//FOnStatsChanged OnStatsChanged;

	void ApplyDamage(float Damage);

	void HandleDeath();

	UFUNCTION()
	void OnHealthChanged(float health);
};
