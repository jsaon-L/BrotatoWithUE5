// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BRT_WeaponTypes.h"
#include "BrotatoData/BrotatoItemParentData.h"
#include "BRT_Weapon_Stats.generated.h"

class UPaperSprite;
class USoundBase;

/**
 * 武器数值数据资产（对应原作 weapons/weapon_stats/weapon_stats.gd）
 *
 * 时间单位一律为秒：原作的物理帧值已在导入期按「秒 = 帧 / 60」换算（60 帧 = 1 s）。
 * 运行时字段标注为 Transient：资产会被多把同名武器共享，运行时请拷贝到武器自己的运行时结构再改。
 */
UCLASS(BlueprintType)
class BROTATOWITHUE5_API UBRT_Weapon_Stats : public UDataAsset
{
	GENERATED_BODY()

public:
	UBRT_Weapon_Stats();

	// ============================================================ 基础数值

	/** 攻击间隔（秒）。原作 60（物理帧）= 1 s；实际总间隔 = 本值 + 挥击动画时长 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic",
		meta = (ClampMin = "0.0333", UIMin = "0.0333", UIMax = "5.0"))
	float CooldownSeconds = 1.0f;

	/** 基础伤害 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic", meta = (ClampMin = "0"))
	int32 Damage = 1;

	/** 精度 0–1。1.0 = 无散布；散布角 = RandRange(-(1-acc), (1-acc)) 弧度 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic",
		meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float Accuracy = 1.0f;

	/** 暴击率 0–1（与 stat_crit_chance 相加） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic",
		meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float CritChance = 0.03f;

	/** 暴击倍率：原始伤害 × 本值，再走减甲 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic", meta = (ClampMin = "0.0"))
	float CritDamage = 1.5f;

	// ============================================================ 距离 / 击退

	/** 最小索敌距离（px）：小于此距离不作为目标 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Range", meta = (ClampMin = "0"))
	int32 MinRange = 0;

	/** 最大距离（px）：近战 = 突刺/挥砍距离；远程 = 子弹存活距离 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Range", meta = (ClampMin = "0"))
	int32 MaxRange = 150;

	/** 击退力度（实际速度 = 本值 × 100） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Range")
	int32 Knockback = 0;

	// ============================================================ 属性成长 / 吸血

	/** ★ 属性 → 伤害成长表。默认 [MeleeDamage × 1.0]，见 FBRT_ScalingStat */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Scaling")
	TArray<FBRT_ScalingStat> ScalingStats;

	/** 命中触发吸血的概率 0–1（触发后定量回 1 HP，带 0.1 s 冷却） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Scaling",
		meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float Lifesteal = 0.0f;

	// ============================================================ 音效

	/** 射击/挥击音效池（每次随机一条，pitch 随机 ±0.2） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Audio")
	TArray<TObjectPtr<USoundBase>> ShootingSounds;

	/** 音量修正（dB），默认 −5 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Audio")
	int32 SoundDbMod = -5;

	// ============================================================ 表现

	/** 命中特效概率与粒子倍率 0–1（SMG = 0.2） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Visual",
		meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float EffectScale = 1.0f;

	/** 冷却中替换的武器精灵图；剩余冷却 ≤ 0.167 s 时恢复原图（原作 _current_cooldown ≤ 10 帧） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Visual")
	TSoftObjectPtr<UPaperSprite> CustomOnCooldownSprite;

	/** 后坐位移（px，0–1000） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Visual",
		meta = (ClampMin = "0", ClampMax = "1000", UIMin = "0", UIMax = "1000"))
	int32 Recoil = 25;

	/** 后坐动画时长（秒，0.01–0.2） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Visual",
		meta = (ClampMin = "0.01", ClampMax = "0.2", UIMin = "0.01", UIMax = "0.2"))
	float RecoilDuration = 0.1f;

	// ============================================================ 装填

	/** 每 X 发触发一次大装填（−1 = 禁用） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Reload", meta = (ClampMin = "-1"))
	int32 AdditionalCooldownEveryXShots = -1;

	/** 大装填倍率（−1 = 禁用；链式机枪 = 60.0） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Reload")
	float AdditionalCooldownMultiplier = -1.0f;

	// ============================================================ 特殊

	/** 命中治疗而非伤害 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Special")
	bool bIsHealing = false;

	// ============================================================ 运行时（不序列化）
	// 注意：DataAsset 会被多把同名武器共享，运行时请先拷贝到武器的运行时结构，不要直接改资产实例

	/** 运行时燃烧数据（道具/效果覆写） */
	UPROPERTY(BlueprintReadWrite, Transient, Category = "BRT|Weapon|Runtime")
	FBRT_BurningData BurningData;

	/** 运行时攻速加成（%），与 stat_attack_speed 相加后统一换算 */
	UPROPERTY(BlueprintReadWrite, Transient, Category = "BRT|Weapon|Runtime")
	float AttackSpeedMod = 0.0f;

	/** 运行时叠层伤害（WeaponStackEffect 用） */
	UPROPERTY(BlueprintReadWrite, Transient, Category = "BRT|Weapon|Runtime")
	int32 DamageStack = 0;
};
