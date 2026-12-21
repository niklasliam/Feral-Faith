// My methods from the shared player class. Teammates also contributed to signatures, setup and integration.
// Feral Faith | Niklas Mosbach | Unreal Engine 5.7
// Selected methods from FF_PlayerCharacter.cpp at f3cc75a. Requires the team project.

void AFF_PlayerCharacter::SetPlayDamaged()
{
	bCanPlayDamagedSound = true;
}

void AFF_PlayerCharacter::StartFlicker()
{
	if (!bIsDead)
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(FlickerHandle))
			return;

		GetWorld()->GetTimerManager().SetTimer(FlickerHandle, this, &AFF_PlayerCharacter::ToggleFlicker, 0.1f, true);

	}
}

void AFF_PlayerCharacter::ToggleFlicker()
{
	bFlashOn = !bFlashOn;

	GetMesh()->SetVisibility(bFlashOn);
}

void AFF_PlayerCharacter::StopFlicker()
{
	GetWorld()->GetTimerManager().ClearTimer(FlickerHandle);

	GetMesh()->SetVisibility(true);
}
