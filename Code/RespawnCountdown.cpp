// My countdown and cancellation code. The widget and game mode also contain edits by teammates.
// FF_RespawnUI.cpp | Niklas Mosbach | f3cc75a
void UFF_RespawnUI::StartSequence()
{
	if (RespawnTimerText)
	{
		RespawnTimerText->SetText(FText::AsNumber(RespawnTime));
	}

	GetWorld()->GetTimerManager().SetTimer(RespawnTimerHandle, this, &UFF_RespawnUI::UpdateTimer, 1.0f, true);

	UpdateTimer();
}

void UFF_RespawnUI::UpdateTimer()
{
	RespawnTime--;

	if (RespawnTimerText)
	{
		RespawnTimerText->SetText(FText::AsNumber(RespawnTime));
	}

	if (RespawnTime <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(RespawnTimerHandle);

		if (APlayerController* PC = GetOwningPlayer())
		{
			if (AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(PC->GetPawn()))
			{
				Player->InitiateRespwan();
			}
		}
	}
}

void UFF_RespawnUI::CancelRespawn()
{
	GetWorld()->GetTimerManager().ClearTimer(RespawnTimerHandle);

	RemoveFromParent();
}

// FF_GameMode.cpp | Niklas Mosbach | f3cc75a
void AFF_GameMode::CancelAllRespawns()
{
    for (int32 PlayerChannel : Channels)
    {
        if (AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(GetPlayer(PlayerChannel)))
        {
            Player->CancelRespawn();
        }
    }
}
