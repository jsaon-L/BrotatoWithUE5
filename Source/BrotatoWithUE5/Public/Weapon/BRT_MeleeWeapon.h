// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/BRT_BaseWeapon.h"
#include "BRT_MeleeWeapon.generated.h"

/**
 * 近战武器基类。
 * 目前只做类型区分，挥砍/判定等逻辑后续再补。
 */
UCLASS(Blueprintable)
class BROTATOWITHUE5_API ABRT_MeleeWeapon : public ABRT_BaseWeapon
{
	GENERATED_BODY()

public:
	ABRT_MeleeWeapon();
};
