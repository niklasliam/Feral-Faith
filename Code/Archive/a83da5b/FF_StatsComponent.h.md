# FF_StatsComponent.h

Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael, MichaelB-afk.

My edits are grouped by their original line numbers. Gaps represent omitted code from the shared file.



### 7-7

```cpp
#include "TimerManager.h"
```

### 34-44

```cpp
ProjectileSize,
	KnockImpact
};

UENUM(BlueprintType)
enum class EFF_BoolStats : uint8
{
	None = 0 UMETA(Hidden),
	CanPierce,
	CanRecoil,
	CanFreeze
```

### 67-69

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFreezeChanged, bool, bIsFrozen);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHit);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInvulnerabilityEnded);
```

### 81-83

```cpp
bool GetBoolStat(EFF_BoolStats inStat);
void SetBoolStat(EFF_BoolStats inStat, bool outValue);
```

### 85-85

```cpp
void ResetBoolsToDefault();
```

### 88-88

```cpp
void ApplyFreeze(float Duration);
```

### 93-101

```cpp
UPROPERTY(BlueprintAssignable)
FOnFreezeChanged OnFreezeChanged;

UPROPERTY(BlueprintAssignable)
FOnHit OnHit;

UPROPERTY(BlueprintAssignable)
FOnInvulnerabilityEnded OnInvulnerabilityEnded;
```

### 105-106

```cpp
void InvulnerableCooldownEnded();
```

### 136-138

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = DamageCooldown, meta = (AllowPrivateAccess = true))
float DefaultKnockImpact = 800.0f;
```

### 142-162

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = DamageCooldown, meta = (AllowPrivateAccess = true))
float InvulnerableCooldown = 0.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Defaults, meta = (AllowPrivateAccess = true))
bool DefaultPierceState = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Defaults, meta = (AllowPrivateAccess = true))
bool DefaultRecoilState = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Defaults, meta = (AllowPrivateAccess = true))
bool DefaultFreezeState = false;

bool CannotBeDamaged = false;

bool bIsFrozen = false;

FTimerHandle FreezeHandle;

FTimerHandle CooldownHandle;
```

### 164-164

```cpp
TMap<EFF_BoolStats, bool> BoolStats = {};
```
