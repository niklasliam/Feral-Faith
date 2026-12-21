// Feral Faith | Niklas Mosbach | FF_AnimationInstance.h
// Project revision f3cc75a | Source/AwesomeProject/Private/Animations/FF_AnimationInstance.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "FF_StatsComponent.h"
#include "FF_AnimationInstance.generated.h"

/**
 *
 */
UCLASS()
class UFF_AnimationInstance : public UAnimInstance
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintImplementableEvent, Category = "Effects")
	void PlayAnimationEvent();

private:

	UFUNCTION()
	void OnHealthChanged(float health);

	virtual void NativeInitializeAnimation() override;
};
