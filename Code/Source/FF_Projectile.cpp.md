# FF_Projectile.cpp

Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael, MichaelB-afk.

My edits are grouped by their original line numbers. Gaps represent omitted code from the shared file.

[Earlier projectile implementation](../Archive/43a5a7d/FF_Projectile.cpp)

### 1-4

```cpp
// Fill out your copyright notice in the Description page of Project Settings.


#include "FF_Projectile.h"
```

### 9-9

```cpp
#include "GameFramework/CharacterMovementComponent.h"
```

### 12-12

```cpp
#include "GameFramework/ProjectileMovementComponent.h"
```

### 15-20

```cpp
/// <summary>
/// Initialize the projectile with it's mesh, speed and rotation.
/// </summary>
AFF_Projectile::AFF_Projectile()
{
```

### 23-24 · AFF_Projectile::AFF_Projectile

```cpp
//Create and assign mesh
```

### 30-31 · AFF_Projectile::AFF_Projectile

```cpp
//Create and configure the projectile movement
```

### 56-63 · AFF_Projectile::AFF_Projectile

```cpp
}

/// <summary>
/// Launch the projectile in the according direction, by setting the velocity.
/// </summary>
/// <param name="Direction">The direction where the projectile should travel to</param>
void AFF_Projectile::FireInDirection(const FVector& Direction)
{
```

### 94-96 · void AFF_Projectile::FireInDirection

```cpp
}

Movement->Velocity = Direction * Movement->InitialSpeed;
```
