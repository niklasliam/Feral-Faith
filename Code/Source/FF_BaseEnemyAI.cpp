// Feral Faith | Niklas Mosbach | FF_BaseEnemyAI.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/AI/FF_BaseEnemyAI.cpp
// Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael, MichaelB-afk.
// Shared methods keep their context. The ranges mark my edits in the original file.

// Original lines 67-75. Niklas last edited 72.
void AFF_BaseEnemyAI::DeathAnimationFinished(UAnimMontage* Montage, bool bInterrupted)
{
	if (bInterrupted) return;
	if (Montage == DeathMontage)
	{
		GetMesh()->bPauseAnims = true;
		if (!bIsBoss) Destroy();
	}
}

// Original lines 268-300. Niklas last edited 271, 273, 276, 278-279, 282-285, 287-288, 291, 293-299.
void AFF_BaseEnemyAI::HandleBossDeath()
{
	if (auto* Player = Cast<AFF_PlayerCharacter>(GetGameMode()->GetPlayer(GetChannel())))
	{
		if (!GetGameMode()->HasBossDied())
		{
			GetGameMode()->BossDied();

			LOG_ERROR(LogItem, "First Boss clapped!");

			Player->RegainHealth();
			Player->InitiateArenaSequnece();

			GetGameMode()->SetArenaWidget(Player->GetArenaWidget());
		}
		else
		{
			LOG_ERROR(LogItem, "Second Boss clapped!");

			Player->RegainHealth();
			Player->SetShooting();

			if (GetGameMode()->GetArenaWidget())
			{
				GetGameMode()->GetArenaWidget()->SetBothBossBeat();
			}
			else
			{
				LOG_ERROR(LogTemp, "ARENA WIDGET IS NULL");
			}
		}
	}
}
