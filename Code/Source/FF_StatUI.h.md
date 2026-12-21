# FF_StatUI.h

Shared file. Other contributors in this revision: BigMoneyMichael, MichaelB-afk.

My edits are grouped by their original line numbers. Gaps represent omitted code from the shared file.

[Earlier HUD implementation](../Archive/cd37f68/FF_StatUI.cpp)

### 1-9

```cpp
// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Player/FF_PlayerStats.h"
```

### 12-12

```cpp
#include "Private/FF_StatsComponent.h"
```

### 15-16

```cpp
#include "FF_StatUI.generated.h"
```

### 18-23

```cpp
UCLASS()
class UFF_StatUI : public UUserWidget
{
	GENERATED_BODY()
```

### 31-31

```cpp
UFUNCTION()
```
