// My damage and cooldown excerpts from the stats component, shared with BigMoneyMichael and AesirSkadi.
// Feral Faith | Niklas Mosbach | Unreal Engine 5.7
// My excerpts from FF_StatsComponent.cpp, revision f3cc75a.
// Inside ApplyDamage, after the shared invulnerability check (lines 218-224).
// The shared timer setup is omitted.
if (AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(GetOwner())) Player->SetPlayDamaged();

ChangeStat(EFF_StatChangeMode::Subtractive, EFF_Stats::CurrentHealth, inDamage);

OnHit.Broadcast();

SetBoolStat(EFF_BoolStats::IsInvulnerable, true);

// Called when the invulnerability window ends (lines 275-282).
void UFF_StatsComponent::InvulnerableCooldownEnded()
{
	OnInvulnerabilityEnded.Broadcast();

	SetBoolStat(EFF_BoolStats::IsInvulnerable, false);
}
