// My camera and channel changes in the shared GameMode. MichaelB-afk and AesirSkadi also edited the class.
// Feral Faith | Niklas Mosbach | f3cc75a
// Excerpts from the shared AFF_GameMode::EnterArena method.
// The surrounding player loop, teleport and cast are omitted.

TObjectPtr<AFF_Camera> Camera = Arena->GetCamera();
TObjectPtr<AActor> CameraActor = Cast<AActor>(Camera);

// For each local player, use the same arena camera.
GetPlayerController(Channels[I])->SetViewTarget(CameraActor);

// Once the player character is available, preserve its original identity.
Player->SetOriginalChannel(Channels[I]);
Player->UpdateChannel(Channels[0]);
Player->InitiateRespwan();
Player->DisablePlayerMovement();
Player->SetArenaMode();

// FF_PlayerCharacter.cpp
void AFF_PlayerCharacter::SetOriginalChannel(int32 TheChannel)
{
	OriginalChannel = TheChannel;
}
