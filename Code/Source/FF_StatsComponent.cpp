// Feral Faith | Niklas Mosbach | FF_StatsComponent.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/FF_StatsComponent.cpp
// Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael.
// Shared methods keep their context. The ranges mark my edits in the original file.

// Original lines 144-160. Niklas last edited 145, 147-149, 160.
bool UFF_StatsComponent::GetBoolStat(EFF_BoolStats inStat) const
{
	if (const bool* value = BoolStats.Find(inStat))
	{
		return *value;
	}
	else
	{
		UEnum* enumPtr = StaticEnum<EFF_BoolStats>();
		if (enumPtr)
		{
			FString message = enumPtr->GetNameStringByValue(static_cast<int64>(inStat));
			UE_LOG(LogStat, Error, TEXT("Can't get bool Stat Value! Unable to find %s in Stats Map!"), *message);
		}
		return false;
	}
}

// Original lines 162-177. Niklas last edited 163, 177.
void UFF_StatsComponent::SetBoolStat(EFF_BoolStats inStat, bool inValue)
{
	if (bool* value = BoolStats.Find(inStat))
	{
		*value = inValue;
	}
	else
	{
		UEnum* enumPtr = StaticEnum<EFF_BoolStats>();
		if (enumPtr)
		{
			FString message = enumPtr->GetNameStringByValue(static_cast<int64>(inStat));
			UE_LOG(LogStat, Error, TEXT("Can't set bool Stat Value! Unable to find %s in Stats Map!"), *message);
		}
	}
}

// Original lines 179-196. Niklas last edited 195-196.
void UFF_StatsComponent::ResetToDefault()
{
	Stats =
	{
		{ EFF_Stats::MaxHealth, MaxHealth },
		{ EFF_Stats::CurrentHealth, CurrentHealth },
		{ EFF_Stats::Damage, Damage },
		{ EFF_Stats::Range, Range },
		{ EFF_Stats::Speed, Speed },
		{ EFF_Stats::FireRate, FireRate },
		{ EFF_Stats::ProjectileSpeed, ProjectileSpeed },
		{ EFF_Stats::ProjectileSize, ProjectileSize },
		{ EFF_Stats::InvulnerabilityCooldown, InvulnerabilityCooldown },
		{ EFF_Stats::KnockImpact, KnockImpact },
		{ EFF_Stats::HomingRadius, HomingRadius },
		{ EFF_Stats::FrozenSpeedMultiplier, FrozenSpeedMultiplier }
	};
}

// Original lines 198-212. Niklas last edited 199.
void UFF_StatsComponent::ResetBoolsToDefault()
{
	BoolStats =
	{
		{ EFF_BoolStats::HasPierce, HasPierceDefault },
		{ EFF_BoolStats::CanBePierced, CanBePiercedDefault },
		{ EFF_BoolStats::HasKnockback, HasKnockbackDefault },
		{ EFF_BoolStats::CanBeKnockedBack, CanBeKnockedBackDefault },
		{ EFF_BoolStats::HasFreeze, HasFreezeDefault },
		{ EFF_BoolStats::CanBeFrozen, CanBeFrozenDefault },
		{ EFF_BoolStats::HasHoming, HasHomingDefault },
		{ EFF_BoolStats::CanBeHomingTarget, CanBeHomingTargetDefault },
		{ EFF_BoolStats::IsInvulnerable, IsStillInvulnerable }
	};
}

// Original lines 214-235. Niklas last edited 217-218, 220, 222, 224, 227-231, 233-235.
void UFF_StatsComponent::ApplyDamage(const float inDamage)
{
	if (!GetBoolStat(EFF_BoolStats::IsInvulnerable))
	{
		if (AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(GetOwner())) Player->SetPlayDamaged();

		ChangeStat(EFF_StatChangeMode::Subtractive, EFF_Stats::CurrentHealth, inDamage);

		OnHit.Broadcast();

		SetBoolStat(EFF_BoolStats::IsInvulnerable, true);

		if (GetStatValue(EFF_Stats::InvulnerabilityCooldown) <= 0)
		{
			InvulnerableCooldownEnded();
		}
		else
		{
			GetWorld()->GetTimerManager().SetTimer(CooldownHandle, this, &UFF_StatsComponent::InvulnerableCooldownEnded, GetStatValue(EFF_Stats::InvulnerabilityCooldown), false);
		}
	}
}

// Original lines 237-261. Niklas last edited 238-239, 241, 243, 246, 258-261.
void UFF_StatsComponent::ApplyFreeze(float Duration)
{
	if (bIsFrozen) return;

	bIsFrozen = true;

	float OriginalSpeed = GetStatValue(EFF_Stats::Speed);
	float FrozenSpeed = OriginalSpeed * GetStatValue(EFF_Stats::FrozenSpeedMultiplier);

	ChangeStat(EFF_StatChangeMode::SetToValue, EFF_Stats::Speed, FrozenSpeed);

	OnFreezeChanged.Broadcast(bIsFrozen);

	GetWorld()->GetTimerManager().SetTimer(FreezeHandle, FTimerDelegate::CreateLambda([this, OriginalSpeed]()
		{
			ChangeStat(EFF_StatChangeMode::SetToValue, EFF_Stats::Speed, OriginalSpeed);

			bIsFrozen = false;

			OnFreezeChanged.Broadcast(bIsFrozen);
		}),
		Duration,
		false
	);
}

// Original lines 275-282. Niklas last edited 275-277, 279, 281.
void UFF_StatsComponent::InvulnerableCooldownEnded()
{
	UE_LOG(LogTemp, Warning, TEXT("End of Cool Down"));

	OnInvulnerabilityEnded.Broadcast();

	SetBoolStat(EFF_BoolStats::IsInvulnerable, false);
}

// Original lines 285-291. Niklas last edited 290.
void UFF_StatsComponent::BeginPlay()
{
	Super::BeginPlay();

	ResetToDefault();
	ResetBoolsToDefault();
}
