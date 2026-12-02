// Fill out your copyright notice in the Description page of Project Settings.


#include "BrotatoCore/SubSystem/BRT_RunSubsystem.h"

#include "Logging/LogMacros.h"

FBRT_Random& UBRT_RunSubsystem::GetRandom(EBrotatoRngChannel Channel)
{
	const uint32 ChannelIndex = static_cast<uint32>(Channel);
	UE_CLOG(ChannelIndex >= static_cast<uint32>(RandomStreams.Num()), LogTemp, Fatal, TEXT("Invalid RNG channel index: %u"), ChannelIndex);
	return RandomStreams[ChannelIndex];
}
