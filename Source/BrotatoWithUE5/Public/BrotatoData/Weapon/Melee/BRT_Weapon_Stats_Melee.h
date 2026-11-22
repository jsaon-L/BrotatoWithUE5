// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BrotatoData/Weapon/BRT_WeaponTypes.h"
#include "BrotatoData/Weapon/BRT_Weapon_Stats.h"
#include "BRT_Weapon_Stats_Melee.generated.h"

/**
 * 近战武器数值（对应原作 MeleeWeaponStats）
 * 显示冷却（秒） = 挥击总时长 get_shooting_total_duration() + CooldownSeconds
 */
UCLASS(BlueprintType)
class BROTATOWITHUE5_API UBRT_Weapon_Stats_Melee : public UBRT_Weapon_Stats
{
	GENERATED_BODY()

public:
	/** 回收阶段也保留 hitbox */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Melee")
	bool bDealDmgOnReturn = false;

	/** 攻击方式：突刺（THRUST = 0）/ 横扫（SWEEP = 1） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Melee")
	EBRT_MeleeAttackType AttackType = EBRT_MeleeAttackType::Thrust;

	/** 每次攻击在突刺/横扫间交替（剑、格斗棍、Excalibur） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Melee")
	bool bAlternateAttackType = false;
};
