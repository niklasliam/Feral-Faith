// Feral Faith | Niklas Mosbach | Unreal Engine 5.7
// Selected methods from FF_PlayerCharacter.cpp at f3cc75a. Requires the team project.

void AFF_PlayerCharacter::OnHealthChanged(float health)
{
	if (!bIsDead)
	{
		if (StatUIInstance != nullptr)
		{
			//StatUIInstance->UpdateStats(StatsComponent);
		}

		if (bCanPlayDamagedSound)
		{
			GetGameMode()->PlaySFX(SFXTakeDamage, this, TakeDamagePitch, TakeDamageVolume);

			bCanPlayDamagedSound = false;
		}

		if (health <= 0 && !bIsDead && !bIsArenaMode)
		{
			bIsDead = true;

			UE_LOG(LogTemp, Warning, TEXT("Player is ded"));

			GetCharacterMovement()->DisableMovement();

			bIsShooting = false;

			bCanShoot = false;

			if (DeathMontage)
			{
				PlayAnimMontage(DeathMontage);

				APlayerController* PC = Cast<APlayerController>(GetController());

				if (PC && RespawnWidgetClass && bCanRespawn)
				{
					RespawnWidget = CreateWidget<UFF_RespawnUI>(PC, RespawnWidgetClass);

					if (RespawnWidget)
					{
						RespawnWidget->AddToPlayerScreen();
						RespawnWidget->StartSequence();
					}
				}
			}
		}

		else if (health <= 0 && !bIsDead && bIsArenaMode)
		{
			bIsDead = true;

			UE_LOG(LogTemp, Warning, TEXT("Passt Prefekt"));

			GetCharacterMovement()->DisableMovement();

			bIsShooting = false;

			bCanShoot = false;

			if (DeathMontage)
			{
				PlayAnimMontage(DeathMontage);
			}

			UE_LOG(LogTemp, Warning, TEXT("My Channel: %d"), GetChannel());

			if (AFF_PlayerCharacter* OtherPlayer = Cast<AFF_PlayerCharacter>(GetGameMode()->GetOtherPlayer(OriginalChannel)))
			{
				SetActorRotation(FRotator(0.f, 90.f, 0.f));
				OtherPlayer->SetActorRotation(FRotator(0.f, 90.f, 0.f));
				OtherPlayer->RegainHealth();
				OtherPlayer->StartZoomToPlayer();
				OtherPlayer->GetCharacterMovement()->DisableMovement();
				OtherPlayer->SetShooting();
				OtherPlayer->PlayAnimMontage(VictoryMontage);

				if (EndSequenceClass)
				{
					if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
					{
						CreateWidget<UUserWidget>(PC, EndSequenceClass)->AddToPlayerScreen();
					}
				}
			}
		}
	}
}

void AFF_PlayerCharacter::InitiateRespwan()
{
	StopAnimMontage(DeathMontage);

	bIsDead = false;

	AFF_GameMode* GameModus = Cast<AFF_GameMode>(UGameplayStatics::GetGameMode(GetWorld()));

	if (GameModus)
	{
		GameModus->HandlePlayerDeath(GetChannel());
	}

	if (RespawnWidget)
	{
		RespawnWidget->RemoveFromParent();
	}

	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	bCanShoot = true;

	StatsComponent->ChangeStat(EFF_StatChangeMode::SetToValue, EFF_Stats::CurrentHealth, StatsComponent->GetStatValue(EFF_Stats::MaxHealth));
}

void AFF_PlayerCharacter::RegainHealth()
{
	StatsComponent->ChangeStat(EFF_StatChangeMode::SetToValue, EFF_Stats::CurrentHealth, StatsComponent->GetStatValue(EFF_Stats::MaxHealth));
}

void AFF_PlayerCharacter::CancelRespawn()
{
	bCanRespawn = false;

	if (RespawnWidget)
	{
		RespawnWidget->CancelRespawn();
		RespawnWidget = nullptr;
	}
}
