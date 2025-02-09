// Fill out your copyright notice in the Description page of Project Settings.


#include "SSMTeamSettings.h"
#include "SSMBase.h"

void ASSMBase::StartPlay()
{
    //Setup our teams detection
    FGenericTeamId::SetAttitudeSolver(&USSMTeamSettings::GetAttitude);
    Super::StartPlay();
}
