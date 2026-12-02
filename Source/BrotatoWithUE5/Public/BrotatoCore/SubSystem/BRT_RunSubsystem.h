// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Containers/StaticArray.h"
#include "Subsystems/WorldSubsystem.h"
#include "BrotatoCore/BRT_Time.h"
#include "BrotatoCore/BRT_Random.h"

#include "BRT_RunSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class BROTATOWITHUE5_API UBRT_RunSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	FBRT_Random& GetRandom(EBrotatoRngChannel Channel = EBrotatoRngChannel::Cosmetic);

private:
	TStaticArray<FBRT_Random, static_cast<uint32>(EBrotatoRngChannel::Count)> RandomStreams;
};
