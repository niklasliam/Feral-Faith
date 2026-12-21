# FF_Projectile.h

Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael, MichaelB-afk.

My edits are grouped by their original line numbers. Gaps represent omitted code from the shared file.



### 1-7

```cpp
// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/StaticMeshComponent.h"
```

### 9-10

```cpp
#include "TimerManager.h"
#include "Player/FF_PlayerStats.h"
```

### 13-14

```cpp
#include "FF_Projectile.generated.h"
```

### 18-18

```cpp
UCLASS()
```

### 20-21

```cpp
{
	GENERATED_BODY()
```

### 24-26

```cpp
// Sets default values for this actor's properties
AFF_Projectile();
```

### 37-38

```cpp
protected:
	// Called when the game starts or when spawned
```
