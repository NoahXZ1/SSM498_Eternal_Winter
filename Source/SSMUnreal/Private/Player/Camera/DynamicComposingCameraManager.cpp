// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Camera/DynamicComposingCameraManager.h"

#include "EngineUtils.h"
#include "Extensions/VectorExt.h"
#include "Math/Quat.h"
#include "Player/Camera/DynamicComposingTarget.h"

void ADynamicComposingCameraManager::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogInit, Display, TEXT("Dynamic composing camera manager begin play"));

	FActorSpawnParameters SpawnParams = FActorSpawnParameters();
	SpawnParams.Owner = this;
	SpawnParams.Name = "LOOK AT MEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE!!!!!!!!!!!!!!!!!!!";
	LookAt = TSharedPtr<ADynamicComposingTarget>(
		GetWorld()->SpawnActor<ADynamicComposingTarget>(
			ADynamicComposingTarget::StaticClass(),
			FTransform::Identity,
			SpawnParams
		));

	ViewTarget.SetNewTarget(LookAt.Get());
}


void ADynamicComposingCameraManager::UpdateCamera(const float DeltaTime)
{
	Super::UpdateCamera(DeltaTime);

	if (LookAt)
	{
		TArray<AActor*> OutActors;
		GetTargetable(OutActors);
		FVector Average = FVector::ZeroVector;

		for (const AActor* Actor : OutActors)
		{
			Average += Actor->GetActorLocation();
		}

		Average = Average / OutActors.Num();
		LookAt->SetActorLocation(Average);
	}
}

void ADynamicComposingCameraManager::GetTargetable(TArray<AActor*>& Out) const
{
	Out.Empty();

	if (PCOwner && PCOwner->Player)
	{
		const FVector PlayerForward = PCOwner->GetPawn()->GetActorForwardVector();

		for (TActorIterator<AActor> ActorItr(GetWorld()); ActorItr; ++ActorItr)
		{
			if (ActorItr->ActorHasTag("camera_targetable"))
			{
				const FVector ActorLocationRel = PCOwner->GetPawn()->GetActorLocation() - ActorItr->GetActorLocation();
				const double Theta = FQuat::FindBetweenVectors(-PlayerForward, ActorLocationRel).GetAngle();
				const bool bInRange = abs(Theta) <= AutotargetHalfArc;

				UE_LOG(LogPlayerController, Display, TEXT("[Targeting: '%s', (%s)] %s * %s = %f"),
				       *ActorItr->GetName(),
				       bInRange ? TEXT("In Range") : TEXT("Out Range"),
				       *VectorExt::CoordStr(ActorLocationRel),
				       *VectorExt::CoordStr(PlayerForward),
				       Theta);

				if (bInRange)
				{
					Out.Add(*ActorItr);
				}
			}
		}
	}
}
