# FF_StatsComponent.h

Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael, MichaelB-afk.

My edits are grouped by their original line numbers. Gaps represent omitted code from the shared file.



### 7-7

```cpp
#include "TimerManager.h"
```

### 33-33

```cpp
ProjectileSize,
```

### 38-43

```cpp
};

UENUM(BlueprintType)
enum class EFF_BoolStats : uint8
{
	None = 0 UMETA(Hidden),
```

### 88-90

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFreezeChanged, bool, bIsFrozen);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHit);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInvulnerabilityEnded);
```

### 104-105

```cpp
void SetBoolStat(EFF_BoolStats inStat, bool outValue);
```

### 110-110

```cpp
void ApplyFreeze(float Duration);
```

### 121-129

```cpp
UPROPERTY(BlueprintAssignable)
FOnFreezeChanged OnFreezeChanged;

UPROPERTY(BlueprintAssignable)
FOnHit OnHit;

UPROPERTY(BlueprintAssignable)
FOnInvulnerabilityEnded OnInvulnerabilityEnded;
```

### 136-137

```cpp
void InvulnerableCooldownEnded();
```

### 235-236

```cpp
bool IsStillInvulnerable = false;
```

### 238-239

```cpp
bool CannotBeDamaged = false;
```

### 241-242

```cpp
bool bIsFrozen = false;
```

### 244-245

```cpp
FTimerHandle FreezeHandle;
FTimerHandle CooldownHandle;
```
