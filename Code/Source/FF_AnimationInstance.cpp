// Feral Faith | Niklas Mosbach | FF_AnimationInstance.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/Animations/FF_AnimationInstance.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/FF_AnimationInstance.h"

void UFF_AnimationInstance::OnHealthChanged(float health)
{
    if (health <= 0) PlayAnimationEvent();
}

void UFF_AnimationInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();

    AActor* Owner = GetOwningActor();
    if (!Owner)
    {
        return;
    }

    UFF_StatsComponent* Stats = Owner->GetComponentByClass<UFF_StatsComponent>();
    if (!Stats)
    {
        return;
    }

    Stats->HealthChangeDelegate.AddUniqueDynamic(this, &UFF_AnimationInstance::OnHealthChanged);
}
