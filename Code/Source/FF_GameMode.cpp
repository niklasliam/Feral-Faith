// Feral Faith | Niklas Mosbach | FF_GameMode.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/Game/FF_GameMode.cpp
// Shared file. Other contributors in this revision: AesirSkadi, MichaelB-afk.
// Shared methods keep their context. The ranges mark my edits in the original file.

// Original lines 204-213. Niklas last edited 204-213.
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

// Original lines 339-365. Niklas last edited 341-342, 350, 354-358.
void AFF_GameMode::EnterArena()
{
    TObjectPtr<AFF_Camera> Camera = Arena->GetCamera();
    TObjectPtr<AActor> CameraActor = Cast<AActor>(Camera);

    for (int32 I = 0; I < Channels.Num(); ++I)
    {
        GetPlayer(Channels[I])->SetActorTransform(Arena->GetSpawnpoint(I)->GetSpawnLocation());

        ResetHiddenActors(Channels[I], false);

        GetPlayerController(Channels[I])->SetViewTarget(CameraActor);

        if (AFF_PlayerCharacter* Player = Cast<AFF_PlayerCharacter>(GetPlayer(Channels[I])))
        {
            Player->SetOriginalChannel(Channels[I]);
            Player->UpdateChannel(Channels[0]);
            Player->InitiateRespwan();
            Player->DisablePlayerMovement();
            Player->SetArenaMode();
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Failed to cast player"));
        }
    }
}
