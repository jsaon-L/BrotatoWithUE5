// Fill out your copyright notice in the Description page of Project Settings.

#include "BrotatoData/Weapon/BRT_Weapon_Stats.h"

#include "BrotatoGAS/AttributeSet/BRT_AttributeSet.h"

UBRT_Weapon_Stats::UBRT_Weapon_Stats()
{
	// 原作默认 scaling_stats = [["stat_melee_damage", 1.0]]
	if (ScalingStats.Num() == 0)
	{
		ScalingStats.Emplace(UBRT_AttributeSet::GetMeleeDamageAttribute(), 1.0f);
	}
}
