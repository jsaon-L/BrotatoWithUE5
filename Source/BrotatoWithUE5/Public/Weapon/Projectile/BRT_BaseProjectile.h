// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BRT_BaseProjectile.generated.h"

class UPaperSpriteComponent;
class UPrimitiveComponent;
class UProjectileMovementComponent;
class USphereComponent;

UCLASS()
class BROTATOWITHUE5_API ABRT_BaseProjectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABRT_BaseProjectile();

protected:
	/**
	 * 子弹碰撞体（根组件）。
	 * ProjectileMovementComponent 只移动 UpdatedComponent，只有它本身是根组件时，
	 * 飞行过程才会同步更新 Actor 的位置（GetActorLocation），否则会出现"视觉在飞、Actor 没动"。
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BRT|Projectile")
	TObjectPtr<USphereComponent> CollisionComponent;

	/** 子弹贴图：挂在碰撞体下，和碰撞体解耦（特效等表现组件也可继续挂在这里） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BRT|Projectile")
	TObjectPtr<UPaperSpriteComponent> SpriteComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BRT|Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	/** 重叠回调（墙 / 敌人胶囊），转发给 HandleProjectileHit */
	UFUNCTION()
	void OnProjectileBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	/** 命中处理：默认停止模拟并销毁自身。子类重写做伤害/特效时记得调用 Super */
	virtual void HandleProjectileHit(AActor* OtherActor, UPrimitiveComponent* OtherComponent, const FHitResult& Hit);

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
