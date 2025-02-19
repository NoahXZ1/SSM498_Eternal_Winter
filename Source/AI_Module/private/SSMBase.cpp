// Fill out your copyright notice in the Description page of Project Settings.

#include "AI_Module/public/SSMBase.h"

#include "GenericTeamAgentInterface.h"
#include "AI_Module/public/SSMTeamSettings.h"

void ASSMBase::StartPlay()
{
    //Setup our teams detection
    FGenericTeamId::SetAttitudeSolver(&USSMTeamSettings::GetAttitude);
    Super::StartPlay();
}
