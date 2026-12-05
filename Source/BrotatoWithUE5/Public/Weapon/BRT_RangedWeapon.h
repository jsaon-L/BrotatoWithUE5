// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/BRT_BaseWeapon.h"
#include "BRT_RangedWeapon.generated.h"

class USceneComponent;

/**
 * 远程武器基类。
 * 目前只提供子弹生成点，开火/弹道等逻辑后续再补。
 */
UCLASS(Blueprintable)
class BROTATOWITHUE5_API ABRT_RangedWeapon : public ABRT_BaseWeapon
{
	GENERATED_BODY()

public:
	ABRT_RangedWeapon();

	/** 获取子弹生成点的世界变换（生成子弹时用） */
	UFUNCTION(BlueprintPure, Category = "BRT|Weapon")
	FTransform GetMuzzleTransform() const;

	virtual void Attack() override;
	
protected:
	/** 子弹生成点：挂在 SpriteAttach 下，可随贴图一起镜像翻转，蓝图里可调相对位置 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BRT|Weapon")
	TObjectPtr<USceneComponent> MuzzlePoint;
};
