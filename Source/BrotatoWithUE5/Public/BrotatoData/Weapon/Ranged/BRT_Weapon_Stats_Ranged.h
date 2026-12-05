// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BrotatoData/Weapon/BRT_Weapon_Stats.h"
#include "BRT_Weapon_Stats_Ranged.generated.h"

class ABRT_BaseProjectile;
class AActor;

/**
 * 远程武器数值（对应原作 RangedWeaponStats）
 * 显示冷却（秒） = RecoilDuration × 2 + CooldownSeconds
 */
UCLASS(BlueprintType)
class BROTATOWITHUE5_API UBRT_Weapon_Stats_Ranged : public UBRT_Weapon_Stats
{
	GENERATED_BODY()

public:
	/** 一次射击的弹数 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged", meta = (ClampMin = "1"))
	int32 NbProjectiles = 1;

	/** 每发子弹在 ±spread 弧度内随机（0 = 无散布） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged", meta = (ClampMin = "0.0"))
	float ProjectileSpread = 0.0f;

	/** 穿透次数 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged", meta = (ClampMin = "0"))
	int32 Piercing = 0;

	/** 每次穿透的伤害衰减比例 0–1（0.5 = 每次穿透后保留 50% 伤害） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged",
		meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float PiercingDmgReduction = 0.5f;

	/** 弹射次数 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged", meta = (ClampMin = "0"))
	int32 Bounce = 0;

	/** 每次弹射的伤害衰减比例 0–1（0.5 = 每次弹射后保留 50% 伤害） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged",
		meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float BounceDmgReduction = 0.5f;

	/** 弹速（px/s） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged", meta = (ClampMin = "0"))
	int32 ProjectileSpeed = 3000;

	/** 弹速随 stat_range 提升 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged")
	bool bIncreaseProjSpeedWithRange = false;

	/** 子弹类（对应原作 projectile_scene：bullet_projectile.tscn） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Ranged")
	TSubclassOf<ABRT_BaseProjectile> ProjectileClass;
};
