// My methods from the shared player class. Teammates also contributed to signatures, setup and integration.
// Feral Faith | Niklas Mosbach | Unreal Engine 5.7
// Selected methods from FF_PlayerCharacter.cpp at f3cc75a. Requires the team project.

void AFF_PlayerCharacter::Move(const FInputActionValue& Value)
{
	GetCharacterMovement()->MaxWalkSpeed = StatsComponent->GetStatValue(EFF_Stats::Speed);

	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		//Move forward/backward
		AddMovementInput(FVector::ForwardVector, MovementVector.Y);

		//Move left/right
		AddMovementInput(FVector::RightVector, MovementVector.X);
	}
}

void AFF_PlayerCharacter::Shoot(const FInputActionValue& Value)
{
	if (!bCanShoot) return;

	GetCharacterMovement()->bOrientRotationToMovement = false;

	FVector2D Direction = Value.Get<FVector2D>();

	//Save the shoot direction
	CurrentShootDirection = FVector(Direction.Y, Direction.X, 0.f).GetSafeNormal();

	float DeltaTime = GetWorld()->GetDeltaSeconds();

	FQuat NewQuat = FMath::QInterpTo(GetActorRotation().Quaternion(), CurrentShootDirection.Rotation().Quaternion(), DeltaTime, InterpSpeed);

	SetActorRotation(NewQuat);

	//Player is currently shooting
	bIsShooting = true;

	//Only fire if cooldown finished
	if (FireTimer >= StatsComponent->GetStatValue(EFF_Stats::FireRate))
	{
		FireProjectile();

		//Reset cooldown timer
		FireTimer = 0.0f;
	}
}

void AFF_PlayerCharacter::StopShooting(const FInputActionValue& Value)
{
	bIsShooting = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
}
