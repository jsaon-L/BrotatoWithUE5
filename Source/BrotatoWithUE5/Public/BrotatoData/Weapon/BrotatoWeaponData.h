// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BrotatoData/BrotatoItemParentData.h"
#include "BrotatoData/Weapon/BRT_WeaponTypes.h"
#include "BrotatoData/Weapon/BRT_Weapon_Stats.h"
#include "BrotatoWeaponData.generated.h"

class UBrotatoSetData;
class UGameplayAbility;
class ABRT_BaseWeapon;

/**
 * 武器数据（对应原作 WeaponData：商店 / 背包层）
 *
 * 继承自 UBrotatoItemParentData 的字段语义：
 *   - MyId  = 唯一 id（"weapon_dagger_1"），合成判定按此
 *   - Tier  = 0=I(白) 1=II(蓝) 2=III(紫) 3=IV(红)
 *   - Value = 商店价格基数
 *   - Effects（已规划在基类，FBrotatoEffectDef 落地后启用）
 *
 * ★ 命名不一致警告：一切以 WeaponId / MyId 为准，不要按资产目录名推断 id
 *   （weapons/melee/cactus_mace/ 的 id 是 weapon_cacti_club）。
 */
UCLASS(BlueprintType)
class BROTATOWITHUE5_API UBrotatoWeaponData : public UBrotatoItemParentData
{
	GENERATED_BODY()

public:
	/**
	 * 家族 id（"weapon_dagger"）：同族 4 阶共用，解锁按此粒度。
	 * 留空 = 特殊武器，不进商店池（原作 weapons/melee/knuckles/）。
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic")
	FName WeaponId;

	/** 武器大类：近战 / 远程（决定数值子类与攻击 Ability） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic")
	EBRT_WeaponType Type = EBRT_WeaponType::Melee;

	/** 数值资产：近战填 UBRT_Weapon_Stats_Melee，远程填 UBRT_Weapon_Stats_Ranged */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic")
	TSubclassOf<ABRT_BaseWeapon> WeaponClass;
	
	/** 数值资产：近战填 UBRT_Weapon_Stats_Melee，远程填 UBRT_Weapon_Stats_Ranged */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Basic")
	TObjectPtr<UBRT_Weapon_Stats> Stats;

	/** 所属职业（可多个），运行时按件数统计套装档位 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Sets")
	TArray<TObjectPtr<UBrotatoSetData>> Sets;

	/**
	 * 下一阶武器（IV 阶留空）。
	 * 商店合成、铁砧升级、can_combine 判定的直接数据源，不得靠"同名 +1 阶"推断。
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Upgrade")
	TSoftObjectPtr<UBrotatoWeaponData> UpgradesInto;

	/** 攻击 Ability（同大类通常共用一个） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Weapon|Combat")
	TSubclassOf<UGameplayAbility> AttackAbility;

	// ============================================================ 运行时（不序列化）
	// 资产会被多把同名武器共享：运行期数据只能写在这里，不要污染资产常驻字段

	/** 本波对该武器造成的总伤害（波末统计类效果 / 结算用） */
	UPROPERTY(BlueprintReadWrite, Transient, Category = "BRT|Weapon|Runtime")
	float DmgDealtLastWave = 0.0f;

	/** 统计追踪值（StatTracking 类效果按此累加） */
	UPROPERTY(BlueprintReadWrite, Transient, Category = "BRT|Weapon|Runtime")
	float TrackedValue = 0.0f;

	/** 是否进商店池：WeaponId 为空即特殊武器（原作 knuckles） */
	UFUNCTION(BlueprintPure, Category = "BRT|Weapon")
	bool IsInShopPool() const { return !WeaponId.IsNone(); }
};
