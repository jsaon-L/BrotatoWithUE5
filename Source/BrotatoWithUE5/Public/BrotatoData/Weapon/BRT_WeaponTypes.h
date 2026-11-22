#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "BRT_WeaponTypes.generated.h"


/**
 * 武器大类（对应原作 WeaponData.type：MELEE=0 / RANGED=1）
 * 决定该武器用哪套数值子类、攻击 Ability 与挂载表现
 */
UENUM(BlueprintType)
enum class EBRT_WeaponType : uint8
{
	Melee  UMETA(DisplayName = "Melee (近战)"),
	Ranged UMETA(DisplayName = "Ranged (远程)")
};


/**
 * 武器属性成长项：属性 → 伤害加值
 * 对应原作 scaling_stats 里的 [stat, coef] 条目
 */
USTRUCT(BlueprintType)
struct FBRT_ScalingStat
{
	GENERATED_BODY()

	/** 成长来源属性（原作键：stat_melee_damage / stat_ranged_damage / stat_elemental_damage / stat_engineering） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BRT|Weapon|Scaling")
	FGameplayAttribute Stat;

	/** 系数：最终加值 = 该属性值 × Coef */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BRT|Weapon|Scaling")
	float Coef = 1.0f;

	FBRT_ScalingStat() = default;

	FBRT_ScalingStat(const FGameplayAttribute& InStat, float InCoef)
		: Stat(InStat)
		, Coef(InCoef)
	{
	}
};

/**
 * 近战攻击方式（对应原作 attack_type：THRUST = 0 突刺，SWEEP = 1 横扫）
 */
UENUM(BlueprintType)
enum class EBRT_MeleeAttackType : uint8
{
	Thrust UMETA(DisplayName = "Thrust (突刺)"),
	Sweep  UMETA(DisplayName = "Sweep (横扫)")
};

/**
 * 燃烧类型（对应原作 burning_data.type）
 */
UENUM(BlueprintType)
enum class EBRT_BurningType : uint8
{
	Elemental   UMETA(DisplayName = "Elemental"),
	Engineering UMETA(DisplayName = "Engineering")
};

/**
 * 燃烧数据（对应原作 BurningData）
 * 命中按 Chance 触发，每个 tick 造成 Damage，持续 DurationTicks 个 tick
 */
USTRUCT(BlueprintType)
struct FBRT_BurningData
{
	GENERATED_BODY()

	/** 命中触发燃烧的概率 0–1 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BRT|Weapon|Burning",
		meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float Chance = 0.0f;

	/** 每个 tick 的伤害 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BRT|Weapon|Burning", meta = (ClampMin = "0"))
	int32 Damage = 0;

	/** 持续时间，单位 = tick 数（原作 duration 字段；1 tick = 0.5 s，秒数 = 本值 × 0.5） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BRT|Weapon|Burning", meta = (ClampMin = "0.0"))
	float DurationTicks = 0.0f;

	/** 燃烧扩散（叠加到 BurningSpread 属性） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BRT|Weapon|Burning")
	int32 Spread = 0;

	/** 燃烧类型：Elemental 吃元素伤害加成，Engineering 吃工程加成 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BRT|Weapon|Burning")
	EBRT_BurningType Type = EBRT_BurningType::Elemental;
};
