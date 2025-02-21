// Fill out your copyright notice in the Description page of Project Settings.


#include "AI_Module/public/EngagedTest.h"

#include "AI_Module/public/AIQueryInterface.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_ActorBase.h"

UEngagedTest::UEngagedTest()
{
	ValidItemType = UEnvQueryItemType_ActorBase::StaticClass();
	SetWorkOnFloatValues(false);
}

void UEngagedTest::RunTest(FEnvQueryInstance& QueryInstance) const
{
	UObject* Owner = QueryInstance.Owner.Get();

	if (!Owner)
		return;

	BoolValue.BindData(Owner, QueryInstance.QueryID);

	bool bWantsStunned = BoolValue.GetValue();


	for (FEnvQueryInstance::ItemIterator It(this, QueryInstance); It; ++It)
	{
		bool stunned = false;
		if (AActor* actor = GetItemActor(QueryInstance, It.GetIndex()))
		{
			stunned = IAIQueryInterface::Execute_GetEngaged(actor);
		}

		It.SetScore(TestPurpose, FilterType, stunned, bWantsStunned);
	}
}

FText UEngagedTest::GetDescriptionDetails() const
{
	return  DescribeBoolTestParams("Engaged");
}
