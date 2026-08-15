// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseQuestLogic.h"
#include "StructUtils/InstancedStruct.h"


FString UBaseQuestLogic::Headline_Implementation()
{
	return "Base Quest Logic Headline";
}

void UBaseQuestLogic::InitialiseWithPayload_Implementation(FInstancedStruct Payload)
{

}

void UBaseQuestLogic::UpdateQuest_Implementation()
{
	OnQuestUpdated.Broadcast(this);
}

void UBaseQuestLogic::SetQuestStatus(EQuestStatus NewStatus)
{
	if (NewStatus == EQuestStatus::Failed && QuestStatus != EQuestStatus::Failed) // Asking to Fail Quest & Quest is not already failed
	{
		if (QuestStatus == EQuestStatus::Completed) // If failing from Completed then we're also Un-Completing
		{
			OnQuestUnCompleted.Broadcast(this);
		}
		OnQuestFailed.Broadcast(this);
		OnQuestUpdated.Broadcast(this);
		QuestStatus = NewStatus;
	}
	
	else if (NewStatus == EQuestStatus::Completed && QuestStatus != EQuestStatus::Completed) // Asking to Complete Quest & Quest is not already completed
	{
		OnQuestCompleted.Broadcast(this);
		OnQuestUpdated.Broadcast(this);
		QuestStatus = NewStatus;
	}
	else
	{
		if (NewStatus != QuestStatus) // Final check that the status is actually changing
		{
			if (QuestStatus == EQuestStatus::Completed) // If changing from Completed then we're Un-Completing
			{
				OnQuestUnCompleted.Broadcast(this);
			}
			OnQuestUpdated.Broadcast(this);
			QuestStatus = NewStatus;
		}
	}

}