// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BRT_BaseWeapon.generated.h"

class ABRT_EnemyCharacter;
class UPaperSpriteComponent;
class USceneComponent;

/**
 * 武器基类。
 * 目前只搭组件骨架：根组件 + 贴图组件，逻辑后续再补。
 */
UCLASS(Blueprintable)
class BROTATOWITHUE5_API ABRT_BaseWeapon : public AActor
{
	GENERATED_BODY()

public:
	ABRT_BaseWeapon();
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;


	/** SceneRoot 的初始相对旋转（BeginPlay 缓存，含蓝图/实例改的值） */
	UPROPERTY(BlueprintReadOnly, Transient, Category = "BRT|Weapon")
	FRotator InitialSceneRootRotation = FRotator::ZeroRotator;
	
	
protected:
	/** 真正的根组件：只承担 Actor 的变换，不参与武器自身偏移 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BRT|Weapon")
	TObjectPtr<USceneComponent> DefaultSceneRoot;

	/** 武器偏移节点：挂在根组件下，蓝图里可编辑 Location/Rotation，所有子组件相对它摆放 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BRT|Weapon")
	TObjectPtr<USceneComponent> SceneRoot;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BRT|Weapon")
	TObjectPtr<USceneComponent> SpriteAttach;

	/** 武器贴图 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BRT|Weapon")
	TObjectPtr<UPaperSpriteComponent> WeaponSprite;
	
	
	ABRT_EnemyCharacter* GetEnemyTmp() const;
	
};
