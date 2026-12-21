// Feral Faith | Niklas Mosbach | FF_StatsComponent.cpp
// Earlier version a83da5b | Source/AwesomeProject/Private/FF_StatsComponent.cpp
// Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael.
// Shared methods keep their context. The ranges mark my edits in the original file.

// Original lines 75-85. Niklas last edited 75-77, 79-82, 84-85.
bool UFF_StatsComponent::GetBoolStat(EFF_BoolStats inStat)
{
	bool* value = BoolStats.Find(inStat);

	if (value)
	{
		return *value;
	}

	return false;
}

// Original lines 87-90. Niklas last edited 87-90.
void UFF_StatsComponent::SetBoolStat(EFF_BoolStats inStat, bool inValue)
{
	BoolStats.Add(inStat, inValue);
}

// Original lines 92-106. Niklas last edited 104-106.
void UFF_StatsComponent::ResetToDefault()
{
	Stats = {
	{ EFF_Stats::MaxHealth, DefaultMaxHealth },
	{ EFF_Stats::CurrentHealth, DefaultCurrentHealth },
	{ EFF_Stats::Damage, DefaultDamage },
	{ EFF_Stats::Range, DefaultRange },
	{ EFF_Stats::Speed, DefaultSpeed },
	{ EFF_Stats::AttackSpeed, DefaultAttackSpeed },
	{ EFF_Stats::FireRate, DefaultFireRate },
	{ EFF_Stats::ProjectileSpeed, DefaultProjectileSpeed },
	{ EFF_Stats::ProjectileSize, DefaultProjectileSize },
	{ EFF_Stats::KnockImpact, DefaultKnockImpact}
	};
}

// Original lines 108-115. Niklas last edited 108-113.
void UFF_StatsComponent::ResetBoolsToDefault()
{
	BoolStats = {
	{ EFF_BoolStats::CanPierce, DefaultPierceState },
	{ EFF_BoolStats::CanRecoil, DefaultRecoilState },
	{ EFF_BoolStats::CanFreeze, DefaultFreezeState}
	};
}

// Original lines 117-130. Niklas last edited 119-121, 123-124, 126, 128-130.
void UFF_StatsComponent::ApplyDamage(const float inDamage)
{
	if (!CannotBeDamaged)
	{
		CannotBeDamaged = true;

		ChangeStat(EFF_StatChangeMode::Subtractive, EFF_Stats::CurrentHealth, inDamage);
		HealthChangeDelegate.Broadcast(GetStatValue(EFF_Stats::CurrentHealth));

		OnHit.Broadcast();

		GetWorld()->GetTimerManager().SetTimer(CooldownHandle,this,&UFF_StatsComponent::InvulnerableCooldownEnded, InvulnerableCooldown,false);
	}
}

// Original lines 132-158. Niklas last edited 132-134, 136, 138-139, 141, 143, 145-149, 151, 153-158.
void UFF_StatsComponent::ApplyFreeze(float Duration)
{
	if (bIsFrozen) return;

	bIsFrozen = true;

	float OriginalSpeed = GetStatValue(EFF_Stats::Speed);
	float FrozenSpeed = OriginalSpeed * 0.01f;

	ChangeStat(EFF_StatChangeMode::SetToValue, EFF_Stats::Speed, FrozenSpeed);

	OnFreezeChanged.Broadcast(true);

	GetWorld()->GetTimerManager().SetTimer(
		FreezeHandle,
		FTimerDelegate::CreateLambda([this, OriginalSpeed]()
			{
				ChangeStat(EFF_StatChangeMode::SetToValue, EFF_Stats::Speed, OriginalSpeed);

				bIsFrozen = false;

				OnFreezeChanged.Broadcast(false);
			}),
		Duration,
		false
	);
}

// Original lines 160-167. Niklas last edited 160-162, 164, 166.
void UFF_StatsComponent::InvulnerableCooldownEnded()
{
	UE_LOG(LogTemp, Warning, TEXT("End of Cool Down"));

	CannotBeDamaged = false;

	OnInvulnerabilityEnded.Broadcast();
}

// Original lines 170-176. Niklas last edited 175.
void UFF_StatsComponent::BeginPlay()
{
	Super::BeginPlay();

	ResetToDefault();
	ResetBoolsToDefault();
}
