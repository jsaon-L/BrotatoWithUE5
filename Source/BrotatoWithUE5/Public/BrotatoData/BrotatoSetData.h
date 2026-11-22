// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "BrotatoData/BrotatoItemParentData.h"
#include "BrotatoSetData.generated.h"

/**
 * 武器职业/套装（对应原作 SetData，15 个职业）
 *
 * 生效规则：装备中每件武器贡献自己的 Sets，按职业统计件数；
 * 件数 >= 2 时只取「当前件数对应的那一档」，不叠加（档位索引 = min(件数 - 2, 档位数 - 1)）。
 */
UCLASS(BlueprintType)
class BROTATOWITHUE5_API UBrotatoSetData : public UBrotatoItemParentData
{
	GENERATED_BODY()

public:
	/** 职业标识（"set_blade" 等），武器计数表与 HookRegistry 的 set_id 均以此为准 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BRT|Set")
	FGameplayTag SetTag;

	// TODO: 2–6 件档的加成列表（Bonuses[5]，元素为 FBrotatoEffectDef）待 FBrotatoEffectDef 落地后补
};
