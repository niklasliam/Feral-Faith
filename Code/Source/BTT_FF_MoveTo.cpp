// Feral Faith | Niklas Mosbach | BTT_FF_MoveTo.cpp
// Project revision f3cc75a | Source/AwesomeProject/Private/AI/BTT_FF_MoveTo.cpp
// Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael.
// Shared methods keep their context. The ranges mark my edits in the original file.

// Original lines 13-38. Niklas last edited 30-35.
EBTNodeResult::Type UBTT_FF_MoveTo::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	BaseAIController = Cast<AFF_BaseControllerAI>(OwnerComp.GetAIOwner());
	if (!BaseAIController)
	{
		//UE_LOG(LogTemp, Warning, TEXT("MoveTask has no Controller"));
		return EBTNodeResult::Failed;
	}

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return EBTNodeResult::Failed;

	AActor* Target = Cast<AActor>(BB->GetValueAsObject(TEXT("PlayerCharacter")));
	if (!Target) return EBTNodeResult::Failed;

	BT = &OwnerComp;

	if (!bHasDelegate)
	{
		bHasDelegate = true;
		BaseAIController->ReceiveMoveCompleted.AddDynamic(this, &UBTT_FF_MoveTo::OnMoveFinished);
	}
		BaseAIController->MoveToActor(Target, 10.f);

	return EBTNodeResult::InProgress;
}

// Original lines 40-58. Niklas last edited 44, 46.
void UBTT_FF_MoveTo::OnMoveFinished(FAIRequestID RequestID, EPathFollowingResult::Type Result)
{
	if (!BT) return;

	if (BaseAIController && bHasDelegate)
	{
		bHasDelegate = false;
		BaseAIController->ReceiveMoveCompleted.RemoveDynamic(this, &UBTT_FF_MoveTo::OnMoveFinished);
	}

	if (Result == EPathFollowingResult::Success)
	{
		FinishLatentTask(*BT, EBTNodeResult::Succeeded);
	}
	else
	{
		FinishLatentTask(*BT, EBTNodeResult::Failed);
	}
}
