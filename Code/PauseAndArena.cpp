// My methods from the shared player class. Teammates also contributed to signatures, setup and integration.
// Feral Faith | Niklas Mosbach | Unreal Engine 5.7
// Selected methods from FF_PlayerCharacter.cpp at f3cc75a. Requires the team project.

void AFF_PlayerCharacter::TogglePause()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	if (bIsCurrentlyOpen)
	{
		UGameplayStatics::SetGamePaused(this, false);

		if (PauseMenuInstance)
		{
			PauseMenuInstance->RemoveFromParent();
		}

		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;

		bIsCurrentlyOpen = false;
	}
	else if (!bIsCurrentlyOpen)
	{
		UGameplayStatics::SetGamePaused(this, true);

		if (PauseMenuClass)
		{
			PauseMenuInstance = CreateWidget<UUserWidget>(PC, PauseMenuClass);

			if (PauseMenuInstance)
			{
				PauseMenuInstance->AddToViewport();
			}
		}

		PC->SetInputMode(FInputModeGameAndUI());
		PC->bShowMouseCursor = true;

		bIsCurrentlyOpen = true;
	}
}

void AFF_PlayerCharacter::InitiateArenaSequnece()
{
	APlayerController* PC = Cast<APlayerController>(GetController());

	if (PC && ArenaWidgetClass)
	{
		ArenaWidget = CreateWidget<UFF_ArenaTransition>(PC, ArenaWidgetClass);

		if (ArenaWidget)
		{
			ArenaWidget->AddToViewport();
			ArenaWidget->InitiateSequence();
		}
	}
}

void AFF_PlayerCharacter::SetSecondBoss()
{
	if (ArenaWidget)
	{
		ArenaWidget->RemoveFromParent();
		ArenaWidget = nullptr;
	}

	APlayerController* PC = Cast<APlayerController>(GetController());

	if (PC && ArenaWidgetClass)
	{
		ArenaWidget = CreateWidget<UFF_ArenaTransition>(PC, ArenaWidgetClass);

		if (ArenaWidget)
		{
			ArenaWidget->AddToViewport();
		}
	}
}

void AFF_PlayerCharacter::EnableSplitScreen()
{
	if (UGameViewportClient* Viewport = GetWorld()->GetGameViewport())
	{
		Viewport->SetForceDisableSplitscreen(false);
		Viewport->UpdateActiveSplitscreenType();
	}
}
